#include "exchange/gateway/Gateway.hpp"
#include "exchange/util/SPSCQueue.hpp"
#include <cassert>
#include <iostream>

using namespace exchange::domain;
using namespace exchange::gateway;
using namespace exchange::util;

void test_gateway() {
    std::cout << "  [TEST] Gateway & SPSC Queue...\n";
    
    constexpr std::size_t QueueSize = 1024;
    SPSCQueue<ExchangeEvent, QueueSize> inbound_queue;
    OrderEntryGateway<QueueSize> gateway(inbound_queue);

    OrderRequest req{Symbol("ETHUSD"), 3000, 5, Side::Buy, OrderType::Limit, TimeInForce::GTC};
    
    bool pushed = gateway.receive_request(req);
    assert(pushed);

    // Consume from the queue
    ExchangeEvent popped_ev;
    bool popped = inbound_queue.pop(popped_ev);
    assert(popped);
    
    assert(popped_ev.type == EventType::NewOrder);
    assert(popped_ev.new_order.order_id == 1);
    assert(popped_ev.new_order.symbol == Symbol("ETHUSD"));
    assert(popped_ev.new_order.price == 3000);
    assert(popped_ev.new_order.quantity == 5);
    
    // Ensure queue is empty now
    bool popped_again = inbound_queue.pop(popped_ev);
    assert(!popped_again);
}
