#include "exchange/domain/Order.hpp"
#include "exchange/tests/TestRegistry.hpp"

using namespace exchange::domain;

TEST(OrderTest, InitializationAndFills) {
    Timestamp now = std::chrono::system_clock::now();
    Order order(1, Symbol("BTCUSD"), 50000, 10, now, Side::Buy, OrderType::Limit, TimeInForce::GTC);
    
    EXPECT_EQ(order.id, 1);
    EXPECT_EQ(order.price, 50000);
    EXPECT_EQ(order.remaining_quantity(), 10);
    EXPECT_TRUE(!order.is_completed());
    
    // Simulate partial fill
    order.executed_quantity = 5;
    EXPECT_EQ(order.remaining_quantity(), 5);
    
    // Simulate complete fill
    order.status = OrderStatus::Filled;
    EXPECT_TRUE(order.is_completed());
}
