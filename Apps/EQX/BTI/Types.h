#ifndef EQX_BTI_Types_dot_h
#define EQX_BTI_Types_dot_h

#include "Common/Utils.h"

#include <algorithm>
#include <cmath>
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

    operator std::string_view() const
    {
        std::string_view sv = { value.data(), value.size() };
        return value[0] == 0 ? std::string_view() : sv.substr(0, sv.find('\0', 0));
    }

    bool operator==(const Char& other) const
    {
        return static_cast<std::string_view>(*this) == static_cast<std::string_view>(other);
    }
    bool operator!=(const Char& other) const
    {
        return !this->operator==(other);
    }

    bool operator==(std::string_view v) const
    {
        return v == static_cast<std::string_view>(*this);
    }
    bool operator!=(std::string_view v) const
    {
        return not operator==(v);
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

    friend std::ostream& operator<<(std::ostream& os, const Char& a)
    {
        return os << std::string_view(a);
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

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, OrderType o)
{
    switch (o) {
            // clang-format off
        case OrderType::LimitOrder:            s << "1(LimitOrder)";            break;
        case OrderType::PostOnlyCancelReplace: s << "8(PostOnlyCancelReplace)"; break;
        case OrderType::PostOnly:              s << "9(PostOnly)";              break;
        case OrderType::DarkBookOrder:         s << "12(DarkBookOrder)";        break;
        default: s << std::to_string(static_cast<std::underlying_type_t<OrderType>>(o)) + "(Invalid OrderType)"; break;
            // clang-format on
    };
    return s;
}

//---------------------------------------------------------------------------------------------------------------------
// Time in Force
//---------------------------------------------------------------------------------------------------------------------
enum class TimeInForce : u8
{
    DayOrder          = 1,
    FillOrKill        = 2,
    ImmediateOrCancel = 3,
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, TimeInForce o)
{
    switch (o) {
            // clang-format off
        case TimeInForce::DayOrder:          s << "1(DayOrder)";          break;
        case TimeInForce::FillOrKill:        s << "2(FillOrKill)";        break;
        case TimeInForce::ImmediateOrCancel: s << "3(ImmediateOrCancel)"; break;
        default: s << std::to_string(static_cast<std::underlying_type_t<TimeInForce>>(o)) + "(Invalid TimeInForce)"; break;
            // clang-format on
    };
    return s;
}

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

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, OrderCapacity o)
{
    switch (o) {
            // clang-format off
        case OrderCapacity::Agency:            s << "1(Agency)";            break;
        case OrderCapacity::Principal:         s << "2(Principal)";         break;
        case OrderCapacity::RisklessPrincipal: s << "3(RisklessPrincipal)"; break;
        default: s << std::to_string(static_cast<std::underlying_type_t<OrderCapacity>>(o)) + "(Invalid OrderCapacity)"; break;
            // clang-format on
    };
    return s;
}

//---------------------------------------------------------------------------------------------------------------------
// Order Flags.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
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

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderFlags& o)
{
    // clang-format off
    s << "[OrderFlags]=";
    s << "Flags: " << o.flags;
    // clang-format on
    return s;
}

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

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const LISFlags& o)
{
    // clang-format off
    s << "[LISFlags]=";
    s << "Value: " << o.value;
    // clang-format on
    return s;
}

//---------------------------------------------------------------------------------------------------------------------
// Response Flags. Outbound Flags field of Order Add Response, Order Modify Response and Trade.
// Bit 6: 0 = Reference Price Waiver (RPW), 1 = Large in Scale (LIS). Bit 7: Dark Book flag.
//---------------------------------------------------------------------------------------------------------------------
struct ResponseFlags
{
    u8 value = 0;

    ResponseFlags(u8 v = 0)
      : value(v)
    {
    }

    enum : u8
    {
        LargeInScale = (1U << 6U),
        DarkFlag     = (1U << 7U),
    };
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const ResponseFlags& o)
{
    // clang-format off
    s << "[ResponseFlags]=";
    s << "Value: " << o.value;
    // clang-format on
    return s;
}

//---------------------------------------------------------------------------------------------------------------------
// Liquidity Indicator.
//---------------------------------------------------------------------------------------------------------------------
enum class LiquidityIndicator : u8
{
    AddedLiquidity                 = 1,
    RemovedLiquidity               = 2,
    RemovedLiquidityHiddenQuantity = 3,
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, LiquidityIndicator o)
{
    switch (o) {
            // clang-format off
        case LiquidityIndicator::AddedLiquidity:                 s << "1(AddedLiquidity)";                 break;
        case LiquidityIndicator::RemovedLiquidity:               s << "2(RemovedLiquidity)";               break;
        case LiquidityIndicator::RemovedLiquidityHiddenQuantity: s << "3(RemovedLiquidityHiddenQuantity)"; break;
        default: s << std::to_string(static_cast<std::underlying_type_t<LiquidityIndicator>>(o)) + "(Invalid LiquidityIndicator)"; break;
            // clang-format on
    };
    return s;
}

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

    friend [[cppgen::auto]] std::ostream& operator<<(std::ostream& s, const Selector& o)
    {
        // clang-format off
        s << "[Selector]=";
        s << "Bits: " << o.bits;
        // clang-format on
        return s;
    }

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

    friend [[cppgen::auto]] std::ostream& operator<<(std::ostream& s, const ShortCode& o)
    {
        // clang-format off
        s << "[ShortCode]=";
        s << "Code: " << o.code;
        // clang-format on
        return s;
    }

    Selector  selector;
    ShortCode code;
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const DecisionMaker& o)
{
    // clang-format off
    s << "[DecisionMaker]=";
    s << "Selector: " << o.selector << ' ';
    s << "Code: "     << o.code;
    // clang-format on
    return s;
}

