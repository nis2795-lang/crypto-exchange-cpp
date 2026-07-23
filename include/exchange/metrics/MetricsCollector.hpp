#pragma once

#include "exchange/domain/ExchangeEvent.hpp"
#include <iostream>

namespace exchange::metrics {

using namespace exchange::domain;

class MetricsCollector {
public:
    void on_event(const ExchangeEvent& event) {
        if (event.type == EventType::NewOrder) {
            orders_received_++;
        } else if (event.type == EventType::Trade) {
            trades_executed_++;
        } else if (event.type == EventType::Reject) {
            orders_rejected_++;
        }
    }
    
    void print_metrics() const {
        std::cout << "[METRICS] Orders Received: " << orders_received_ << "\n";
        std::cout << "[METRICS] Trades Executed: " << trades_executed_ << "\n";
        std::cout << "[METRICS] Orders Rejected: " << orders_rejected_ << "\n";
    }

private:
    uint64_t orders_received_{0};
    uint64_t trades_executed_{0};
    uint64_t orders_rejected_{0};
};

} // namespace exchange::metrics
