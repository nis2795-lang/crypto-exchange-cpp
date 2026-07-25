#include "exchange/orderbook/OrderBook.hpp"
#include "exchange/tests/TestRegistry.hpp"

using namespace exchange::domain;
using namespace exchange::orderbook;

TEST(OrderBookTest, AddAndCancelOrders) {
    OrderBook book(Symbol("BTCUSD"));
    
    Timestamp now = std::chrono::system_clock::now();
    
    Order o1(1, Symbol("BTCUSD"), 50000, 10, now, Side::Buy, OrderType::Limit, TimeInForce::GTC);
    Order o2(2, Symbol("BTCUSD"), 50010, 5, now, Side::Buy, OrderType::Limit, TimeInForce::GTC);
    Order o3(3, Symbol("BTCUSD"), 50050, 20, now, Side::Sell, OrderType::Limit, TimeInForce::GTC);
    Order o4(4, Symbol("BTCUSD"), 50050, 15, now, Side::Sell, OrderType::Limit, TimeInForce::GTC);
    
    book.add_order(&o1);
    book.add_order(&o2);
    book.add_order(&o3);
    book.add_order(&o4);
    
    PriceLevel* best_bid = book.best_bid();
    EXPECT_TRUE(best_bid != nullptr);
    EXPECT_EQ(best_bid->price(), 50010);
    EXPECT_EQ(best_bid->volume(), 5);
    
    PriceLevel* best_ask = book.best_ask();
    EXPECT_TRUE(best_ask != nullptr);
    EXPECT_EQ(best_ask->price(), 50050);
    EXPECT_EQ(best_ask->volume(), 35); // 20 + 15
    
    // Cancel o4
    book.cancel_order(4);
    EXPECT_EQ(best_ask->volume(), 20);
    
    // Cancel o2
    book.cancel_order(2);
    best_bid = book.best_bid();
    EXPECT_EQ(best_bid->price(), 50000); // 50010 was removed, next is 50000
    EXPECT_EQ(best_bid->volume(), 10);
}
