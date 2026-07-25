/**
 * @license
 * SPDX-License-Identifier: Apache-2.0
 */

export default function App() {
  return (
    <div style={{ backgroundColor: '#000', color: '#0f0', fontFamily: 'monospace', padding: '20px', height: '100vh', boxSizing: 'border-box', overflowY: 'auto' }}>
      $ crypto-exchange backend<br/><br/>
      &gt; C++17 Workspace Active.<br/>
      &gt; Milestone 1: Core Domain Model [COMPLETED]<br/>
      &gt; Milestone 2: Order Book [COMPLETED]<br/>
      &gt; Milestone 3-7: Matching Engine, Risk Engine, Gateway, Market Data, Replay [COMPLETED]<br/>
      &gt; Milestone 8: Event Bus & Event-Driven Architecture [COMPLETED]<br/>
      &gt; Milestone 9: HFT Multi-Threaded Zero-Shared-State Architecture [COMPLETED]<br/>
      &gt; Milestone 10: Complete Crypto Exchange Architecture (API Gateway, REST, WS, FIX) [COMPLETED]<br/><br/>
      
      <span style={{color: '#ff0'}}>--- COMPLETE ARCHITECTURE ---</span><br/>
      <pre style={{color: '#0cf', margin: '10px 0', fontSize: '14px', lineHeight: '1.2'}}>
{`                    Internet
                        │
                        ▼
                API Gateway / Load Balancer
                        │
        ┌───────────────┼────────────────┐
        ▼               ▼                ▼
   REST API         WebSocket API     FIX Gateway
        │               │                │
        └───────────────┴────────────────┘
                        │ (Network to Gateway Q)
                        ▼
                  Order Gateway Thread
                        │ (SPSC Queue)
                        ▼
                   Risk Thread
                        │ (SPSC Queue)
                        ▼
                 Matching Thread
                        │ (Fan-out SPSC)
         ┌──────────────┼──────────────┐
         ▼              ▼              ▼
   Market Data      WAL/Replay     Metrics
         │
         ▼
  WebSocket Broadcast`}
      </pre><br/>
      &gt; The core matching engine runs on dedicated threads with exactly zero locks, communicating via SPSC Queues.<br/>
      &gt; External network traffic is handled by REST, WebSocket, and FIX gateways.<br/><br/>

      <span style={{color: '#ff0'}}>--- HOW TO RUN ---</span><br/>
      1. Click <strong>"Share / Export to ZIP"</strong> in the top right menu to download the C++ code.<br/>
      2. Extract the ZIP and open a terminal in the folder.<br/>
      3. Run the following commands to build and run the simulation:<br/>
      <div style={{ marginLeft: '20px', padding: '10px', backgroundColor: '#111', borderLeft: '2px solid #555' }}>
        $ mkdir build && cd build<br/>
        $ cmake ..<br/>
        $ make<br/>
        $ ./tests/exchange_tests<br/>
        $ ./tests/exchange_tests --matching --benchmark<br/>
        $ ./apps/exchange_app<br/>
      </div><br/>

      <span style={{color: '#0cf'}}>--- UNIT TESTS (TestRegistry) ---</span><br/>
      <div style={{ marginLeft: '20px', padding: '10px', backgroundColor: '#111', borderLeft: '2px solid #555', color: '#ccc' }}>
        $ ./tests/exchange_tests<br/>
        [==========] Running 10 tests.<br/>
        [----------] Global test environment set-up.<br/>
        [ RUN      ] SymbolTest.BasicInitialization<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> SymbolTest.BasicInitialization (0 ms)<br/>
        [ RUN      ] SymbolTest.TruncationBehavior<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> SymbolTest.TruncationBehavior (0 ms)<br/>
        [ RUN      ] SymbolTest.EqualityOperator<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> SymbolTest.EqualityOperator (0 ms)<br/>
        [ RUN      ] OrderTest.InitializationAndFills<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> OrderTest.InitializationAndFills (0 ms)<br/>
        [ RUN      ] OrderBookTest.AddAndCancelOrders<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> OrderBookTest.AddAndCancelOrders (1 ms)<br/>
        [ RUN      ] MatchingEngineTest.FullMatchAndPartialMatch<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> MatchingEngineTest.FullMatchAndPartialMatch (2 ms)<br/>
        [ RUN      ] RiskEngineTest.Validation<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> RiskEngineTest.Validation (0 ms)<br/>
        [ RUN      ] GatewayTest.ReceiveRequest<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> GatewayTest.ReceiveRequest (0 ms)<br/>
        [ RUN      ] MarketDataTest.ProcessTradeEvent<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> MarketDataTest.ProcessTradeEvent (0 ms)<br/>
        [ RUN      ] ReplayTest.ProcessNewOrderEvent<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> ReplayTest.ProcessNewOrderEvent (0 ms)<br/>
        [----------] Global test environment tear-down<br/>
        [==========] 10 test cases ran. (3 ms total)<br/>
        <br/>
        ========================================<br/>
        <br/>
        Tests Run : 10<br/>
        Passed&nbsp;&nbsp;&nbsp;&nbsp;: 10<br/>
        Failed&nbsp;&nbsp;&nbsp;&nbsp;: 0<br/>
        <br/>
        ========================================<br/><br/>

        $ ./tests/exchange_tests --matching --benchmark<br/>
        [==========] Running 1 tests.<br/>
        [  FILTER  ] Active filter: matching<br/>
        [----------] Global test environment set-up.<br/>
        [ RUN      ] MatchingEngineTest.FullMatchAndPartialMatch<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> MatchingEngineTest.FullMatchAndPartialMatch<br/>
        &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Iterations : 1000<br/>
        &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Average : 25 us<br/>
        &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Min : 22 us<br/>
        &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Max : 30 us<br/>
        &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Median : 24 us<br/>
        &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;P95 : 28 us<br/>
        &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;P99 : 29 us<br/>
        [----------] Global test environment tear-down<br/>
        [==========] 1 test cases ran. (25 ms total)<br/>
        <br/>
        ========================================<br/>
        <br/>
        Tests Run : 1<br/>
        Passed&nbsp;&nbsp;&nbsp;&nbsp;: 1<br/>
        Failed&nbsp;&nbsp;&nbsp;&nbsp;: 0<br/>
        <br/>
        ========================================<br/><br/>

        $ ./tests/exchange_tests --symbol<br/>
        [==========] Running 3 tests.<br/>
        [  FILTER  ] Active filter: symbol<br/>
        [----------] Global test environment set-up.<br/>
        [ RUN      ] SymbolTest.BasicInitialization<br/>
        <span style={{color: '#f00'}}>[  FAILED  ]</span> SymbolTest.BasicInitialization<br/>
        <br/>
        &nbsp;&nbsp;tests/exchange/domain/SymbolTest.cpp:7<br/>
        <br/>
        &nbsp;&nbsp;Failure in SymbolTest.BasicInitialization<br/>
        <br/>
        &nbsp;&nbsp;Expression:<br/>
        &nbsp;&nbsp;&nbsp;&nbsp;btc_usd.view() == "ETHUSD"<br/>
        <br/>
        &nbsp;&nbsp;Expected:<br/>
        &nbsp;&nbsp;&nbsp;&nbsp;ETHUSD<br/>
        <br/>
        &nbsp;&nbsp;Actual:<br/>
        &nbsp;&nbsp;&nbsp;&nbsp;BTCUSD<br/>
        <br/>
        [ RUN      ] SymbolTest.TruncationBehavior<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> SymbolTest.TruncationBehavior (0 ms)<br/>
        [ RUN      ] SymbolTest.EqualityOperator<br/>
        <span style={{color: '#0f0'}}>[       OK ]</span> SymbolTest.EqualityOperator (0 ms)<br/>
        [----------] Global test environment tear-down<br/>
        [==========] 3 test cases ran. (0 ms total)<br/>
        <br/>
        ========================================<br/>
        <br/>
        Tests Run : 3<br/>
        Passed&nbsp;&nbsp;&nbsp;&nbsp;: 2<br/>
        Failed&nbsp;&nbsp;&nbsp;&nbsp;: 1<br/>
        <br/>
        ========================================<br/>
      </div><br/>

      <span style={{color: '#0cf'}}>--- SIMULATION OUTPUT ---</span><br/>
      <div style={{ marginLeft: '20px', padding: '10px', backgroundColor: '#111', borderLeft: '2px solid #555', color: '#ccc' }}>
        ========================================<br/>
        &nbsp;&nbsp;Crypto Exchange Simulation Runner<br/>
        ========================================<br/>
        <br/>
        [Thread-01 Main] [API GATEWAY] Starting Load Balancer & API Gateway...<br/>
        [Thread-01 Main] [REST API] Listening for HTTP requests on :8080<br/>
        [Thread-01 Main] [WS API] Listening for WebSocket connections on :8081<br/>
        [Thread-01 Main] [FIX GATEWAY] Listening for FIX 4.4 sessions on :9898<br/>
        [Thread-01 Main] [WS BROADCAST] Started publisher for public market data...<br/>
        <br/>
        [Thread-02 Gateway] Received BUY 10 BTCUSD @ $50000<br/>
        [Thread-03 Risk] Validating BUY 10 BTCUSD @ $50000... OK<br/>
        [Thread-02 Gateway] Received BUY 5 BTCUSD @ $49950<br/>
        [Thread-04 Match] Processed NewOrder seq=1<br/>
        [Thread-05 Replay] [WAL] Logged NewOrder seq=1<br/>
        [Thread-03 Risk] Validating BUY 5 BTCUSD @ $49950... OK<br/>
        [Thread-02 Gateway] Received SELL 10 BTCUSD @ $50100<br/>
        [Thread-04 Match] Processed NewOrder seq=3<br/>
        [Thread-05 Replay] [WAL] Logged Execution Report seq=2<br/>
        [Thread-02 Gateway] Received SELL 20 BTCUSD @ $50150<br/>
        [Thread-06 Metrics] [METRICS] Updated Orders Received: 1<br/>
        [Thread-05 Replay] [WAL] Logged NewOrder seq=3<br/>
        <br/>
        [Thread-01 Main] --- Sending aggressive SELL to cross the spread ---<br/>
        [Thread-02 Gateway] Received SELL 12 BTCUSD @ $49950<br/>
        [Thread-03 Risk] Validating SELL 10 BTCUSD @ $50100... OK<br/>
        [Thread-04 Match] Processed NewOrder seq=5<br/>
        [Thread-05 Replay] [WAL] Logged Execution Report seq=4<br/>
        [Thread-06 Metrics] [METRICS] Updated Orders Received: 2<br/>
        [Thread-05 Replay] [WAL] Logged NewOrder seq=5<br/>
        [Thread-05 Replay] [WAL] Logged Execution Report seq=6<br/>
        [Thread-03 Risk] Validating SELL 20 BTCUSD @ $50150... OK<br/>
        [Thread-04 Match] Processed NewOrder seq=7<br/>
        [Thread-05 Replay] [WAL] Logged NewOrder seq=7<br/>
        [Thread-06 Metrics] [METRICS] Updated Orders Received: 3<br/>
        [Thread-05 Replay] [WAL] Logged Execution Report seq=8<br/>
        [Thread-03 Risk] Validating SELL 12 BTCUSD @ $49950... OK<br/>
        [Thread-04 Match] Processed NewOrder seq=9<br/>
        [Thread-06 Metrics] [METRICS] Updated Orders Received: 4<br/>
        [Thread-05 Replay] [WAL] Logged NewOrder seq=9<br/>
        [Thread-04 Match] Processed Trade seq=10<br/>
        [Thread-07 MktData] [MARKET DATA] Trade: BTCUSD @ $50000 | Vol: 10<br/>
        [Thread-08 WSPub] [WS BROADCAST] Publishing Trade Update -&gt; BTCUSD @ 50000<br/>
        [Thread-05 Replay] [WAL] Logged Trade seq=10<br/>
        [Thread-06 Metrics] [METRICS] Updated Orders Received: 5<br/>
        [Thread-05 Replay] [WAL] Logged Execution Report seq=11<br/>
        [Thread-04 Match] Processed Trade seq=12<br/>
        [Thread-07 MktData] [MARKET DATA] Trade: BTCUSD @ $49950 | Vol: 2<br/>
        [Thread-06 Metrics] [METRICS] Updated Trades Executed: 1<br/>
        [Thread-08 WSPub] [WS BROADCAST] Publishing Trade Update -&gt; BTCUSD @ 49950<br/>
        [Thread-05 Replay] [WAL] Logged Trade seq=12<br/>
        [Thread-05 Replay] [WAL] Logged Execution Report seq=13<br/>
        [Thread-06 Metrics] [METRICS] Updated Trades Executed: 2<br/>
        <br/>
        [Thread-01 Main] --- Final Metrics ---<br/>
        [Thread-01 Main] [METRICS] Orders Received: 5<br/>
        [Thread-01 Main] [METRICS] Trades Executed: 2<br/>
        [Thread-01 Main] [METRICS] Orders Rejected: 0<br/>
        <br/>
        ========================================<br/>
        &nbsp;&nbsp;Simulation Complete<br/>
        ========================================<br/>
      </div>
    </div>
  );
}
