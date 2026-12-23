#ifndef EQX_BTI_Types_dot_h
#define EQX_BTI_Types_dot_h

#include "Common/Utils.h"

#include <algorithm>
#include <concepts>
#include <cmath>
#include <bit>
#include <charconv>
#include <chrono>
#include <array>
#include <cstring>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace EQX::BTI {

//---------------------------------------------------------------------------------------------------------------------
// Char field. Left justified ASCII string, padded with zero to length N.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
template<size_t N>
struct Char
{
    std::array<char, N> value{};

    Char()
    {
        std::fill(value.data(), value.end(), 0);
    }

    Char(char c)
    {
        value[0] = c;
    }

    Char(std::string_view v)
    {
        std::size_t len = std::min(value.size(), v.size());
        std::copy(v.data(), v.data() + len, value.data());
        std::fill(value.data() + len, value.end(), 0);
    }

    // Left justified, zero padded (spec section 2.1); digits that do not fit are truncated.
    template<typename I, std::enable_if_t<std::is_integral_v<I>>* = nullptr>
    Char(I v)
    {
        std::array<char, 24> buf{};
        auto [ptr, ec] = std::to_chars(buf.data(), buf.data() + buf.size(), v);
        *this          = std::string_view(buf.data(), static_cast<std::size_t>(ptr - buf.data()));
    }

    template<size_t K>
    Char(const char (&array)[K])
      : Char(std::string_view(std::addressof(array[0]), strnlen(std::addressof(array[0]), K)))
    {
    }

    Char& operator=(std::string_view v)
    {
        std::size_t len = std::min(value.size(), v.size());
        std::copy(v.data(), v.data() + len, value.data());
        std::fill(value.data() + len, value.end(), 0);
        return *this;
    }

    bool operator==(const Char& other) const
    {
        return static_cast<std::string_view>(*this) == static_cast<std::string_view>(other);
    }
    bool operator!=(const Char& other) const
    {
        return !this->operator==(other);
    }

    char* data()
    {
        return value.data();
    }

    const char* data() const
    {
        return value.data();
    }

    std::size_t size() const
    {
        return N;
    }

    operator std::string_view() const
    {
        std::string_view sv = { value.data(), value.size() };
        return value[0] == 0 ? std::string_view() : sv.substr(0, sv.find('\0', 0));
    }

    friend std::ostream& operator<<(std::ostream& os, const Char& a)
    {
        return os << std::string_view(a);
    }

    friend std::string to_json(const Char& a, bool)
    {
        return '"' + std::string(std::string_view(a)) + '"';
    }
};
#pragma pack()

template<size_t N>
std::string
to_string(const Char<N>& a)
{
    return std::string(std::string_view(a));
}

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

//---------------------------------------------------------------------------------------------------------------------
// Price is an eight byte integer with six decimal places implied.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct Price
{
    static const int64_t multiplier = 1000'000;
    static const int64_t precision  = 6;
    static const int64_t nullprice  = std::numeric_limits<int64_t>::min(); // -0x8000000000000000

    int64_t value = nullprice;

    Price() = default;

    Price& operator=(double v)
    {
        value = std::llround(v * multiplier);
        return *this;
    }

    Price(std::string_view v)
    {
        int64_t price  = 0;
        auto [ptr, ec] = std::from_chars(v.begin(), v.end(), price);
        if (ec != std::errc() || (ptr != v.end() && *ptr != '.')) {
            throw std::runtime_error(std::string(v) + " is not a valid price.");
        }
        price *= multiplier;

        if (ptr != v.end() && *ptr == '.') {
            int64_t     lv  = 0;
            const auto* beg = std::next(ptr);
            auto [ptr, ec]  = std::from_chars(beg, v.end(), lv);
            if (ec != std::errc() || ptr != v.end()) {
                throw std::runtime_error(std::string(v) + " is not a valid price.");
            }
            auto end = std::find_if(std::make_reverse_iterator(v.end()), std::make_reverse_iterator(beg), [](auto c) { return c != '0'; });
            if (std::distance(beg, end.base()) > precision) {
                throw std::runtime_error(std::string(v) + " exceeds maximum price precision of " + std::to_string(precision) + " digits.");
            }
            price += (lv * multiplier) / std::pow(10, std::distance(beg, ptr));
        }
        value = price;
    }

    bool is_null() const
    {
        return value == nullprice;
    }

    operator double() const
    {
        auto div = std::lldiv(value, multiplier);
        return div.quot + double(div.rem) / multiplier;
    }

    friend std::ostream& operator<<(std::ostream& os, const Price& p)
    {
        os << p.value;
        return os;
    }
};
#pragma pack()

