#pragma once

#include "exchange/domain/ExchangeEvent.hpp"

namespace exchange::risk {

using namespace exchange::domain;

struct RiskConfig {
    Quantity max_order_quantity;
    Price min_price;
    Price max_price;
};

class RiskEngine {
public:
    explicit RiskEngine(const RiskConfig& config) : config_(config) {}

    RejectReason validate_new_order(const ExchangeEvent::NewOrderPayload& req) const {
        if (req.quantity == 0 || req.quantity > config_.max_order_quantity) {
            return RejectReason::InvalidQuantity;
        }
        if (req.price < config_.min_price || req.price > config_.max_price) {
            return RejectReason::InvalidPrice;
        }
        return RejectReason::None;
    }

private:
    RiskConfig config_;
};

} // namespace exchange::risk
