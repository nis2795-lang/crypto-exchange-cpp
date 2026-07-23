# Software Architecture

## Core Design Principle
The matching engine is the heart of the system. It should:
- Never block
- Never allocate memory in the hot path
- Never access disk
- Never perform network I/O
- Never take locks
- Never perform logging
- Never call printf
- Never make system calls

## Thread Model
- **Thread 1: Gateway -> Risk -> Matching Engine -> Trade Generation** (Single-threaded ownership of the matching engine keeps the hot path deterministic and lock-free.)
- **Thread 2: Market Data Publisher** (Dedicated to broadcasting updates.)
- **Thread 3: Replay Logger** (Asynchronously writes events to disk.)
- **Thread 4: Metrics Collector** (Collects latency, throughput, queue depths, and other telemetry without blocking the hot path.)
- **Thread 5: REST API** (Accepts client requests and forwards them to the gateway.)

## Data Flow
Client -> Gateway -> Validation -> Risk -> Matching Engine -> Trade Created -> Market Data -> Replay Log -> Analytics
