#pragma once

#include "exchange/domain/Types.hpp"

namespace exchange::domain {

enum class EventType : uint8_t {
    NewOrder,
    CancelOrder,
    ModifyOrder,
    Trade,
    Reject,
    OrderAccepted,
    OrderFilled,
    OrderCanceled,
    Snapshot,
    IncrementalBook
};

struct ExchangeEvent {
    uint64_t sequence_number;
    EventType type;
    Timestamp timestamp;
    
    struct NewOrderPayload {
        OrderId order_id;
        Symbol symbol;
        Price price;
        Quantity quantity;
        Side side;
        OrderType type;
        TimeInForce tif;
    };
    
    struct CancelOrderPayload {
        OrderId order_id;
        Symbol symbol;
    };
    
    struct TradePayload {
        TradeId trade_id;
        OrderId maker_id;
        OrderId taker_id;
        Symbol symbol;
        Price price;
        Quantity quantity;
        Side maker_side;
    };
    
    struct RejectPayload {
        OrderId order_id;
        RejectReason reason;
    };
    
    struct OrderExecutionPayload {
        OrderId order_id;
        Quantity executed_quantity;
        Quantity remaining_quantity;
        OrderStatus status;
    };

    union {
        NewOrderPayload new_order;
        CancelOrderPayload cancel_order;
        TradePayload trade;
        RejectPayload reject;
        OrderExecutionPayload execution;
    };
    
    ExchangeEvent() {}
};

} // namespace exchange::domain
