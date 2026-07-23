#pragma once
#include "exchange/domain/ExchangeEvent.hpp"
#include <iostream>

namespace exchange::network {

using namespace exchange::domain;

class WebSocketBroadcast {
public:
    void start() {
        std::cout << "[WS BROADCAST] Started publisher for public market data...\n";
    }

    void on_event(const ExchangeEvent& ev) {
        if (ev.type == EventType::Trade) {
            std::cout << "[WS BROADCAST] Publishing Trade Update -> " 
                      << ev.trade.symbol.to_string() << " @ " << ev.trade.price << "\n";
        }
    }
};

} // namespace exchange::network
