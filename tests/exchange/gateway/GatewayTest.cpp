#include "exchange/gateway/Gateway.hpp"
#include "exchange/util/SPSCQueue.hpp"
#include "exchange/tests/TestRegistry.hpp"

using namespace exchange::domain;
using namespace exchange::gateway;
using namespace exchange::util;

TEST(GatewayTest, ReceiveRequest) {
    constexpr std::size_t QueueSize = 1024;
    SPSCQueue<ExchangeEvent, QueueSize> inbound_queue;
    OrderEntryGateway<QueueSize> gateway(inbound_queue);

    OrderRequest req{Symbol("ETHUSD"), 3000, 5, Side::Buy, OrderType::Limit, TimeInForce::GTC};
    
    bool pushed = gateway.receive_request(req);
    EXPECT_TRUE(pushed);

    // Consume from the queue
    ExchangeEvent popped_ev;
    bool popped = inbound_queue.pop(popped_ev);
    EXPECT_TRUE(popped);
    
    EXPECT_EQ(popped_ev.type, EventType::NewOrder);
    EXPECT_EQ(popped_ev.new_order.order_id, 1);
    EXPECT_TRUE(popped_ev.new_order.symbol == Symbol("ETHUSD"));
    EXPECT_EQ(popped_ev.new_order.price, 3000);
    EXPECT_EQ(popped_ev.new_order.quantity, 5);
    
    // Ensure queue is empty now
    bool popped_again = inbound_queue.pop(popped_ev);
    EXPECT_TRUE(!popped_again);
}
