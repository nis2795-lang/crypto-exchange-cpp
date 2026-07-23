#pragma once
#include <iostream>

namespace exchange::network {

class WebSocketApi {
public:
    void start() {
        std::cout << "[WS API] Listening for WebSocket connections on :8081\n";
    }
};

} // namespace exchange::network
