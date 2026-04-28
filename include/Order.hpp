#pragma once
#include <string>
#include <type_traits>

template <typename PriceType, typename OrderIdType>
struct Order {
    static_assert(std::is_integral<OrderIdType>::value, "Order ID must be an integer");
    static_assert(std::is_arithmetic<PriceType>::value, "Price must be numeric");

    OrderIdType id;
    std::string symbol;
    PriceType price;
    int quantity;
    bool is_buy;

    Order(OrderIdType id_, std::string sym, PriceType pr, int qty, bool buy)
        : id(id_), symbol(std::move(sym)), price(pr), quantity(qty), is_buy(buy) {}
};

using OrderType = Order<double, int>;
