# Phase 4: High-Frequency Trading System in C++

**Authors:** Yuting Li, Brandon Feng, Xiangchen Liu, Eric Zhang

---

## Design Overview

This project implements a prototype HFT (High-Frequency Trading) system that ingests simulated market data, manages client orders, matches them in a limit order book, logs resulting trades, and measures tick-to-trade latency end-to-end.

Key C++ techniques applied:
- `alignas(64)` on `MarketData` for cache-line alignment
- `template <typename PriceType, typename OrderIdType>` for the `Order` type with `static_assert` guards
- `std::shared_ptr` / `std::unique_ptr` and RAII throughout (no raw `new`/`delete`)
- `MemoryPool<T, N>` slab allocator as a drop-in alternative to heap allocation
- `std::multimap` with custom comparator for ordered bid/ask sides
- `std::vector::reserve()` in `TradeLogger` to pre-allocate trade storage
- `std::chrono::high_resolution_clock` for nanosecond-resolution latency measurement

---

## Architecture

```
+------------------+       +-----------------+       +------------------+
| MarketDataFeed   | --->  |   OrderBook     | <-->  |  OrderManager    |
+------------------+       +-----------------+       +------------------+
                                  |
                                  v
                        +-------------------+       +------------------+
                        |  MatchingEngine   | ----> |  TradeLogger     |
                        +-------------------+       +------------------+
                                  |
                                  v
                        +-------------------+
                        |  Latency Analysis |
                        +-------------------+
```

### Module Descriptions

| Module | File | Responsibility |
|--------|------|---------------|
| MarketDataFeed | `MarketData.hpp/.cpp` | Generates random bid/ask ticks with timestamps |
| Order | `Order.hpp` | Template struct `Order<PriceType, OrderIdType>`; type-checked at compile time |
| MemoryPool | `MemoryPool.hpp` | Fixed-capacity slab allocator; `construct()`/`destroy()` avoid heap fragmentation |
| OrderBook | `OrderBook.hpp/.cpp` | Per-symbol `BidMap` (desc) and `AskMap` (asc) backed by `std::multimap` |
| MatchingEngine | `MatchingEngine.hpp/.cpp` | Price-time matching; iterates best bid/ask until spread crosses |
| OrderManager | `OrderManager.hpp/.cpp` | Owns orders via `shared_ptr`; tracks `New / PartialFill / Filled / Cancelled` states |
| TradeLogger | `TradeLogger.hpp/.cpp` | Accumulates `Trade` structs; batch-flushes to `trades.log` on destruction (RAII) |
| Timer | `Timer.hpp` | Thin wrapper around `high_resolution_clock` for nanosecond timing |

---

## File Structure

```
hft_project/
├── include/
│   ├── MarketData.hpp
│   ├── Order.hpp
│   ├── MemoryPool.hpp
│   ├── OrderBook.hpp
│   ├── MatchingEngine.hpp
│   ├── OrderManager.hpp
│   ├── TradeLogger.hpp
│   └── Timer.hpp
├── src/
│   ├── MarketData.cpp
│   ├── OrderBook.cpp
│   ├── MatchingEngine.cpp
│   ├── OrderManager.cpp
│   ├── TradeLogger.cpp
│   └── main.cpp
├── test/
│   └── test_latency.cpp
├── CMakeLists.txt
└── README.md
```

---

## Build & Run

### Prerequisites
- C++17-capable compiler (GCC 9+ or Clang 10+)
- CMake 3.10+ **or** a bare `clang++`/`g++`

### With CMake

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/hft_app          # main simulation
./build/test_latency     # benchmark suite
```

### Without CMake (direct compile)

```bash
clang++ -std=c++17 -O2 -Iinclude \
  src/MarketData.cpp src/OrderBook.cpp src/MatchingEngine.cpp \
  src/OrderManager.cpp src/TradeLogger.cpp src/main.cpp \
  -o hft_app

clang++ -std=c++17 -O2 -Iinclude \
  src/MarketData.cpp src/OrderBook.cpp src/MatchingEngine.cpp \
  src/OrderManager.cpp src/TradeLogger.cpp test/test_latency.cpp \
  -o test_latency
```

---

## Benchmark Report

All measurements on Apple M-series (arm64), clang 17, `-O2`, Release build.

### hft_app — 10 000 ticks

| Metric | Nanoseconds |
|--------|-------------|
| Min | 83 |
| P50 | 166 |
| P99 | 1 166 |
| Max | 58 167 |
| Mean | 187.0 |
| StdDev | 835.0 |

Trades executed: **4 566 / 10 000 ticks**

### test_latency — scaling experiment

| Load | Min (ns) | P50 (ns) | P99 (ns) | Max (ns) | Mean (ns) | Trades |
|------|----------|----------|----------|----------|-----------|--------|
| 1 K | 83 | 125 | 1 333 | 7 417 | 175.3 | ~872 |
| 10 K | 41 | 125 | 1 208 | 49 583 | 176.5 | ~9 106 |
| 100 K | 41 | 166 | 1 375 | 562 541 | 199.5 | ~94 177 |

---

## Performance Analysis

### Load Scaling
P50 and mean stay stable from 1 K to 100 K ticks (~125–200 ns), confirming that the core matching path scales well. P99 and max grow with load due to occasional OS scheduling jitter and cache-miss spikes; this is expected behaviour in a user-space process without CPU pinning or real-time scheduling.

### Cache-Line Alignment (`alignas(64)`)
`MarketData` is padded to a 64-byte boundary, matching the cache-line size on x86/ARM. This prevents false sharing if multiple threads were to process different ticks simultaneously and reduces the chance of a hot tick straddling two cache lines.

### Smart Pointers vs Raw Pointers
`shared_ptr` introduces a small atomic ref-count overhead (~1–3 ns per copy on modern hardware). For a production HFT kernel the hot path would use intrusive reference counting or arena-allocated unique ownership to eliminate this. Here the overhead is negligible relative to the ~125 ns P50 baseline.

### Memory Pool
The `MemoryPool<T, N>` allocator avoids `malloc`/`free` on the critical path. Pre-allocating a pool of `OrderType` objects and calling `pool.construct()`/`pool.destroy()` keeps allocations to O(1) pointer arithmetic with no heap fragmentation. The demo in `test_latency` confirms correct slot accounting.

### Container Layout (multimap vs flat array)
`std::multimap` provides O(log n) insert and best-bid/ask lookup, which is acceptable for the order-of-magnitude sizes tested. A cache-friendlier flat sorted array or skip-list would reduce pointer chasing at the cost of O(n) insert; for 100 K + orders per second the multimap overhead remains sub-microsecond.
