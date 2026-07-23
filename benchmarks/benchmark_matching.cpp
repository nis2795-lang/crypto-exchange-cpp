#include "exchange/matching/MatchingEngine.hpp"
#include "exchange/metrics/LatencyTracker.hpp"
#include <iostream>
#include <vector>
#include <chrono>

using namespace exchange::domain;
using namespace exchange::matching;
using namespace exchange::metrics;
using namespace exchange::ordermanager;
using namespace exchange::util;

int main() {
    std::cout << "Starting Matching Engine Microbenchmark...\n";
    
    constexpr std::size_t QueueSize = 16384; // Bigger queue for benchmarks so we don't block
    SPSCQueue<ExchangeEvent, QueueSize> replay_q;
    SPSCQueue<ExchangeEvent, QueueSize> md_q;

    OrderManager order_manager;
    MatchingEngine<QueueSize> engine(order_manager, replay_q, md_q);
    LatencyTracker tracker;
    
    const int num_iterations = 100'000;
    Timestamp now = std::chrono::system_clock::now();
    
    auto submit_new_order = [&](OrderId id, Price price, Quantity qty, Side side, TimeInForce tif) {
        ExchangeEvent ev;
        ev.type = EventType::NewOrder;
        ev.timestamp = now;
        ev.new_order = {id, Symbol("BTCUSD"), price, qty, side, OrderType::Limit, tif};
        engine.on_event(ev);
    };

    // Pre-populate the book
    for (int i = 0; i < 1000; ++i) {
        submit_new_order(i, 50000 - i, 10, Side::Buy, TimeInForce::GTC);
    }
    for (int i = 0; i < 1000; ++i) {
        submit_new_order(1000 + i, 50100 + i, 10, Side::Sell, TimeInForce::GTC);
    }
    
    auto drain = [&]() {
        ExchangeEvent ev;
        while(replay_q.pop(ev)){}
        while(md_q.pop(ev)){}
    };
    drain();

    std::cout << "Book initialized. Running " << num_iterations << " aggressive iterations...\n";

    OrderId id = 2000;
    for (int i = 0; i < num_iterations; ++i) {
        ExchangeEvent ev;
        ev.type = EventType::NewOrder;
        ev.timestamp = std::chrono::system_clock::now();
        ev.new_order = {id++, Symbol("BTCUSD"), 50100, 10, Side::Buy, OrderType::Limit, TimeInForce::IOC};
        
        auto start = std::chrono::system_clock::now();
        engine.on_event(ev);
        auto end = std::chrono::system_clock::now();
        
        tracker.record(start, end);
        
        submit_new_order(id++, 50100, 10, Side::Sell, TimeInForce::GTC);
        drain();
    }

    auto stats = tracker.calculate_stats();
    std::cout << "------------------------------------------\n";
    std::cout << "Matching Engine Latency (nanoseconds)\n";
    std::cout << "------------------------------------------\n";
    std::cout << "Min:  " << stats.min << " ns\n";
    std::cout << "Mean: " << stats.mean << " ns\n";
    std::cout << "p50:  " << stats.p50 << " ns\n";
    std::cout << "p90:  " << stats.p90 << " ns\n";
    std::cout << "p99:  " << stats.p99 << " ns\n";
    std::cout << "p99.9:" << stats.p999 << " ns\n";
    std::cout << "Max:  " << stats.max << " ns\n";
    std::cout << "------------------------------------------\n";

    return 0;
}
