#include "MatchingEngine.hpp"
#include <algorithm>

MatchingEngine::MatchingEngine(OrderBook& book, TradeLogger& logger)
    : m_book(book), m_logger(logger), m_trade_count(0) {}

void MatchingEngine::addAndMatch(std::shared_ptr<OrderType> order) {
    const std::string sym = order->symbol;
    m_book.addOrder(order);
    matchSymbol(sym);
}

int MatchingEngine::tradeCount() const {
    return m_trade_count;
}

void MatchingEngine::matchSymbol(const std::string& symbol) {
    auto& bids = m_book.getBids(symbol);
    auto& asks = m_book.getAsks(symbol);

    while (!bids.empty() && !asks.empty()) {
        auto bid_it = bids.begin();
        auto ask_it = asks.begin();

        if (bid_it->first < ask_it->first) break;

        auto& bid = bid_it->second;
        auto& ask = ask_it->second;

        int qty = std::min(bid->quantity, ask->quantity);
        m_logger.logTrade(Trade{
            bid->id, ask->id, symbol,
            ask->price, qty,
            std::chrono::high_resolution_clock::now()
        });
        ++m_trade_count;

        bid->quantity -= qty;
        ask->quantity -= qty;

        if (ask->quantity == 0) asks.erase(ask_it);
        if (bid->quantity == 0) bids.erase(bid_it);
    }
}
