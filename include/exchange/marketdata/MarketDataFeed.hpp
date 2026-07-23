#pragma once

#include "exchange/domain/Types.hpp"
#include "exchange/domain/Trade.hpp"
#include <vector>

namespace exchange::marketdata {

using namespace exchange::domain;

// Represents a single L2 update (add, modify, delete)
struct L2Update {
    Symbol symbol;
    Price price;
    Quantity volume;
    Side side;
    uint64_t sequence_number;
};

class MarketDataPublisher {
public:
    // In production, this would publish to a UDP multicast socket or a WebSocket stream.
    // For the test/mock, we just store the updates.
    void publish_trade(const Trade& trade) {
        published_trades_.push_back(trade);
    }

    void publish_l2_update(const L2Update& update) {
        published_updates_.push_back(update);
    }
    
    [[nodiscard]] const std::vector<Trade>& get_trades() const { return published_trades_; }
    [[nodiscard]] const std::vector<L2Update>& get_updates() const { return published_updates_; }

private:
    std::vector<Trade> published_trades_;
    std::vector<L2Update> published_updates_;
};

} // namespace exchange::marketdata
