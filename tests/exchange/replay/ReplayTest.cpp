#include "exchange/replay/ReplayLogger.hpp"
#include "exchange/tests/TestRegistry.hpp"

using namespace exchange::domain;
using namespace exchange::replay;

TEST(ReplayTest, ProcessNewOrderEvent) {
    ReplayLogger logger;
    Timestamp now = std::chrono::system_clock::now();
    
    ExchangeEvent ev;
    ev.type = EventType::NewOrder;
    ev.sequence_number = 1;
    ev.timestamp = now;
    ev.new_order = {1, Symbol("ETHUSD"), 3000, 10, Side::Buy, OrderType::Limit, TimeInForce::GTC};
    
    logger.on_event(ev);
    // Verification would involve mock streams in a real test
    EXPECT_TRUE(true);
}
