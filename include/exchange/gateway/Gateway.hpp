#pragma once

#include "exchange/domain/ExchangeEvent.hpp"
#include "exchange/util/SPSCQueue.hpp"
#include <chrono>

namespace exchange::gateway {

using namespace exchange::domain;

struct OrderRequest {
    Symbol symbol;
    Price price;
    Quantity quantity;
    Side side;
    OrderType type;
    TimeInForce tif;
};

template <std::size_t QueueCapacity>
class OrderEntryGateway {
public:
    explicit OrderEntryGateway(util::SPSCQueue<ExchangeEvent, QueueCapacity>& inbound_queue)
        : inbound_queue_(inbound_queue) {}

    bool receive_request(const OrderRequest& req) noexcept {
        OrderId id = ++next_order_id_;
        
        ExchangeEvent ev;
        ev.sequence_number = 0; // Set by event bus if directly published, but here we push to a queue for the risk/matching to consume
        ev.type = EventType::NewOrder;
        ev.timestamp = std::chrono::system_clock::now();
        ev.new_order = {id, req.symbol, req.price, req.quantity, req.side, req.type, req.tif};
        
        return inbound_queue_.push(ev);
    }

private:
    util::SPSCQueue<ExchangeEvent, QueueCapacity>& inbound_queue_;
    OrderId next_order_id_{0};
};

} // namespace exchange::gateway
