#include "OrderBook.hpp"

void OrderBook::addOrder(std::shared_ptr<OrderType> order) {
    if (order->is_buy)
        m_bids[order->symbol].emplace(order->price, order);
    else
        m_asks[order->symbol].emplace(order->price, order);
}

void OrderBook::cancelOrder(int order_id) {
    auto eraseFrom = [&](auto& side_map) {
        for (auto& [sym, side] : side_map) {
            for (auto it = side.begin(); it != side.end(); ++it) {
                if (it->second->id == order_id) {
                    side.erase(it);
                    return true;
                }
            }
        }
        return false;
    };
    if (!eraseFrom(m_bids)) eraseFrom(m_asks);
}

OrderBook::BidMap& OrderBook::getBids(const std::string& symbol) {
    return m_bids[symbol];
}

OrderBook::AskMap& OrderBook::getAsks(const std::string& symbol) {
    return m_asks[symbol];
}

std::vector<std::string> OrderBook::symbols() const {
    std::vector<std::string> syms;
    for (const auto& [k, _] : m_bids) syms.push_back(k);
    return syms;
}
