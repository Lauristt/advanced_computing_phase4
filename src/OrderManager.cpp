#include "OrderManager.hpp"

OrderManager::OrderManager() : m_next_id(1) {}

std::shared_ptr<OrderType> OrderManager::submitOrder(
    const std::string& symbol, double price, int qty, bool is_buy)
{
    auto order = std::make_shared<OrderType>(m_next_id, symbol, price, qty, is_buy);
    m_orders[m_next_id] = order;
    m_statuses[m_next_id] = OrderStatus::New;
    ++m_next_id;
    return order;
}

void OrderManager::cancelOrder(int id) {
    m_statuses[id] = OrderStatus::Cancelled;
}

void OrderManager::updateStatus(int id, OrderStatus status) {
    m_statuses[id] = status;
}

OrderStatus OrderManager::getStatus(int id) const {
    auto it = m_statuses.find(id);
    return it != m_statuses.end() ? it->second : OrderStatus::Cancelled;
}

std::shared_ptr<OrderType> OrderManager::getOrder(int id) const {
    auto it = m_orders.find(id);
    return it != m_orders.end() ? it->second : nullptr;
}
