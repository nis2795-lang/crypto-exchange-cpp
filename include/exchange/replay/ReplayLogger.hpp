#pragma once
#include "exchange/domain/ExchangeEvent.hpp"
#include "exchange/util/Logger.hpp"
#include <iostream>
#include <sstream>

namespace exchange::replay {
using namespace exchange::domain;
using namespace exchange::util;

class ReplayLogger {
public:
    explicit ReplayLogger(ILogger& logger = GlobalLogger::get())
        : logger_(logger) {}

    void on_event(const ExchangeEvent& event) {
        // In a real system, this would memory-map a file and binary log.
        // For simulation, we just print the sequence numbers being logged.
        std::ostringstream oss;
        bool log_it = true;

        if (event.type == EventType::NewOrder) {
            oss << "[WAL] Logged NewOrder seq=" << event.sequence_number;
        } else if (event.type == EventType::CancelOrder) {
            oss << "[WAL] Logged CancelOrder seq=" << event.sequence_number;
        } else if (event.type == EventType::Trade) {
            oss << "[WAL] Logged Trade seq=" << event.sequence_number;
        } else if (event.type == EventType::OrderAccepted || 
                   event.type == EventType::OrderFilled || 
                   event.type == EventType::OrderCanceled) {
            oss << "[WAL] Logged Execution Report seq=" << event.sequence_number;
        } else if (event.type == EventType::Reject) {
            oss << "[WAL] Logged Reject seq=" << event.sequence_number;
        } else {
            log_it = false;
        }
        
        if (log_it) {
            logger_.info(oss.str());
        }
    }

private:
    ILogger& logger_;
};
} // namespace exchange::replay
