#include <iostream>

extern void test_symbol();
extern void test_order();
extern void test_orderbook();
extern void test_matching_engine();
extern void test_risk_engine();
extern void test_gateway();
extern void test_market_data();
extern void test_replay();

int main() {
    std::cout << "Starting Crypto Exchange Tests...\n";
    std::cout << "---------------------------------\n";
    
    test_symbol();
    test_order();
    test_orderbook();
    test_matching_engine();
    test_risk_engine();
    test_gateway();
    test_market_data();
    test_replay();
    
    std::cout << "---------------------------------\n";
    std::cout << "All core domain tests passed successfully.\n";
    return 0;
}
