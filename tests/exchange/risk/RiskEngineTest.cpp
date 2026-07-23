#include "exchange/risk/RiskEngine.hpp"
#include <cassert>
#include <iostream>

using namespace exchange::domain;
using namespace exchange::risk;

void test_risk_engine() {
    std::cout << "  [TEST] Risk Engine...\n";
    
    RiskConfig config{
        1000,
        100,
        100000
    };
    
    RiskEngine risk(config);

    // Valid order
    ExchangeEvent::NewOrderPayload valid_order{1, Symbol("BTCUSD"), 50000, 10, Side::Buy, OrderType::Limit, TimeInForce::GTC};
    assert(risk.validate_new_order(valid_order) == RejectReason::None);

    // Fat finger price (too low)
    ExchangeEvent::NewOrderPayload low_price_order{2, Symbol("BTCUSD"), 50, 10, Side::Buy, OrderType::Limit, TimeInForce::GTC};
    assert(risk.validate_new_order(low_price_order) == RejectReason::InvalidPrice);

    // Fat finger price (too high)
    ExchangeEvent::NewOrderPayload high_price_order{3, Symbol("BTCUSD"), 150000, 10, Side::Buy, OrderType::Limit, TimeInForce::GTC};
    assert(risk.validate_new_order(high_price_order) == RejectReason::InvalidPrice);

    // Invalid quantity (0)
    ExchangeEvent::NewOrderPayload zero_qty_order{4, Symbol("BTCUSD"), 50000, 0, Side::Buy, OrderType::Limit, TimeInForce::GTC};
    assert(risk.validate_new_order(zero_qty_order) == RejectReason::InvalidQuantity);

    // Fat finger quantity (too high)
    ExchangeEvent::NewOrderPayload huge_qty_order{5, Symbol("BTCUSD"), 50000, 2000, Side::Buy, OrderType::Limit, TimeInForce::GTC};
    assert(risk.validate_new_order(huge_qty_order) == RejectReason::InvalidQuantity);
}
