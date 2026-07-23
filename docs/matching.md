# Matching Engine Algorithm

## Overview
The Matching Engine processes a strictly ordered sequence of orders and produces deterministic execution events and order book updates.

## Data Structures
- **Bid Book**: `std::map<Price, PriceLevel, std::greater<Price>>` or a custom flat array/B-Tree optimized for cache locality. Bids are sorted in descending order (highest price first).
- **Ask Book**: `std::map<Price, PriceLevel, std::less<Price>>`. Asks are sorted in ascending order (lowest price first).
- **PriceLevel**: Contains the aggregate quantity at that price, and an intrusive linked-list of `Order` pointers representing the time-queue.

## Execution Rules (Price-Time Priority)
1. **Validation**: The order is checked against risk limits.
2. **Matching**: 
   - A newly arriving Buy order crosses the spread if its price >= the best Ask.
   - A newly arriving Sell order crosses the spread if its price <= the best Bid.
3. **Resting**: If an order is not fully filled and is not an IOC/FOK, the remaining quantity rests on the book at its limit price.

## Determinism
Every event generates an incrementing Sequence Number. Given the identical stream of inputs, the matching engine guarantees bit-for-bit identical trade and market data event outputs.
