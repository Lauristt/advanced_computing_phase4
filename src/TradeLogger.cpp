#include "TradeLogger.hpp"
#include <iomanip>

TradeLogger::TradeLogger(std::size_t reserve_size) {
    m_trades.reserve(reserve_size);
    m_file.open("trades.log", std::ios::out | std::ios::trunc);
}

TradeLogger::~TradeLogger() {
    flush();
}

void TradeLogger::logTrade(const Trade& trade) {
    m_trades.push_back(trade);
}

void TradeLogger::flush() {
    if (!m_file.is_open()) return;
    for (const auto& t : m_trades) {
        auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
            t.timestamp.time_since_epoch()).count();
        m_file << t.symbol << ','
               << t.buy_order_id << ','
               << t.sell_order_id << ','
               << std::fixed << std::setprecision(4) << t.price << ','
               << t.quantity << ','
               << ns << '\n';
    }
    m_file.flush();
}

const std::vector<Trade>& TradeLogger::getTrades() const {
    return m_trades;
}

std::size_t TradeLogger::tradeCount() const {
    return m_trades.size();
}
