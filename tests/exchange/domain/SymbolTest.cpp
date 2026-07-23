#include "exchange/domain/Types.hpp"
#include <cassert>
#include <iostream>

using namespace exchange::domain;

void test_symbol() {
    std::cout << "  [TEST] Symbol structure...\n";
    
    // Test basic symbol initialization
    constexpr Symbol btc_usd("BTCUSD");
    static_assert(btc_usd.view() == "BTCUSD", "Symbol view mismatch");
    
    // Test truncation behavior (maximum 8 chars)
    constexpr Symbol long_sym("1234567890");
    static_assert(long_sym.view() == "12345678", "Symbol truncation failed");

    // Test equality and spaceship operator
    constexpr Symbol a("ETHUSD");
    constexpr Symbol b("ETHUSD");
    static_assert(a == b, "Symbol equality failed");
    
    constexpr Symbol c("SOLUSD");
    static_assert(a != c, "Symbol inequality failed");
}
