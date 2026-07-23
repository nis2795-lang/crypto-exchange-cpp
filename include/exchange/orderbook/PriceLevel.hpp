#pragma once

#include "exchange/domain/Order.hpp"
#include "exchange/util/IntrusiveList.hpp"

namespace exchange::orderbook {

using namespace exchange::domain;

class PriceLevel {
public:
    explicit PriceLevel(Price price) : price_(price) {}

    void add_order(Order* order) {
        orders_.push_back(order);
        volume_ += order->remaining_quantity();
    }

    void remove_order(Order* order) {
        orders_.remove(order);
        volume_ -= order->remaining_quantity();
    }

    void fill_order(Order* order, Quantity executed_qty) {
        volume_ -= executed_qty;
        if (order->is_completed()) {
            orders_.remove(order);
        }
    }

    [[nodiscard]] Price price() const { return price_; }
    [[nodiscard]] Quantity volume() const { return volume_; }
    [[nodiscard]] bool is_empty() const { return orders_.empty(); }
    [[nodiscard]] Order* first_order() const { return orders_.front(); }

private:
    Price price_;
    Quantity volume_{0};
    util::IntrusiveList<Order, &Order::book_node> orders_;
};

} // namespace exchange::orderbook
