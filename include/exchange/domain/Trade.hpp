#pragma once

#include "exchange/domain/Types.hpp"

namespace exchange::domain {

struct Trade {
    TradeId id;
    OrderId maker_order_id;
    OrderId taker_order_id;
    Symbol symbol;
    Price price;
    Quantity quantity;
    Timestamp timestamp;

    constexpr Trade(TradeId id, OrderId maker_id, OrderId taker_id, Symbol symbol,
                    Price price, Quantity quantity, Timestamp timestamp)
        : id(id), maker_order_id(maker_id), taker_order_id(taker_id), symbol(symbol),
          price(price), quantity(quantity), timestamp(timestamp) {}
};

} // namespace exchange::domain