//---------------------------------------------------------------------------------------------------------------------
// Time. Number of nanoseconds since epoch (00:00:00 UTC on 1 January 1970).
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct Time
{
    uint64_t value = 0;

    Time() = default;

    Time(uint64_t v)
      : value(v)
    {
    }

    static Time now()
    {
        return { static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch()).count()) };
    }

    Time& operator=(uint64_t v)
    {
        value = v;
        return *this;
    }

    operator uint64_t() const
    {
        return static_cast<uint64_t>(value);
    }
};
#pragma pack()

inline std::string
to_string(const Time& o)
{
    return Common::to_utcstring(std::chrono::nanoseconds(o.value), 9);
}

inline std::ostream&
operator<<(std::ostream& os, const Time& o)
{
    return os << to_string(o);
}

//---------------------------------------------------------------------------------------------------------------------
// Order Type.
//---------------------------------------------------------------------------------------------------------------------
enum class OrderType : u8
{
    LimitOrder            = 1,
    PostOnlyCancelReplace = 8,
    PostOnly              = 9,
    DarkBookOrder         = 12,
};

//---------------------------------------------------------------------------------------------------------------------
// Time in Force
//---------------------------------------------------------------------------------------------------------------------
enum class TimeInForce : u8
{
    DayOrder          = 1,
    FillOrKill        = 2,
    ImmediateOrCancel = 3,
};

//---------------------------------------------------------------------------------------------------------------------
// Order Side.
//---------------------------------------------------------------------------------------------------------------------
enum class Side : u8
{
    Buy  = 1,
    Sell = 2,
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, Side o)
{
    switch (o) {
            // clang-format off
        case Side::Buy:  s << "1(Buy)";  break;
        case Side::Sell: s << "2(Sell)"; break;
        default: s << std::to_string(static_cast<std::underlying_type_t<Side>>(o)) + "(Invalid Side)"; break;
            // clang-format on
    };
    return s;
}

//---------------------------------------------------------------------------------------------------------------------
// Order Capacity.
//---------------------------------------------------------------------------------------------------------------------
enum class OrderCapacity : u8
{
    Agency            = 1,
    Principal         = 2,
    RisklessPrincipal = 3,
};

// The structs below are embedded in wire messages and must have no padding.
#pragma pack(1)

//---------------------------------------------------------------------------------------------------------------------
// Order Flags.
//---------------------------------------------------------------------------------------------------------------------
struct OrderFlags
{
    u8 flags = 0;

    enum : u8
    {
        LiquidityProvision           = 0x01,
        AlgoTrade                    = 0x02,
        DirectElectronicAccessClient = 0x04,
    };
};

//---------------------------------------------------------------------------------------------------------------------
// LIS Flags. Inbound Flags2 field of Order Add Extended and Flags field of IOI Add.
//---------------------------------------------------------------------------------------------------------------------
struct LISFlags
{
    u8 value = 0;

    enum : u8
    {
        LISOnly = 0x02,
    };
};

//---------------------------------------------------------------------------------------------------------------------
// Response Flags. Outbound Flags field of Order Add Response, Order Modify Response and Trade.
// Bit 6: 0 = Reference Price Waiver (RPW), 1 = Large in Scale (LIS). Bit 7: Dark Book flag.
//---------------------------------------------------------------------------------------------------------------------
struct ResponseFlags
{
    u8 value = 0;

    enum : u8
    {
        LargeInScale = (1U << 6U),
        DarkFlag     = (1U << 7U),
    };
};

//---------------------------------------------------------------------------------------------------------------------
// Liquidity Indicator.
//---------------------------------------------------------------------------------------------------------------------
enum class LiquidityIndicator : u8
{
    AddedLiquidity                 = 1,
    RemovedLiquidity               = 2,
    RemovedLiquidityHiddenQuantity = 3,
};

//---------------------------------------------------------------------------------------------------------------------
// Decision Maker.
//---------------------------------------------------------------------------------------------------------------------
struct DecisionMaker
{
    // TableSelect field. Bits 0-3 hold the PartyRole value, bits 4-7 hold the PartyRoleQualifier value.
    struct Selector
    {
        u8 bits = 0;

        enum PartyRole : u8
        {
            NoPartyRole         = 0,
            ClientID            = 1,
            ExecutingDecisionID = 2,
            InvestingDecisionID = 3,
        };

        enum PartyRoleQualifier : u8
        {
            NoPartyRoleQualifier = 0,
            Algo                 = 1,
            Firm                 = 2,
            Person               = 3,
        };

        Selector() = default;

        Selector(PartyRole role, PartyRoleQualifier qualifier)
          : bits(static_cast<u8>((qualifier & 0x0fU) << 4U | (role & 0x0fU)))
        {
        }

        PartyRole role() const
        {
            return static_cast<PartyRole>(bits & 0x0fU);
        }
        PartyRoleQualifier qualifier() const
        {
            return static_cast<PartyRoleQualifier>((bits >> 4U) & 0x0fU);
        }
    };

