#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <string>
#include "../include/MarketData.hpp"
#include "../include/OrderBook.hpp"
#include "../include/MatchingEngine.hpp"
#include "../include/OrderManager.hpp"
#include "../include/TradeLogger.hpp"
#include "../include/Timer.hpp"
#include "../include/MemoryPool.hpp"

struct Stats {
    long long min, p50, p99, max;
    double mean, stddev;
};

static Stats computeStats(std::vector<long long> v) {
    std::sort(v.begin(), v.end());
    double mean = std::accumulate(v.begin(), v.end(), 0.0) / v.size();
    double var = 0.0;
    for (auto x : v) var += (x - mean) * (x - mean);
    auto idx = [&](double pct) { return v[static_cast<std::size_t>(v.size() * pct)]; };
    return {v.front(), idx(0.50), idx(0.99), v.back(), mean, std::sqrt(var / v.size())};
}

static void runBenchmark(const std::string& label, int n) {
    MarketDataFeed feed({"AAPL", "MSFT"}, 100.0);
    TradeLogger logger(static_cast<std::size_t>(n));
    OrderBook book;
    MatchingEngine engine(book, logger);
    OrderManager oms;
    Timer timer;

    std::vector<long long> latencies;
    latencies.reserve(static_cast<std::size_t>(n));

    for (int i = 0; i < n; ++i) {
        timer.start();
        MarketData tick = feed.nextTick();
        bool is_buy = (i % 2 == 0);
        auto order = oms.submitOrder(tick.symbol,
                                     is_buy ? tick.ask_price : tick.bid_price,
                                     50 + (i % 50), is_buy);
        engine.addAndMatch(order);
        latencies.push_back(timer.stop());
    }

    auto s = computeStats(latencies);
    std::cout << "[" << label << "]"
              << "  min=" << s.min
              << "  p50=" << s.p50
              << "  p99=" << s.p99
              << "  max=" << s.max
              << "  mean=" << s.mean
              << "  stddev=" << s.stddev
              << "  trades=" << logger.tradeCount()
              << " ns\n";
}

static void demoMemoryPool() {
    std::cout << "\n-- MemoryPool demo (capacity=8) --\n";
    MemoryPool<OrderType, 8> pool;
    std::cout << "Available slots: " << pool.available() << '\n';

    auto* o1 = pool.construct(1, std::string("AAPL"), 150.0, 100, true);
    auto* o2 = pool.construct(2, std::string("AAPL"), 149.5, 100, false);
    std::cout << "After 2 allocs: " << pool.available() << " slots remain\n";

    pool.destroy(o1);
    pool.destroy(o2);
    std::cout << "After 2 frees:  " << pool.available() << " slots remain\n";
}

int main() {
    std::cout << "=== Tick-to-Trade Latency Benchmark ===\n\n";
    runBenchmark("  1K ticks",   1000);
    runBenchmark(" 10K ticks",  10000);
    runBenchmark("100K ticks", 100000);

    demoMemoryPool();
    return 0;
}
