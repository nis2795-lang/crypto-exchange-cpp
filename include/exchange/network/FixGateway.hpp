#pragma once
#include <iostream>

namespace exchange::network {

class FixGateway {
public:
    void start() {
        std::cout << "[FIX GATEWAY] Listening for FIX 4.4 sessions on :9898\n";
    }
};

} // namespace exchange::network
