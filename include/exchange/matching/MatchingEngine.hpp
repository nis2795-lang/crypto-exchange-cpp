#pragma once

#include "exchange/orderbook/OrderBook.hpp"
#include "exchange/domain/ExchangeEvent.hpp"
#include "exchange/ordermanager/OrderManager.hpp"
#include "exchange/util/SPSCQueue.hpp"
#include <unordered_map>
#include <memory>

namespace exchange::matching {

using namespace exchange::domain;
using namespace exchange::orderbook;
using namespace exchange::util;

template <std::size_t OutboundQueueSize>
class MatchingEngine {
public:
    explicit MatchingEngine(
        ordermanager::OrderManager& order_manager,
        SPSCQueue<ExchangeEvent, OutboundQueueSize>& replay_q,
        SPSCQueue<ExchangeEvent, OutboundQueueSize>& md_q)
        : order_manager_(order_manager),
          replay_q_(replay_q),
          md_q_(md_q) {}

    void on_event(const ExchangeEvent& event) {
        ExchangeEvent ev = event;
        ev.sequence_number = ++sequence_number_;
        publish_event(ev);

        if (ev.type == EventType::NewOrder) {
            handle_new_order(ev.new_order);
        } else if (ev.type == EventType::CancelOrder) {
            handle_cancel_order(ev.cancel_order);
        }
    }

private:
    void handle_new_order(const ExchangeEvent::NewOrderPayload& req) {
        Order* order = order_manager_.get_order(req.order_id);
        if (!order) {
            // Create the order if it wasn't tracked yet
            Order new_ord(req.order_id, req.symbol, req.price, req.quantity, 
                          std::chrono::system_clock::now(), req.side, req.type, req.tif);
            order = order_manager_.create_order(new_ord);
        }
        
        OrderBook& book = get_or_create_book(req.symbol);
        
        if (order->side == Side::Buy) {
            match_buy(order, book);
        } else {
            match_sell(order, book);
        }

        // Add to book if not fully filled and not IOC/FOK
        if (order->remaining_quantity() > 0 && order->tif != TimeInForce::IOC && order->tif != TimeInForce::FOK) {
            book.add_order(order);
            order->status = OrderStatus::PartiallyFilled;
            if (order->executed_quantity == 0) {
                order->status = OrderStatus::New;
            }
            publish_execution(order);
        } else if (order->remaining_quantity() > 0 && (order->tif == TimeInForce::IOC || order->tif == TimeInForce::FOK)) {
            order->status = OrderStatus::Canceled;
            publish_execution(order);
        } else {
            order->status = OrderStatus::Filled;
            publish_execution(order);
        }
    }

    void handle_cancel_order(const ExchangeEvent::CancelOrderPayload& req) {
        Order* order = order_manager_.get_order(req.order_id);
        if (order) {
            OrderBook& book = get_or_create_book(req.symbol);
            book.cancel_order(req.order_id);
            publish_execution(order);
        }
    }

    OrderBook& get_or_create_book(const Symbol& symbol) {
        auto it = books_.find(symbol);
        if (it == books_.end()) {
            it = books_.emplace(symbol, std::make_unique<OrderBook>(symbol)).first;
        }
        return *(it->second);
    }

    void match_buy(Order* buy_order, OrderBook& book) {
        while (buy_order->remaining_quantity() > 0) {
            PriceLevel* best_ask = book.best_ask();
            if (!best_ask || best_ask->price() > buy_order->price) {
                break;
            }
            
            Order* resting_sell = best_ask->first_order();
            if (!resting_sell) break;
            
            Quantity fill_qty = std::min(buy_order->remaining_quantity(), resting_sell->remaining_quantity());
            Price fill_price = resting_sell->price;
            
            buy_order->executed_quantity += fill_qty;
            resting_sell->executed_quantity += fill_qty;
            
            if (resting_sell->remaining_quantity() == 0) {
                resting_sell->status = OrderStatus::Filled;
            } else {
                resting_sell->status = OrderStatus::PartiallyFilled;
            }
            
            best_ask->fill_order(resting_sell, fill_qty);
            if (best_ask->is_empty()) {
                book.remove_level(Side::Sell, fill_price);
            }
            
            publish_trade(resting_sell->id, buy_order->id, buy_order->symbol, fill_price, fill_qty, Side::Sell);
            publish_execution(resting_sell);
        }
    }

    void match_sell(Order* sell_order, OrderBook& book) {
        while (sell_order->remaining_quantity() > 0) {
            PriceLevel* best_bid = book.best_bid();
            if (!best_bid || best_bid->price() < sell_order->price) {
                break;
            }
            
            Order* resting_buy = best_bid->first_order();
            if (!resting_buy) break;
            
            Quantity fill_qty = std::min(sell_order->remaining_quantity(), resting_buy->remaining_quantity());
            Price fill_price = resting_buy->price;
            
            sell_order->executed_quantity += fill_qty;
            resting_buy->executed_quantity += fill_qty;
            
            if (resting_buy->remaining_quantity() == 0) {
                resting_buy->status = OrderStatus::Filled;
            } else {
                resting_buy->status = OrderStatus::PartiallyFilled;
            }
            
            best_bid->fill_order(resting_buy, fill_qty);
            if (best_bid->is_empty()) {
                book.remove_level(Side::Buy, fill_price);
            }
            
            publish_trade(resting_buy->id, sell_order->id, sell_order->symbol, fill_price, fill_qty, Side::Buy);
            publish_execution(resting_buy);
        }
    }

    void publish_trade(OrderId maker_id, OrderId taker_id, Symbol symbol, Price price, Quantity qty, Side maker_side) {
        ExchangeEvent ev;
        ev.sequence_number = ++sequence_number_;
        ev.type = EventType::Trade;
        ev.timestamp = std::chrono::system_clock::now();
        ev.trade = { ++next_trade_id_, maker_id, taker_id, symbol, price, qty, maker_side };
        publish_event(ev);
    }
    
    void publish_execution(const Order* order) {
        ExchangeEvent ev;
        ev.sequence_number = ++sequence_number_;
        if (order->status == OrderStatus::Filled || order->status == OrderStatus::PartiallyFilled) {
            ev.type = EventType::OrderFilled;
        } else if (order->status == OrderStatus::Canceled) {
            ev.type = EventType::OrderCanceled;
        } else {
            ev.type = EventType::OrderAccepted;
        }
        ev.timestamp = std::chrono::system_clock::now();
        ev.execution = { order->id, order->executed_quantity, order->remaining_quantity(), order->status };
        publish_event(ev);
    }

    void publish_event(const ExchangeEvent& ev) {
        // In a true zero-allocation HFT system, we spin until pushed 
        // to handle backpressure and guarantee no missed events.
        while (!replay_q_.push(ev)) {}
        while (!md_q_.push(ev)) {}
    }

    ordermanager::OrderManager& order_manager_;
    SPSCQueue<ExchangeEvent, OutboundQueueSize>& replay_q_;
    SPSCQueue<ExchangeEvent, OutboundQueueSize>& md_q_;
    
    std::unordered_map<Symbol, std::unique_ptr<OrderBook>> books_;
    TradeId next_trade_id_{0};
    uint64_t sequence_number_{0};
};

} // namespace exchange::matching
