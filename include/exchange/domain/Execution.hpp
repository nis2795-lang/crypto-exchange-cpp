#pragma once

#include "exchange/domain/Types.hpp"

namespace exchange::domain {

struct Execution {
    TradeId trade_id;
    OrderId order_id;
    Symbol symbol;
    Price price;
    Quantity quantity;
    Side side;
    Timestamp timestamp;

    constexpr Execution(TradeId trade_id, OrderId order_id, Symbol symbol,
                        Price price, Quantity quantity, Side side, Timestamp timestamp)
        : trade_id(trade_id), order_id(order_id), symbol(symbol),
          price(price), quantity(quantity), side(side), timestamp(timestamp) {}
};

} // namespace exchange::domain
