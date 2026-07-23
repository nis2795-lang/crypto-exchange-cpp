#include "exchange/marketdata/MarketDataPublisher.hpp"
#include <cassert>
#include <iostream>

using namespace exchange::domain;
using namespace exchange::marketdata;

void test_market_data() {
    std::cout << "  [TEST] Market Data Publisher...\n";
    
    MarketDataPublisher publisher;
    Timestamp now = std::chrono::system_clock::now();
    
    ExchangeEvent ev;
    ev.type = EventType::Trade;
    ev.timestamp = now;
    ev.trade = {1, 10, 11, Symbol("BTCUSD"), 50000, 5, Side::Sell};
    
    publisher.on_event(ev);
    // There are no getters, but we just verify it doesn't crash
}
