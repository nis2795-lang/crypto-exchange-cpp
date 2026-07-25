#pragma once

#include "exchange/domain/ExchangeEvent.hpp"
#include "exchange/util/Logger.hpp"
#include <iostream>
#include <unordered_map>
#include <sstream>

namespace exchange::marketdata {

using namespace exchange::domain;
using namespace exchange::util;

class MarketDataPublisher {
public:
    explicit MarketDataPublisher(ILogger& logger = GlobalLogger::get()) 
        : logger_(logger) {}

    void on_event(const ExchangeEvent& event) {
        if (event.type == EventType::Trade) {
            const auto& t = event.trade;
            std::ostringstream oss;
            oss << "[MARKET DATA] Trade: " << t.symbol.view() 
                      << " @ $" << t.price << " | Vol: " << t.quantity;
            logger_.info(oss.str());
            
            auto& stats = symbol_stats_[t.symbol];
            stats.last_price = t.price;
            stats.volume += t.quantity;
        }
        // Could also listen to IncrementalBook/Snapshot events
    }

private:
    ILogger& logger_;
    struct Stats {
        Price last_price{0};
        Quantity volume{0};
    };
    std::unordered_map<Symbol, Stats> symbol_stats_;
};

} // namespace exchange::marketdata
