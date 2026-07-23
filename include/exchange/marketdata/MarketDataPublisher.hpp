#pragma once

#include "exchange/domain/ExchangeEvent.hpp"
#include <iostream>
#include <unordered_map>

namespace exchange::marketdata {

using namespace exchange::domain;

class MarketDataPublisher {
public:
    void on_event(const ExchangeEvent& event) {
        if (event.type == EventType::Trade) {
            const auto& t = event.trade;
            std::cout << "[MARKET DATA] Trade: " << t.symbol.view() 
                      << " @ $" << t.price << " | Vol: " << t.quantity << "\n";
            
            auto& stats = symbol_stats_[t.symbol];
            stats.last_price = t.price;
            stats.volume += t.quantity;
        }
        // Could also listen to IncrementalBook/Snapshot events
    }

private:
    struct Stats {
        Price last_price{0};
        Quantity volume{0};
    };
    std::unordered_map<Symbol, Stats> symbol_stats_;
};

} // namespace exchange::marketdata
