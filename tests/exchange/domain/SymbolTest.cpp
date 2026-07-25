#include "exchange/domain/Types.hpp"
#include "exchange/tests/TestRegistry.hpp"

using namespace exchange::domain;

TEST(SymbolTest, BasicInitialization) {
    constexpr Symbol btc_usd("BTCUSD");
    EXPECT_EQ(btc_usd.view(), "BTCUSD");
}

TEST(SymbolTest, TruncationBehavior) {
    constexpr Symbol long_sym("1234567890");
    EXPECT_EQ(long_sym.view(), "12345678");
}

TEST(SymbolTest, EqualityOperator) {
    constexpr Symbol a("ETHUSD");
    constexpr Symbol b("ETHUSD");
    EXPECT_TRUE(a == b);
    
    constexpr Symbol c("SOLUSD");
    EXPECT_TRUE(a != c);
}