//---------------------------------------------------------------------------------------------------------------------
// Modification Reason.
//---------------------------------------------------------------------------------------------------------------------
enum class ModifyReason : u8
{
    ModificationAccepted    = 1,
    CancelledByModification = 2, // Modification updated remaining quantity to zero
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, ModifyReason o)
{
    switch (o) {
            // clang-format off
        case ModifyReason::ModificationAccepted:    s << "1(ModificationAccepted)";    break;
        case ModifyReason::CancelledByModification: s << "2(CancelledByModification)"; break;
        default: s << std::to_string(static_cast<std::underlying_type_t<ModifyReason>>(o)) + "(Invalid ModifyReason)"; break;
            // clang-format on
    };
    return s;
}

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

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, CancelReason o)
{
    switch (o) {
            // clang-format off
        case CancelReason::None:                   s << "0(None)";                    break;
        case CancelReason::MemberRequest:          s << "1(MemberRequest)";           break;
        case CancelReason::EquinoxForcedCancel:    s << "2(EquinoxForcedCancel)";     break;
        case CancelReason::MarketClose:            s << "3(MarketClose)";             break;
        case CancelReason::Expired:                s << "4(Expired)";                 break;
        case CancelReason::Reserved:               s << "5(Reserved)";                break;
        case CancelReason::Aborted:                s << "6(Aborted)";                 break;
        case CancelReason::Reserved2:              s << "7(Reserved2)";               break;
        case CancelReason::CancelOnDisconnect:     s << "8(CancelOnDisconnect)";      break;
        case CancelReason::PostOnlyCancel:         s << "9(PostOnlyCancel)";          break;
        case CancelReason::CancelResidualQuantity: s << "10(CancelResidualQuantity)"; break;
        case CancelReason::PostOnlyCancelResting:  s << "11(PostOnlyCancelResting)";  break;
        case CancelReason::MinimumRestingValue:    s << "12(MinimumRestingValue)";    break;
        case CancelReason::CancelPending:          s << "14(CancelPending)";          break;
        case CancelReason::LimitExceeded:          s << "17(LimitExceeded)";          break;
        case CancelReason::CounterpartyCancel:     s << "18(CounterpartyCancel)";     break;
        case CancelReason::Unsuccessful:           s << "19(Unsuccessful)";           break;
        case CancelReason::Technical:              s << "20(Technical)";              break;
        default: s << std::to_string(static_cast<std::underlying_type_t<CancelReason>>(o)) + "(Invalid CancelReason)"; break;
            // clang-format on
    };
    return s;
}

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

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, RejectReason o)
{
    switch (o) {
            // clang-format off
        case RejectReason::NotAuthorizedToTrade:      s << "1(NotAuthorizedToTrade)";      break;
        case RejectReason::InvalidQuantity:           s << "2(InvalidQuantity)";           break;
        case RejectReason::InvalidPrice:              s << "3(InvalidPrice)";              break;
        case RejectReason::UnknownSecurity:           s << "4(UnknownSecurity)";           break;
        case RejectReason::PriceDoesNotConformToTick: s << "5(PriceDoesNotConformToTick)"; break;
        case RejectReason::InvalidOrderType:          s << "6(InvalidOrderType)";          break;
        case RejectReason::InvalidSide:               s << "7(InvalidSide)";               break;
        case RejectReason::InvalidOrderCapacity:      s << "8(InvalidOrderCapacity)";      break;
        case RejectReason::MarketIsClosed:            s << "9(MarketIsClosed)";            break;
        case RejectReason::Halted:                    s << "10(Halted)";                   break;
        case RejectReason::Suspended:                 s << "11(Suspended)";                break;
        case RejectReason::InvalidTimeinforce:        s << "12(InvalidTimeinforce)";       break;
        case RejectReason::OrderNotFound:             s << "13(OrderNotFound)";            break;
        case RejectReason::FailedPriceRangeCheck:     s << "15(FailedPriceRangeCheck)";    break;
        case RejectReason::InvalidAccount:            s << "16(InvalidAccount)";           break;
        case RejectReason::NotSupported:              s << "17(NotSupported)";             break;
        case RejectReason::MaxValueExceeded:          s << "18(MaxValueExceeded)";         break;
        case RejectReason::Reserved:                  s << "19(Reserved)";                 break;
        case RejectReason::DropFeedDown:              s << "20(DropFeedDown)";             break;
        case RejectReason::TechnicalReject:           s << "21(TechnicalReject)";          break;
        case RejectReason::StockRestricted:           s << "23(StockRestricted)";          break;
        case RejectReason::MinimumConsideration:      s << "24(MinimumConsideration)";     break;
        case RejectReason::Reserved_:                 s << "25(Reserved_)";                break;
        case RejectReason::StatusDetail:              s << "26(StatusDetail)";             break;
        case RejectReason::Invalid:                   s << "27(Invalid)";                  break;
        case RejectReason::BadDate:                   s << "29(BadDate)";                  break;
        case RejectReason::Duplicate:                 s << "30(Duplicate)";                break;
        case RejectReason::RejectInternal:            s << "31(RejectInternal)";           break;
        default: s << std::to_string(static_cast<std::underlying_type_t<RejectReason>>(o)) + "(Invalid RejectReason)"; break;
            // clang-format on
    };
    return s;
}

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

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const StatusDetail& o)
{
    // clang-format off
    s << "[StatusDetail]=";
    s << "Value: " << o.value;
    // clang-format on
    return s;
}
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

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderStatus& o)
{
    // clang-format off
    s << "[OrderStatus]=";
    s << "Value: " << o.value;
    // clang-format on
    return s;
}
#pragma pack()

} // namespace EQX::BTI

#endif
