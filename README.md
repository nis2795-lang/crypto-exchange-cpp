# 🚀 Crypto Exchange C++ (Low Latency Trading Engine)

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS-lightgrey)
![Build](https://img.shields.io/badge/Build-Passing-brightgreen)
![License](https://img.shields.io/badge/License-MIT-green)

A high-performance event-driven cryptocurrency exchange written in Modern C++17.

This project was built to explore the architecture behind professional electronic trading systems including order management, matching engines, market data dissemination, risk validation, replay logging, and low-latency event processing.

The design emphasizes modularity, performance, and clean software engineering practices commonly found in high-performance backend systems.

---

# Features

- Modern C++17
- Event-driven architecture
- Limit Order Book
- Price-Time Priority Matching Engine
- Order Gateway
- Risk Validation Engine
- Market Data Publisher
- Write Ahead Log (Replay Engine)
- Custom Testing Framework
- Automatic Test Registration
- Benchmark Mode
- Test Filtering
- Dependency Injected Logger (ILogger)
- ConsoleLogger / NullLogger
- Exception-safe Test Runner

---

# System Architecture

```
                 Client
                    │
                    ▼
              Gateway
                    │
             NewOrder Event
                    │
                    ▼
            Event Bus / Queue
                    │
      ┌─────────────┼─────────────┐
      ▼             ▼             ▼
 Risk Engine    Replay(WAL)   Metrics
      │
      ▼
 Order Manager
      │
      ▼
 Matching Engine
      │
      ▼
 Market Data Publisher
```

---

# Components

## Gateway

Receives client requests and converts them into internal exchange events.

---

## Risk Engine

Validates incoming orders before they reach the matching engine.

Examples:

- Invalid quantity
- Invalid price
- Unsupported symbol

---

## Matching Engine

Implements price-time priority matching.

Supports

- Full Match
- Partial Match
- Remaining Quantity
- Trade Generation

---

## Order Book

Maintains bid and ask books.

Responsible for

- Add Order
- Cancel Order
- Matching
- Best Bid
- Best Ask

---

## Market Data Publisher

Publishes executed trades.

Uses dependency injected ILogger.

---

## Replay Logger (Write Ahead Log)

Records every exchange event.

Can later be replayed for debugging or recovery.

---

# Testing Framework

The project contains a lightweight testing framework inspired by GoogleTest.

Features include

- TEST() macro
- EXPECT_EQ()
- EXPECT_TRUE()
- Automatic test registration
- Exception-safe execution
- Test filtering
- Benchmark mode
- Rich failure diagnostics

Example:

```
./exchange_tests

./exchange_tests --matching

./exchange_tests --benchmark
```

---

# Benchmarking

Benchmark mode automatically disables logging using NullLogger.

This ensures measured latency reflects the matching engine instead of console I/O.

---

# Design Principles

- SOLID Principles
- Dependency Injection
- RAII
- Separation of Concerns
- Low Coupling
- High Cohesion
- Exception Safety

---

# Technologies

- C++17
- STL
- Templates
- Smart Pointers
- constexpr
- std::chrono
- Modern CMake (planned)

---

# Build

```
clang++ -std=c++17 -Iinclude \
tests/test_main.cpp \
tests/exchange/domain/SymbolTest.cpp \
tests/exchange/domain/OrderTest.cpp \
tests/exchange/orderbook/OrderBookTest.cpp \
tests/exchange/matching/MatchingEngineTest.cpp \
tests/exchange/risk/RiskEngineTest.cpp \
tests/exchange/gateway/GatewayTest.cpp \
tests/exchange/marketdata/MarketDataTest.cpp \
tests/exchange/replay/ReplayTest.cpp \
-o exchange_tests
```

---

# Run

Run all tests

```
./exchange_tests
```

Run matching tests

```
./exchange_tests --matching
```

Run benchmark

```
./exchange_tests --benchmark
```

---

# Future Improvements

- FIX Protocol Gateway
- Market Orders
- Iceberg Orders
- IOC/FOK Orders
- Lock-Free Event Bus
- Multi-threaded Matching
- Shared Memory Market Data
- Linux Performance Profiling
- GitHub Actions CI
- Code Coverage

---

# Project Goals

This project is intended as a learning and engineering exercise inspired by modern electronic trading platforms.

The focus is on clean architecture, low-latency design principles, and production-quality C++ engineering rather than implementing a complete financial exchange.

---

# Author

**Nisarg Sisodiya**

Senior Software Engineer

Modern C++ | Backend Systems | Low Latency | Distributed Systems | Performance Engineering
