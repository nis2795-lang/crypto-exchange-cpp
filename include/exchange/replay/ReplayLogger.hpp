#pragma once

#include "exchange/domain/ExchangeEvent.hpp"
#include <iostream>

namespace exchange::replay {

using namespace exchange::domain;

class ReplayLogger {
public:
    void on_event(const ExchangeEvent& event) {
        // In a real system, this would memory-map a file and binary log.
        // For simulation, we just print the sequence numbers being logged.
        if (event.type == EventType::NewOrder) {
            std::cout << "[WAL] Logged NewOrder seq=" << event.sequence_number << "\n";
        } else if (event.type == EventType::CancelOrder) {
            std::cout << "[WAL] Logged CancelOrder seq=" << event.sequence_number << "\n";
        } else if (event.type == EventType::Trade) {
            std::cout << "[WAL] Logged Trade seq=" << event.sequence_number << "\n";
        } else if (event.type == EventType::OrderAccepted || 
                   event.type == EventType::OrderFilled || 
                   event.type == EventType::OrderCanceled) {
            std::cout << "[WAL] Logged Execution Report seq=" << event.sequence_number << "\n";
        } else if (event.type == EventType::Reject) {
            std::cout << "[WAL] Logged Reject seq=" << event.sequence_number << "\n";
        }
    }
};

} // namespace exchange::replay
