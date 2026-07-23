#include "exchange/replay/ReplayLogger.hpp"
#include <cassert>
#include <iostream>

using namespace exchange::domain;
using namespace exchange::replay;

void test_replay() {
    std::cout << "  [TEST] Replay Logger...\n";
    
    ReplayLogger logger;
    Timestamp now = std::chrono::system_clock::now();
    
    ExchangeEvent ev;
    ev.type = EventType::NewOrder;
    ev.sequence_number = 1;
    ev.timestamp = now;
    ev.new_order = {1, Symbol("ETHUSD"), 3000, 10, Side::Buy, OrderType::Limit, TimeInForce::GTC};
    
    logger.on_event(ev);
    // Verification would involve mock streams in a real test
}
