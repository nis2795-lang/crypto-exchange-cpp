#pragma once

#include "exchange/domain/Order.hpp"
#include "exchange/orderbook/PriceLevel.hpp"
#include <map>
#include <unordered_map>
#include <vector>

namespace exchange::orderbook {

class OrderBook {
public:
    explicit OrderBook(Symbol symbol) : symbol_(symbol) {}

    // Add a resting order to the book
    void add_order(Order* order) {
        order_map_[order->id] = order;
        if (order->side == Side::Buy) {
            auto& level = get_or_create_level(bids_, order->price);
            level.add_order(order);
        } else {
            auto& level = get_or_create_level(asks_, order->price);
            level.add_order(order);
        }
    }

    // Cancel an order
    void cancel_order(OrderId id) {
        auto it = order_map_.find(id);
        if (it != order_map_.end()) {
            Order* order = it->second;
            order->status = OrderStatus::Canceled;
            remove_order(order);
        }
    }

    // Get best bid/ask
    [[nodiscard]] PriceLevel* best_bid() {
        return bids_.empty() ? nullptr : &bids_.begin()->second;
    }

    [[nodiscard]] PriceLevel* best_ask() {
        return asks_.empty() ? nullptr : &asks_.begin()->second;
    }

    [[nodiscard]] Symbol symbol() const { return symbol_; }

    void remove_level(Side side, Price price) {
        if (side == Side::Buy) {
            bids_.erase(price);
        } else {
            asks_.erase(price);
        }
    }

private:
    void remove_order(Order* order) {
        if (order->side == Side::Buy) {
            auto it = bids_.find(order->price);
            if (it != bids_.end()) {
                it->second.remove_order(order);
                if (it->second.is_empty()) {
                    bids_.erase(it);
                }
            }
        } else {
            auto it = asks_.find(order->price);
            if (it != asks_.end()) {
                it->second.remove_order(order);
                if (it->second.is_empty()) {
                    asks_.erase(it);
                }
            }
        }
        order_map_.erase(order->id);
    }

    template <typename Map>
    PriceLevel& get_or_create_level(Map& map, Price price) {
        auto it = map.find(price);
        if (it == map.end()) {
            // Note: In a true zero-allocation hot path, this would come from a pre-allocated memory pool.
            it = map.emplace(std::piecewise_construct,
                             std::forward_as_tuple(price),
                             std::forward_as_tuple(price)).first;
        }
        return it->second;
    }

    Symbol symbol_;
    
    // Fast lookup for order modifications/cancellations
    std::unordered_map<OrderId, Order*> order_map_;

    // Price -> PriceLevel
    std::map<Price, PriceLevel, std::greater<Price>> bids_;
    std::map<Price, PriceLevel, std::less<Price>> asks_;
};

} // namespace exchange::orderbook
