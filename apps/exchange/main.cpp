#include "exchange/gateway/Gateway.hpp"
#include "exchange/matching/MatchingEngine.hpp"
#include "exchange/risk/RiskEngine.hpp"
#include "exchange/ordermanager/OrderManager.hpp"
#include "exchange/marketdata/MarketDataPublisher.hpp"
#include "exchange/replay/ReplayLogger.hpp"
#include "exchange/metrics/MetricsCollector.hpp"
#include "exchange/util/SPSCQueue.hpp"
#include "exchange/network/ApiGateway.hpp"
#include "exchange/network/RestApi.hpp"
#include "exchange/network/WebSocketApi.hpp"
#include "exchange/network/FixGateway.hpp"
#include "exchange/network/WebSocketBroadcast.hpp"
#include <iostream>
#include <thread>
#include <atomic>
#include <vector>

using namespace exchange::domain;
using namespace exchange::gateway;
using namespace exchange::matching;
using namespace exchange::risk;
using namespace exchange::ordermanager;
using namespace exchange::marketdata;
using namespace exchange::replay;
using namespace exchange::metrics;
using namespace exchange::util;

constexpr std::size_t QueueSize = 1024;

int main() {
    using namespace exchange::network;

    std::cout << "========================================\n";
    std::cout << "  Crypto Exchange Simulation Runner\n";
    std::cout << "========================================\n\n";

    // 0. Initialize Edge Network Services
    ApiGateway api_gateway;
    RestApi rest_api;
    WebSocketApi ws_api;
    FixGateway fix_gateway;
    WebSocketBroadcast ws_broadcast;

    api_gateway.start();
    rest_api.start();
    ws_api.start();
    fix_gateway.start();
    ws_broadcast.start();
    std::cout << "\n";

    // 1. Thread Communication Queues (Zero Shared State)
    SPSCQueue<ExchangeEvent, QueueSize> gw_to_risk_q;
    SPSCQueue<ExchangeEvent, QueueSize> risk_to_me_q;
    
    // Fan-out from Matching Engine
    SPSCQueue<ExchangeEvent, QueueSize> me_to_md_q;
    SPSCQueue<ExchangeEvent, QueueSize> me_to_replay_q;

    // Fan-out from Replay to Metrics
    SPSCQueue<ExchangeEvent, QueueSize> replay_to_metrics_q;

    std::atomic<bool> running{true};

    // 2. Risk Thread
    std::thread risk_thread([&]() {
        RiskConfig config{1000, 10, 100000};
        RiskEngine risk(config);
        ExchangeEvent ev;
        
        while (running.load(std::memory_order_relaxed)) {
            if (gw_to_risk_q.pop(ev)) {
                if (ev.type == EventType::NewOrder) {
                    auto reason = risk.validate_new_order(ev.new_order);
                    if (reason == RejectReason::None) {
                        while (!risk_to_me_q.push(ev)) {}
                    } else {
                        // Forward reject directly to matching engine so it gets sequenced and broadcasted
                        ExchangeEvent reject_ev;
                        reject_ev.type = EventType::Reject;
                        reject_ev.timestamp = std::chrono::system_clock::now();
                        reject_ev.reject = {ev.new_order.order_id, reason};
                        while (!risk_to_me_q.push(ev)) {} // Keep original order for tracking
                        while (!risk_to_me_q.push(reject_ev)) {}
                    }
                } else if (ev.type == EventType::CancelOrder) {
                    while (!risk_to_me_q.push(ev)) {}
                }
            }
        }
    });

    // 3. Matching Thread
    std::thread matching_thread([&]() {
        OrderManager order_manager;
        MatchingEngine<QueueSize> matching_engine(order_manager, me_to_replay_q, me_to_md_q);
        ExchangeEvent ev;
        
        while (running.load(std::memory_order_relaxed)) {
            if (risk_to_me_q.pop(ev)) {
                matching_engine.on_event(ev);
            }
        }
    });

    // 4. Market Data Thread
    std::thread md_thread([&]() {
        MarketDataPublisher md;
        ExchangeEvent ev;
        while (running.load(std::memory_order_relaxed)) {
            if (me_to_md_q.pop(ev)) {
                md.on_event(ev);
                ws_broadcast.on_event(ev);
            }
        }
    });

    // 5. Replay Thread
    std::thread replay_thread([&]() {
        ReplayLogger logger;
        ExchangeEvent ev;
        while (running.load(std::memory_order_relaxed)) {
            if (me_to_replay_q.pop(ev)) {
                logger.on_event(ev);
                while (!replay_to_metrics_q.push(ev)) {}
            }
        }
    });

    // 6. Metrics Thread
    MetricsCollector metrics;
    std::thread metrics_thread([&]() {
        ExchangeEvent ev;
        while (running.load(std::memory_order_relaxed)) {
            if (replay_to_metrics_q.pop(ev)) {
                metrics.on_event(ev);
            }
        }
    });

    // Gateway
    OrderEntryGateway<QueueSize> gateway(gw_to_risk_q);

    auto send_order = [&](Price price, Quantity qty, Side side) {
        std::cout << "[GATEWAY] Received " << (side == Side::Buy ? "BUY " : "SELL ")
                  << qty << " BTCUSD @ $" << price << "\n";
        gateway.receive_request({Symbol("BTCUSD"), price, qty, side, OrderType::Limit, TimeInForce::GTC});
    };

    // 1. Build the book (Provide liquidity)
    send_order(50000, 10, Side::Buy);
    send_order(49950, 5, Side::Buy);
    send_order(50100, 10, Side::Sell);
    send_order(50150, 20, Side::Sell);

    std::cout << "\n--- Sending aggressive SELL to cross the spread ---\n";
    send_order(49950, 12, Side::Sell);

    // Wait a brief moment for the lock-free queues to flush
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Initiate shutdown
    running.store(false, std::memory_order_relaxed);
    
    // Join threads
    risk_thread.join();
    matching_thread.join();
    md_thread.join();
    replay_thread.join();
    metrics_thread.join();

    std::cout << "\n--- Final Metrics ---\n";
    metrics.print_metrics();

    std::cout << "\n========================================\n";
    std::cout << "  Simulation Complete\n";
    std::cout << "========================================\n";

    return 0;
}
