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
        $ ./apps/exchange/exchange_app<br/>
      </div><br/>

      <span style={{color: '#0cf'}}>--- SIMULATION OUTPUT ---</span><br/>
      <div style={{ marginLeft: '20px', padding: '10px', backgroundColor: '#111', borderLeft: '2px solid #555', color: '#ccc' }}>
        ========================================<br/>
        &nbsp;&nbsp;Crypto Exchange Simulation Runner<br/>
        ========================================<br/>
        <br/>
        [API GATEWAY] Starting Load Balancer & API Gateway...<br/>
        [REST API] Listening for HTTP requests on :8080<br/>
        [WS API] Listening for WebSocket connections on :8081<br/>
        [FIX GATEWAY] Listening for FIX 4.4 sessions on :9898<br/>
        [WS BROADCAST] Started publisher for public market data...<br/>
        <br/>
        [GATEWAY] Received BUY 10 BTCUSD @ $50000<br/>
        [GATEWAY] Received BUY 5 BTCUSD @ $49950<br/>
        [GATEWAY] Received SELL 10 BTCUSD @ $50100<br/>
        [GATEWAY] Received SELL 20 BTCUSD @ $50150<br/>
        <br/>
        --- Sending aggressive SELL to cross the spread ---<br/>
        [GATEWAY] Received SELL 12 BTCUSD @ $49950<br/>
        <br/>
        [WAL] Logged NewOrder seq=1<br/>
        [WAL] Logged Execution Report seq=2<br/>
        [WAL] Logged NewOrder seq=3<br/>
        [WAL] Logged Execution Report seq=4<br/>
        [WAL] Logged NewOrder seq=5<br/>
        [WAL] Logged Execution Report seq=6<br/>
        [WAL] Logged NewOrder seq=7<br/>
        [WAL] Logged Execution Report seq=8<br/>
        [WAL] Logged NewOrder seq=9<br/>
        [WAL] Logged Trade seq=10<br/>
        [MARKET DATA] Trade: BTCUSD @ $50000 | Vol: 10<br/>
        [WS BROADCAST] Publishing Trade Update -&gt; BTCUSD @ 50000<br/>
        [WAL] Logged Execution Report seq=11<br/>
        [WAL] Logged Trade seq=12<br/>
        [MARKET DATA] Trade: BTCUSD @ $49950 | Vol: 2<br/>
        [WS BROADCAST] Publishing Trade Update -&gt; BTCUSD @ 49950<br/>
        [WAL] Logged Execution Report seq=13<br/>
        <br/>
        --- Final Metrics ---<br/>
        [METRICS] Orders Received: 5<br/>
        [METRICS] Trades Executed: 2<br/>
        [METRICS] Orders Rejected: 0<br/>
        <br/>
        ========================================<br/>
        &nbsp;&nbsp;Simulation Complete<br/>
        ========================================<br/>
      </div>
    </div>
  );
}
