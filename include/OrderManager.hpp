#pragma once
#include "Order.hpp"
#include <unordered_map>
#include <memory>
#include <string>

enum class OrderStatus { New, PartialFill, Filled, Cancelled };

class OrderManager {
public:
    OrderManager();

    std::shared_ptr<OrderType> submitOrder(const std::string& symbol, double price, int qty, bool is_buy);
    void cancelOrder(int id);
    void updateStatus(int id, OrderStatus status);
    OrderStatus getStatus(int id) const;
    std::shared_ptr<OrderType> getOrder(int id) const;

private:
    std::unordered_map<int, std::shared_ptr<OrderType>> m_orders;
    std::unordered_map<int, OrderStatus> m_statuses;
    int m_next_id;
};
