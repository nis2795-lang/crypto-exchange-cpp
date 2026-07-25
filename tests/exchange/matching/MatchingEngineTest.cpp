#include "exchange/matching/MatchingEngine.hpp"
#include "exchange/tests/TestDataFactory.hpp"
#include "exchange/tests/TestRegistry.hpp"
#include <iostream>
#include <vector>

using namespace exchange::domain;
using namespace exchange::matching;
using namespace exchange::ordermanager;
using namespace exchange::util;
using namespace exchange::tests;

TEST(MatchingEngineTest, FullMatchAndPartialMatch) {
    constexpr std::size_t QueueSize = 1024;
    SPSCQueue<ExchangeEvent, QueueSize> replay_q;
    SPSCQueue<ExchangeEvent, QueueSize> md_q;

    OrderManager order_manager;
    MatchingEngine<QueueSize> engine(order_manager, replay_q, md_q);
    Symbol btc("BTCUSD");

    // 1. Add some resting liquidity (Asks and Bids)
    engine.on_event(TestDataFactory::create_new_order_event(1, btc, 50000, 10, Side::Buy));
    engine.on_event(TestDataFactory::create_new_order_event(2, btc, 49990, 5, Side::Buy));
    engine.on_event(TestDataFactory::create_new_order_event(3, btc, 50050, 20, Side::Sell));
    engine.on_event(TestDataFactory::create_new_order_event(4, btc, 50060, 15, Side::Sell));

    auto drain_trades = [&]() {
        std::vector<ExchangeEvent> trades;
        ExchangeEvent ev;
        while (replay_q.pop(ev)) {
            if (ev.type == EventType::Trade) {
                trades.push_back(ev);
            }
        }
        while (md_q.pop(ev)) {}
        return trades;
    };

    auto trades = drain_trades();
    EXPECT_TRUE(trades.empty());

    // 2. Incoming aggressive Buy that crosses the spread partially
    engine.on_event(TestDataFactory::create_new_order_event(5, btc, 50050, 10, Side::Buy));
    
    trades = drain_trades();
    ASSERT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].trade.maker_id, 3);
    EXPECT_EQ(trades[0].trade.taker_id, 5);
    EXPECT_EQ(trades[0].trade.price, 50050);
    EXPECT_EQ(trades[0].trade.quantity, 10);
    EXPECT_EQ(order_manager.get_order(5)->status, OrderStatus::Filled);
    EXPECT_EQ(order_manager.get_order(3)->remaining_quantity(), 10);

    // 3. Incoming aggressive Sell that crosses the spread fully
    engine.on_event(TestDataFactory::create_new_order_event(6, btc, 49900, 12, Side::Sell));
    
    trades = drain_trades();
    ASSERT_EQ(trades.size(), 2);
    
    // First fill against o1 at 50000 for 10 qty
    EXPECT_EQ(trades[0].trade.maker_id, 1);
    EXPECT_EQ(trades[0].trade.price, 50000);
    EXPECT_EQ(trades[0].trade.quantity, 10);
    
    // Second fill against o2 at 49990 for 2 qty
    EXPECT_EQ(trades[1].trade.maker_id, 2);
    EXPECT_EQ(trades[1].trade.price, 49990);
    EXPECT_EQ(trades[1].trade.quantity, 2);

    EXPECT_EQ(order_manager.get_order(6)->status, OrderStatus::Filled);
    EXPECT_EQ(order_manager.get_order(1)->status, OrderStatus::Filled);
}
