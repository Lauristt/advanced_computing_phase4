#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cmath>
#include "MarketData.hpp"
#include "OrderBook.hpp"
#include "MatchingEngine.hpp"
#include "OrderManager.hpp"
#include "TradeLogger.hpp"
#include "Timer.hpp"

static void analyzeLatencies(const std::vector<long long>& raw) {
    if (raw.empty()) return;

    auto sorted = raw;
    std::sort(sorted.begin(), sorted.end());

    double mean = std::accumulate(sorted.begin(), sorted.end(), 0.0) / sorted.size();
    double var = 0.0;
    for (auto v : sorted) var += (v - mean) * (v - mean);
    double stddev = std::sqrt(var / sorted.size());

    auto p = [&](double pct) {
        return sorted[static_cast<std::size_t>(sorted.size() * pct)];
    };

    std::cout << "\nTick-to-Trade Latency (nanoseconds):\n"
              << "  Min:    " << sorted.front() << '\n'
              << "  P50:    " << p(0.50) << '\n'
              << "  P99:    " << p(0.99) << '\n'
              << "  Max:    " << sorted.back() << '\n'
              << "  Mean:   " << mean << '\n'
              << "  StdDev: " << stddev << '\n';
}

int main() {
    const int N = 10000;

    MarketDataFeed feed({"AAPL", "MSFT", "GOOG", "TSLA"});
    TradeLogger logger(N);
    OrderBook book;
    MatchingEngine engine(book, logger);
    OrderManager oms;

    std::vector<long long> latencies;
    latencies.reserve(N);

    Timer timer;
    for (int i = 0; i < N; ++i) {
        timer.start();

        MarketData tick = feed.nextTick();
        bool is_buy = (i % 2 == 0);
        double price = is_buy ? tick.ask_price : tick.bid_price;

        auto order = oms.submitOrder(tick.symbol, price, 100, is_buy);
        engine.addAndMatch(order);

        latencies.push_back(timer.stop());
    }

    std::cout << "Processed " << N << " ticks\n";
    std::cout << "Trades executed: " << logger.tradeCount() << '\n';
    analyzeLatencies(latencies);

    return 0;
}
