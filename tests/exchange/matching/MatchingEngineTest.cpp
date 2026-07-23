#include "exchange/matching/MatchingEngine.hpp"
#include <cassert>
#include <iostream>
#include <vector>

using namespace exchange::domain;
using namespace exchange::matching;
using namespace exchange::ordermanager;
using namespace exchange::util;

void test_matching_engine() {
    std::cout << "  [TEST] Matching Engine...\n";
    
    constexpr std::size_t QueueSize = 1024;
    SPSCQueue<ExchangeEvent, QueueSize> replay_q;
    SPSCQueue<ExchangeEvent, QueueSize> md_q;

    OrderManager order_manager;
    MatchingEngine<QueueSize> engine(order_manager, replay_q, md_q);

    Timestamp now = std::chrono::system_clock::now();

    auto submit_new_order = [&](OrderId id, Price price, Quantity qty, Side side) {
        ExchangeEvent ev;
        ev.type = EventType::NewOrder;
        ev.timestamp = now;
        ev.new_order = {id, Symbol("BTCUSD"), price, qty, side, OrderType::Limit, TimeInForce::GTC};
        engine.on_event(ev);
    };

    // 1. Add some resting liquidity (Asks and Bids)
    submit_new_order(1, 50000, 10, Side::Buy);
    submit_new_order(2, 49990, 5, Side::Buy);
    submit_new_order(3, 50050, 20, Side::Sell);
    submit_new_order(4, 50060, 15, Side::Sell);

    auto drain_trades = [&]() {
        std::vector<ExchangeEvent> trades;
        ExchangeEvent ev;
        while (replay_q.pop(ev)) {
            if (ev.type == EventType::Trade) {
                trades.push_back(ev);
            }
        }
        while (md_q.pop(ev)) {}
        return trades;
    };

    auto trades = drain_trades();
    assert(trades.empty());

    // 2. Incoming aggressive Buy that crosses the spread partially
    submit_new_order(5, 50050, 10, Side::Buy);

    trades = drain_trades();
    assert(trades.size() == 1);
    assert(trades[0].trade.maker_id == 3);
    assert(trades[0].trade.taker_id == 5);
    assert(trades[0].trade.price == 50050);
    assert(trades[0].trade.quantity == 10);
    assert(order_manager.get_order(5)->status == OrderStatus::Filled);
    assert(order_manager.get_order(3)->remaining_quantity() == 10);

    // 3. Incoming aggressive Sell that crosses the spread fully
    submit_new_order(6, 49900, 12, Side::Sell);
    
    trades = drain_trades();
    assert(trades.size() == 2);
    
    // First fill against o1 at 50000 for 10 qty
    assert(trades[0].trade.maker_id == 1);
    assert(trades[0].trade.price == 50000);
    assert(trades[0].trade.quantity == 10);
    
    // Second fill against o2 at 49990 for 2 qty
    assert(trades[1].trade.maker_id == 2);
    assert(trades[1].trade.price == 49990);
    assert(trades[1].trade.quantity == 2);

    assert(order_manager.get_order(6)->status == OrderStatus::Filled);
    assert(order_manager.get_order(1)->status == OrderStatus::Filled);
    assert(order_manager.get_order(2)->remaining_quantity() == 3);
}
