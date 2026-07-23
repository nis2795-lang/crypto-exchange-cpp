# Crypto Exchange

A production-inspired Crypto Exchange built in Modern C++17 demonstrating exchange architecture, ultra-low latency techniques, deterministic matching, market data distribution, replay infrastructure, and performance engineering.

## Milestone 1 — Foundation

The core domain model types have been designed and implemented in `include/exchange/common/`.
- Zero-allocation hot path
- Strongly typed (C++17 `enum class`)
- Immutable where practical
- `constexpr` and `[[nodiscard]]` used appropriately.

## Building

```bash
mkdir build && cd build
cmake ..
make
```

## Architecture

See `docs/architecture.md` for thread modeling and module dependencies.
