#include "exchange/orderbook/OrderBook.hpp"
#include <cassert>
#include <iostream>

using namespace exchange::domain;
using namespace exchange::orderbook;

void test_orderbook() {
    std::cout << "  [TEST] OrderBook...\n";
    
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
    assert(best_bid != nullptr);
    assert(best_bid->price() == 50010);
    assert(best_bid->volume() == 5);
    
    PriceLevel* best_ask = book.best_ask();
    assert(best_ask != nullptr);
    assert(best_ask->price() == 50050);
    assert(best_ask->volume() == 35); // 20 + 15
    
    // Cancel o4
    book.cancel_order(4);
    assert(best_ask->volume() == 20);
    
    // Cancel o2
    book.cancel_order(2);
    best_bid = book.best_bid();
    assert(best_bid->price() == 50000); // 50010 was removed, next is 50000
    assert(best_bid->volume() == 10);
}
