#pragma once
#include <iostream>

namespace exchange::network {

class RestApi {
public:
    void start() {
        std::cout << "[REST API] Listening for HTTP requests on :8080\n";
    }
};

} // namespace exchange::network
