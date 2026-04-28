#pragma once
#include "OrderBook.hpp"
#include "TradeLogger.hpp"

class MatchingEngine {
public:
    MatchingEngine(OrderBook& book, TradeLogger& logger);

    void addAndMatch(std::shared_ptr<OrderType> order);
    int tradeCount() const;

private:
    OrderBook& m_book;
    TradeLogger& m_logger;
    int m_trade_count;

    void matchSymbol(const std::string& symbol);
};
