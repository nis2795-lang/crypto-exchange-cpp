# Benchmarking Methodology

## Overview
We benchmark the core matching engine to ensure our changes do not introduce latency regressions. 

## Tooling
- We use Google Benchmark (`benchmark` target) to measure micro-latencies of individual operations (e.g., adding an order, crossing the spread).
- End-to-end latency is measured from the Gateway input queue to the Market Data output ring buffer.

## Methodology
- Warm up the CPU caches before measuring.
- Measure percentiles: 50th (median), 90th, 99th, and 99.9th. Average latency can be deceptive due to outliers.
- Generate realistic workloads (bimodal distributions, varying order sizes, varying spread distances).
- Compile with `-O3 -march=native -DNDEBUG` for all benchmarks.

## Reproducibility
- Disable CPU frequency scaling (Turbo Boost / SpeedStep) when running benchmarks to reduce variance.
- Isolate the benchmark to a dedicated core.
