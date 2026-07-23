# Performance & Engineering Considerations

## Goal
Achieve deterministic, ultra-low latency matching in the single-digit microsecond or nanosecond range.

## 1. Cache Line Awareness
- False sharing must be eliminated by aligning shared atomics to the cache line size (typically 64 bytes).
- Align data structures: `alignas(64)`.
- Keep the `OrderBook` arrays dense to maximize L1/L2 cache hit rates. Use flat arrays or cache-friendly B-Trees instead of scattered `std::map` nodes where possible.

## 2. Memory Layout
- Hot data (Price, Quantity, OrderId) should be stored contiguously.
- Avoid pointers and indirection in the hot path. Use indices into pre-allocated memory pools instead.
- Pre-allocate all objects during initialization.

## 3. Branch Prediction
- Fast-path operations should be free of unpredictable branches.
- Use `[[likely]]` and `[[unlikely]]` to guide the compiler.
- Avoid virtual functions (`virtual`) in the matching engine hot path.

## 4. Zero Allocation
- `new` and `delete` require system calls and locks, resulting in unpredictable latency spikes.
- Use static object pools, ring buffers, and intrusive lists.

## 5. System Tuning (Production)
- **CPU Isolation / Pinning**: Bind the Matching Engine to isolated CPU cores (`taskset`, `isolcpus`).
- **NUMA**: Ensure memory is allocated on the same NUMA node as the pinned CPU.
- **Kernel Bypass**: In a real production environment, standard socket I/O is bypassed using libraries like DPDK or Solarflare OpenOnload.
