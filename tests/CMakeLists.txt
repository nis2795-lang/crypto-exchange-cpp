add_executable(exchange_tests 
    test_main.cpp
    exchange/domain/SymbolTest.cpp 
    exchange/domain/OrderTest.cpp
    exchange/orderbook/OrderBookTest.cpp
    exchange/matching/MatchingEngineTest.cpp
    exchange/risk/RiskEngineTest.cpp
    exchange/gateway/GatewayTest.cpp
    exchange/marketdata/MarketDataTest.cpp
    exchange/replay/ReplayTest.cpp
)

target_link_libraries(exchange_tests PRIVATE exchange_core)

add_test(NAME CoreDomainTests COMMAND exchange_tests)
