#pragma once
#include "Order.hpp"
#include <map>
#include <unordered_map>
#include <memory>
#include <functional>
#include <string>

class OrderBook {
public:
    using BidMap = std::multimap<double, std::shared_ptr<OrderType>, std::greater<double>>;
    using AskMap = std::multimap<double, std::shared_ptr<OrderType>>;

    void addOrder(std::shared_ptr<OrderType> order);
    void cancelOrder(int order_id);

    BidMap& getBids(const std::string& symbol);
    AskMap& getAsks(const std::string& symbol);

    std::vector<std::string> symbols() const;

private:
    std::unordered_map<std::string, BidMap> m_bids;
    std::unordered_map<std::string, AskMap> m_asks;
};
