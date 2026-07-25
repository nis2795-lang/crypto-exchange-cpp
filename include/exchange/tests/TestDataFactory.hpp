#pragma once
#include "exchange/domain/Order.hpp"
#include "exchange/domain/ExchangeEvent.hpp"
#include <chrono>

namespace exchange::tests {

using namespace exchange::domain;

class TestDataFactory {
public:
    static ExchangeEvent create_new_order_event(OrderId id, Symbol symbol, Price price, Quantity qty, Side side) {
        ExchangeEvent ev;
        ev.type = EventType::NewOrder;
        ev.timestamp = std::chrono::system_clock::now();
        ev.new_order = {id, symbol, price, qty, side, OrderType::Limit, TimeInForce::GTC};
        return ev;
    }

    static ExchangeEvent create_cancel_order_event(OrderId id) {
        ExchangeEvent ev;
        ev.type = EventType::CancelOrder;
        ev.timestamp = std::chrono::system_clock::now();
        ev.cancel_order = {id};
        return ev;
    }
};

} // namespace exchange::tests
