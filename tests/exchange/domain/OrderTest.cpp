#include "exchange/domain/Order.hpp"
#include <cassert>
#include <iostream>

using namespace exchange::domain;

void test_order() {
    std::cout << "  [TEST] Order structure...\n";
    
    Timestamp now = std::chrono::system_clock::now();
    Order order(1, Symbol("BTCUSD"), 50000, 10, now, Side::Buy, OrderType::Limit, TimeInForce::GTC);
    
    assert(order.id == 1);
    assert(order.price == 50000);
    assert(order.remaining_quantity() == 10);
    assert(!order.is_completed());
    
    // Simulate partial fill
    order.executed_quantity = 5;
    assert(order.remaining_quantity() == 5);
    
    // Simulate complete fill
    order.status = OrderStatus::Filled;
    assert(order.is_completed());
}
