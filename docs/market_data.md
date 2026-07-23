# Market Data Distribution

## Architecture
The Market Data component is responsible for distributing deterministic state changes from the Matching Engine to downstream clients (both internal analytics and external network gateways).

## Output Feeds
1. **Snapshots (L2/L3 Book)**
   - Generated periodically or on-demand for new connections.
   - Contains the full resting state of the Order Book at a specific sequence number.

2. **Incremental Updates**
   - Stream of discrete events: `OrderAdded`, `OrderModified`, `OrderCanceled`, `TradeExecuted`.
   - Each event carries a monotonically increasing `SequenceNumber`.

## Client Synchronization
Clients subscribe to the incremental feed and buffer updates. They then request a snapshot. Once the snapshot is received (e.g., at Sequence `N`), they discard buffered updates `<= N` and apply updates `> N` to maintain a perfect replica of the Exchange's internal order book.

## Zero-Allocation Publishing
The Market Data thread reads from the Matching Engine's output ring-buffer and writes directly to pre-allocated network transmission buffers (e.g., UDP multicast or TCP framing). No dynamic allocation occurs during serialization.
