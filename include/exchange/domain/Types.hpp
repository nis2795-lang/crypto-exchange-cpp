#pragma once

#include <cstdint>
#include <string_view>
#include <chrono>
#include <algorithm>

namespace exchange::domain {

using Price = uint64_t;
using Quantity = uint64_t;
using OrderId = uint64_t;
using TradeId = uint64_t;
using Timestamp = std::chrono::time_point<std::chrono::system_clock, std::chrono::nanoseconds>;

enum class Side : uint8_t {
    Buy,
    Sell
};

enum class OrderType : uint8_t {
    Market,
    Limit,
    Stop,
    StopLimit
};

enum class TimeInForce : uint8_t {
    GTC, // Good 'Til Canceled
    IOC, // Immediate Or Cancel
    FOK, // Fill Or Kill
    Day
};

enum class OrderStatus : uint8_t {
    New,
    PartiallyFilled,
    Filled,
    Canceled,
    Rejected,
    PendingNew,
    PendingCancel
};

enum class RejectReason : uint8_t {
    None,
    UnknownSymbol,
    InvalidPrice,
    InvalidQuantity,
    InsufficientFunds,
    ExchangeClosed
};

struct Symbol {
    char data[8]{};

    constexpr Symbol() = default;
    constexpr explicit Symbol(std::string_view str) {
        auto len = std::min(str.length(), sizeof(data));
        for (std::size_t i = 0; i < len; ++i) {
            data[i] = str[i];
        }
    }
    
    [[nodiscard]] constexpr std::string_view view() const {
        std::size_t len = 0;
        while (len < sizeof(data) && data[len] != '\0') {
            ++len;
        }
        return {data, len};
    }

    constexpr bool operator==(const Symbol& other) const {
        for (std::size_t i = 0; i < sizeof(data); ++i) {
            if (data[i] != other.data[i]) return false;
        }
        return true;
    }

    constexpr bool operator!=(const Symbol& other) const {
        return !(*this == other);
    }

    constexpr bool operator<(const Symbol& other) const {
        for (std::size_t i = 0; i < sizeof(data); ++i) {
            if (data[i] < other.data[i]) return true;
            if (data[i] > other.data[i]) return false;
        }
        return false;
    }
};

} // namespace exchange::domain

namespace std {
    template <>
    struct hash<exchange::domain::Symbol> {
        std::size_t operator()(const exchange::domain::Symbol& s) const noexcept {
            std::string_view sv = s.view();
            return std::hash<std::string_view>{}(sv);
        }
    };
}
