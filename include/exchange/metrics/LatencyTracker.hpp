#pragma once

#include "exchange/domain/Types.hpp"
#include <vector>
#include <algorithm>
#include <numeric>

namespace exchange::metrics {

using namespace exchange::domain;

class LatencyTracker {
public:
    void record(Timestamp start, Timestamp end) {
        auto nanos = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        latencies_.push_back(nanos);
    }

    struct Stats {
        long long min{0};
        long long max{0};
        long long mean{0};
        long long p50{0};
        long long p90{0};
        long long p99{0};
        long long p999{0};
    };

    Stats calculate_stats() {
        if (latencies_.empty()) return {};

        std::sort(latencies_.begin(), latencies_.end());
        
        Stats stats;
        stats.min = latencies_.front();
        stats.max = latencies_.back();
        
        auto sum = std::accumulate(latencies_.begin(), latencies_.end(), 0LL);
        stats.mean = sum / latencies_.size();
        
        stats.p50 = percentile(50.0);
        stats.p90 = percentile(90.0);
        stats.p99 = percentile(99.0);
        stats.p999 = percentile(99.9);
        
        return stats;
    }

private:
    long long percentile(double p) {
        std::size_t idx = static_cast<std::size_t>((p / 100.0) * latencies_.size());
        if (idx >= latencies_.size()) idx = latencies_.size() - 1;
        return latencies_[idx];
    }

    std::vector<long long> latencies_;
};

} // namespace exchange::metrics
