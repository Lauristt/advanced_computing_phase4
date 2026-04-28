#pragma once
#include <vector>
#include <fstream>
#include <chrono>
#include <string>

struct Trade {
    int buy_order_id;
    int sell_order_id;
    std::string symbol;
    double price;
    int quantity;
    std::chrono::high_resolution_clock::time_point timestamp;
};

class TradeLogger {
public:
    explicit TradeLogger(std::size_t reserve_size = 10000);
    ~TradeLogger();

    void logTrade(const Trade& trade);
    void flush();
    const std::vector<Trade>& getTrades() const;
    std::size_t tradeCount() const;

private:
    std::vector<Trade> m_trades;
    std::ofstream m_file;
};
