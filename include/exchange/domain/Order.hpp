#pragma once

#include "exchange/domain/Types.hpp"
#include "exchange/util/IntrusiveList.hpp"

namespace exchange::domain {

struct Order {
    OrderId id;
    Symbol symbol;
    Price price;
    Quantity quantity;
    Quantity executed_quantity{0};
    Timestamp timestamp;
    Side side;
    OrderType type;
    TimeInForce tif;
    OrderStatus status{OrderStatus::New};

    // For intrusive list inside the OrderBook
    util::IntrusiveNode<Order> book_node;

    constexpr Order(OrderId id, Symbol symbol, Price price, Quantity quantity,
                    Timestamp timestamp, Side side, OrderType type, TimeInForce tif)
        : id(id), symbol(symbol), price(price), quantity(quantity),
          timestamp(timestamp), side(side), type(type), tif(tif) {}

    [[nodiscard]] constexpr Quantity remaining_quantity() const noexcept {
        return quantity - executed_quantity;
    }

    [[nodiscard]] constexpr bool is_completed() const noexcept {
        return status == OrderStatus::Filled || status == OrderStatus::Canceled || status == OrderStatus::Rejected;
    }
};

} // namespace exchange::domain
