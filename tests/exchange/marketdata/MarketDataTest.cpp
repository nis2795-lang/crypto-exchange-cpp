#include "exchange/marketdata/MarketDataPublisher.hpp"
#include "exchange/tests/TestRegistry.hpp"

using namespace exchange::domain;
using namespace exchange::marketdata;

TEST(MarketDataTest, ProcessTradeEvent) {
    MarketDataPublisher publisher;
    Timestamp now = std::chrono::system_clock::now();
    
    ExchangeEvent ev;
    ev.type = EventType::Trade;
    ev.timestamp = now;
    ev.trade = {1, 10, 11, Symbol("BTCUSD"), 50000, 5, Side::Sell};
    
    publisher.on_event(ev);
    // Just verify it doesn't crash
    EXPECT_TRUE(true);
}
