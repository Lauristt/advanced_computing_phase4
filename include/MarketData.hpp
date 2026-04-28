#pragma once
#include <string>
#include <chrono>
#include <vector>
#include <random>

struct alignas(64) MarketData {
    std::string symbol;
    double bid_price;
    double ask_price;
    std::chrono::high_resolution_clock::time_point timestamp;
};

class MarketDataFeed {
public:
    explicit MarketDataFeed(std::vector<std::string> symbols, double base_price = 150.0);
    MarketData nextTick();

private:
    std::vector<std::string> m_symbols;
    double m_base_price;
    std::mt19937 m_rng;
    std::uniform_real_distribution<double> m_spread_dist;
    std::uniform_real_distribution<double> m_move_dist;
    std::uniform_int_distribution<int> m_sym_dist;
};