    struct ShortCode
    {
        u32 code = 0;

        enum : u32
        {
            NoClientID              = 0,
            Aggregated              = 1,
            PendingAllocation       = 2,
            OrderInstructedByClient = 3,
        };
    };

    Selector  selector;
    ShortCode code;
};

//---------------------------------------------------------------------------------------------------------------------
// Modification Reason.
//---------------------------------------------------------------------------------------------------------------------
enum class ModifyReason : u8
{
    ModificationAccepted    = 1,
    CancelledByModification = 2, // Modification updated remaining quantity to zero
};

//---------------------------------------------------------------------------------------------------------------------
// Cancel Reason.
//---------------------------------------------------------------------------------------------------------------------
enum class CancelReason : u8
{
    None                   = 0,
    MemberRequest          = 1,
    EquinoxForcedCancel    = 2,
    MarketClose            = 3,
    Expired                = 4,
    Reserved               = 5,
    Aborted                = 6,
    Reserved2              = 7,
    CancelOnDisconnect     = 8,
    PostOnlyCancel         = 9,
    CancelResidualQuantity = 10,
    PostOnlyCancelResting  = 11,
    MinimumRestingValue    = 12,
    CancelPending          = 14,
    LimitExceeded          = 17,
    CounterpartyCancel     = 18,
    Unsuccessful           = 19,
    Technical              = 20,
};

//---------------------------------------------------------------------------------------------------------------------
// Reject Reason.
//---------------------------------------------------------------------------------------------------------------------
enum class RejectReason : u8
{
    NotAuthorizedToTrade      = 1,
    InvalidQuantity           = 2,
    InvalidPrice              = 3,
    UnknownSecurity           = 4,
    PriceDoesNotConformToTick = 5,
    InvalidOrderType          = 6,
    InvalidSide               = 7,
    InvalidOrderCapacity      = 8,
    MarketIsClosed            = 9,
    Halted                    = 10,
    Suspended                 = 11,
    InvalidTimeinforce        = 12,
    OrderNotFound             = 13,
    FailedPriceRangeCheck     = 15,
    InvalidAccount            = 16,
    NotSupported              = 17,
    MaxValueExceeded          = 18,
    Reserved                  = 19,
    DropFeedDown              = 20,
    TechnicalReject           = 21,
    StockRestricted           = 23,
    MinimumConsideration      = 24,
    Reserved_                 = 25,
    StatusDetail              = 26,
    Invalid                   = 27,
    BadDate                   = 29,
    Duplicate                 = 30,
    RejectInternal            = 31,
};

//---------------------------------------------------------------------------------------------------------------------
// Status Detail. Holds own enum or Reject Reason.
//---------------------------------------------------------------------------------------------------------------------
struct StatusDetail
{
    u16 value = 0;

    enum Status : u8
    {
        InternalLimitsExceeded = 37,
        RiskLimitBreached      = 38,
        MaxOrderVolumeExceeded = 45,
    };

    operator Status() const
    {
        return static_cast<Status>(value);
    }
    operator RejectReason() const
    {
        return static_cast<RejectReason>(value);
    }
};

//---------------------------------------------------------------------------------------------------------------------
// Order Status. Combines order status (bits 5-7) and modification, cancel or reject reason code (bits 0-4).
//---------------------------------------------------------------------------------------------------------------------
struct OrderStatus
{
    u8 value = 0;

    enum Status : u8
    {
        Acknowledged = 2,
        Cancelled    = 3,
        Rejected     = 4,
        Filled       = 5,
        Modified     = 6,
    };

    OrderStatus() = default;

    OrderStatus(Status status)
      : value(encode(status, 0))
    {
    }

    OrderStatus(Status status, ModifyReason modifyReason)
      : value(encode(status, std::underlying_type_t<ModifyReason>(modifyReason)))
    {
    }

    OrderStatus(Status status, CancelReason cancelReason)
      : value(encode(status, std::underlying_type_t<CancelReason>(cancelReason)))
    {
    }

    OrderStatus(Status status, RejectReason rejectReason)
      : value(encode(status, std::underlying_type_t<RejectReason>(rejectReason)))
    {
    }

    operator Status() const
    {
        return static_cast<Status>((value >> 5U) & 0x07U);
    }
    operator ModifyReason() const
    {
        return static_cast<ModifyReason>(value & 0x1fU);
    }
    operator CancelReason() const
    {
        return static_cast<CancelReason>(value & 0x1fU);
    }
    operator RejectReason() const
    {
        return static_cast<RejectReason>(value & 0x1fU);
    }

private:
    static constexpr u8 encode(Status status, u8 reason)
    {
        return static_cast<u8>((status & 0x07U) << 5U | (reason & 0x1fU));
    }
};

#pragma pack()

} // namespace EQX::BTI

#endif
