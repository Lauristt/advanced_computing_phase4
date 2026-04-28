#include "MarketData.hpp"

MarketDataFeed::MarketDataFeed(std::vector<std::string> symbols, double base_price)
    : m_symbols(std::move(symbols)),
      m_base_price(base_price),
      m_rng(std::random_device{}()),
      m_spread_dist(0.01, 0.10),
      m_move_dist(-0.25, 0.25),
      m_sym_dist(0, static_cast<int>(m_symbols.size()) - 1) {}

MarketData MarketDataFeed::nextTick() {
    m_base_price += m_move_dist(m_rng);
    double spread = m_spread_dist(m_rng);
    return MarketData{
        m_symbols[m_sym_dist(m_rng)],
        m_base_price - spread / 2.0,
        m_base_price + spread / 2.0,
        std::chrono::high_resolution_clock::now()
    };
}
