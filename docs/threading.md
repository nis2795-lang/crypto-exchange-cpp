# Threading & Synchronization Strategy

## Overview
The `crypto-exchange` uses a pinned, multi-thread architecture where each thread has a distinct, single responsibility. We avoid locks (`std::mutex`) entirely in the hot path, relying instead on SPSC (Single-Producer Single-Consumer) lock-free ring buffers for inter-thread communication.

## Thread Topology

### 1. Matching Engine Thread (The Hot Path)
- **Affinity**: Pinned to an isolated CPU core.
- **Responsibility**: Order validation, Risk management, and core Matching.
- **Constraints**: 
  - ZERO dynamic memory allocations (`new`/`delete`).
  - ZERO system calls.
  - ZERO blocking operations.
- **Input**: Reads from a lock-free queue fed by the Gateway.
- **Output**: Writes Trades and Book Updates to a disruptor-style ring buffer.

### 2. Gateway Thread(s)
- **Responsibility**: Terminates network connections (TCP/WebSocket), parses FIX/JSON messages, and translates them into internal binary `Order` structs.
- **Output**: Pushes `Order` structs to the Matching Engine's input queue.

### 3. Market Data Thread
- **Responsibility**: Consumes Trades and Book Updates from the Matching Engine and broadcasts them to clients.
- **Mechanism**: Maintains a snapshot of the public L2/L3 book to serve new connections, and fans out incremental updates.

### 4. Replay / Logging Thread
- **Responsibility**: Asynchronously writes all sequence-numbered events to a memory-mapped file for crash recovery and determinism analysis.

## Synchronization
We utilize cache-line padded `std::atomic` variables and memory barriers (`std::memory_order_acquire`, `std::memory_order_release`) for all inter-thread handoffs to prevent false sharing and ensure maximum throughput.
