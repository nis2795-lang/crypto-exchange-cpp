#pragma once

#include "exchange/domain/Order.hpp"
#include <unordered_map>

namespace exchange::ordermanager {

class OrderManager {
public:
    OrderManager() = default;
    
    ~OrderManager() {
        for (auto& [id, order] : orders_) {
            delete order;
        }
    }

    domain::Order* create_order(const domain::Order& req) {
        domain::Order* order = new domain::Order(req);
        orders_[order->id] = order;
        return order;
    }

    domain::Order* get_order(domain::OrderId id) {
        auto it = orders_.find(id);
        return it != orders_.end() ? it->second : nullptr;
    }

    void remove_order(domain::OrderId id) {
        auto it = orders_.find(id);
        if (it != orders_.end()) {
            delete it->second;
            orders_.erase(it);
        }
    }

private:
    std::unordered_map<domain::OrderId, domain::Order*> orders_;
};

} // namespace exchange::ordermanager
