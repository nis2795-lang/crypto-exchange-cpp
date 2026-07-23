#pragma once
#include <iostream>

namespace exchange::network {

class ApiGateway {
public:
    void start() {
        std::cout << "[API GATEWAY] Starting Load Balancer & API Gateway...\n";
    }
};

} // namespace exchange::network
