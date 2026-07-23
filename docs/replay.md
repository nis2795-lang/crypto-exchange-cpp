# Deterministic Replay & Logging

## Objective
To enable exact reproduction of any exchange state by replaying a sequence of input events.

## Write-Ahead Logging (WAL)
Every `Order` arriving at the Matching Engine's input queue is assigned a `SequenceNumber` and a `Timestamp`, and is written to a binary log file by the dedicated Replay Logger thread.

## Replay Architecture
1. **Capture**: The logger uses memory-mapped files (`mmap`) or `io_uring` to asynchronously persist the inbound event stream with zero blocking of the Matching Engine.
2. **Replay Mode**: A specialized executable (`apps/replay`) reads the binary log and pushes the events back into the Matching Engine in a tight loop.

## Benefits
- **Debugging**: If a bug occurs in production, the exact sequence of orders leading up to it can be replayed locally in a debugger.
- **Backtesting**: Trading strategies can be evaluated against the exact historical order flow.
- **Regression Testing**: After optimizing the Matching Engine, we replay a day's worth of traffic and diff the output Trades against the production logs. If they match bit-for-bit, determinism is maintained.
