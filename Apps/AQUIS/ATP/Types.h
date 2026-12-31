#ifndef AQUIS_ATP_Types_dot_h
#define AQUIS_ATP_Types_dot_h

#include "Common/Utils.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <ostream>
#include <stdexcept>
#include <string>
#include <type_traits>

//---------------------------------------------------------------------------------------------------------------------
// Aquis Trading Protocol (ATP) v2.11 data types. 1-byte packing, little-endian integers (spec section 3.1).
//---------------------------------------------------------------------------------------------------------------------
namespace AQUIS::ATP {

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

    // Left justified, zero padded; digits that do not fit are truncated.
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
// Price is an eight byte unsigned integer with five decimal places implied, e.g. 1462500 represents 14.625.
// Zero is used for Market at Close orders and for indicative MaC trade reports.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct Price
{
    static const uint64_t multiplier = 100'000;
    static const int64_t  precision  = 5;

    uint64_t value = 0;

    Price() = default;

    Price& operator=(double v)
    {
        value = static_cast<uint64_t>(std::llround(v * multiplier));
        return *this;
    }

    Price(std::string_view v)
    {
        uint64_t price = 0;
        auto [ptr, ec] = std::from_chars(v.begin(), v.end(), price);
        if (ec != std::errc() || (ptr != v.end() && *ptr != '.')) {
            throw std::runtime_error(std::string(v) + " is not a valid price.");
        }
        price *= multiplier;

        if (ptr != v.end() && *ptr == '.') {
            uint64_t    lv  = 0;
            const auto* beg = std::next(ptr);
            auto [ptr, ec]  = std::from_chars(beg, v.end(), lv);
            if (ec != std::errc() || ptr != v.end()) {
                throw std::runtime_error(std::string(v) + " is not a valid price.");
            }
            auto end = std::find_if(std::make_reverse_iterator(v.end()), std::make_reverse_iterator(beg), [](auto c) { return c != '0'; });
            if (std::distance(beg, end.base()) > precision) {
                throw std::runtime_error(std::string(v) + " exceeds maximum price precision of " + std::to_string(precision) + " digits.");
            }
            price += static_cast<uint64_t>((lv * multiplier) / std::pow(10, std::distance(beg, ptr)));
        }
        value = price;
    }

    operator double() const
    {
        return double(value / multiplier) + double(value % multiplier) / multiplier;
    }

    friend std::ostream& operator<<(std::ostream& os, const Price& p)
    {
        os << p.value;
        return os;
    }
};
#pragma pack()

//---------------------------------------------------------------------------------------------------------------------
// Time. Number of nanoseconds since epoch (00:00:00 UTC on 1 January 1970). Aquis is accurate to the microsecond.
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
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch());
        return { static_cast<uint64_t>(us.count()) * 1000U };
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
    LimitOrder                      = 1,
    AuctionOnDemandLimit            = 2,
    AuctionOnDemandPeggedLimit      = 3,
    MarketAtClose                   = 6,
    PostOnlyCancelReplace           = 8,
    PostOnly                        = 9,
    RestrictedPostOnlyCancelReplace = 10,
    RestrictedPostOnly              = 11,
    NonDisplay                      = 12, // Non-display Aquis Matching Pool (AMP) order; mid pegged for IOI Add
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, OrderType o)
{
    switch (o) {
            // clang-format off
        case OrderType::LimitOrder:                      s << "1(LimitOrder)";                       break;
        case OrderType::AuctionOnDemandLimit:            s << "2(AuctionOnDemandLimit)";             break;
        case OrderType::AuctionOnDemandPeggedLimit:      s << "3(AuctionOnDemandPeggedLimit)";       break;
        case OrderType::MarketAtClose:                   s << "6(MarketAtClose)";                    break;
        case OrderType::PostOnlyCancelReplace:           s << "8(PostOnlyCancelReplace)";            break;
        case OrderType::PostOnly:                        s << "9(PostOnly)";                         break;
        case OrderType::RestrictedPostOnlyCancelReplace: s << "10(RestrictedPostOnlyCancelReplace)"; break;
        case OrderType::RestrictedPostOnly:              s << "11(RestrictedPostOnly)";              break;
        case OrderType::NonDisplay:                      s << "12(NonDisplay)";                      break;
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
    GoodForAuction    = 9,
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, TimeInForce o)
{
    switch (o) {
            // clang-format off
        case TimeInForce::DayOrder:          s << "1(DayOrder)";          break;
        case TimeInForce::FillOrKill:        s << "2(FillOrKill)";        break;
        case TimeInForce::ImmediateOrCancel: s << "3(ImmediateOrCancel)"; break;
        case TimeInForce::GoodForAuction:    s << "9(GoodForAuction)";    break;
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
// Clearing Account. 1 = House Account, 2 or above = ID for an agreed Client Account code.
//---------------------------------------------------------------------------------------------------------------------
using Account = u8;

static constexpr Account HouseAccount = 1;

//---------------------------------------------------------------------------------------------------------------------
// Trade Capture Type.
//---------------------------------------------------------------------------------------------------------------------
enum class TradeCaptureType : u8
{
    LISCross                     = 1,
    LISCrossNoClearing           = 2,
    VWAPBenchmarkCross           = 3,
    VWAPBenchmarkCrossNoClearing = 4,
    TWAPBenchmarkCross           = 5,
    TWAPBenchmarkCrossNoClearing = 6,
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, TradeCaptureType o)
{
    switch (o) {
            // clang-format off
        case TradeCaptureType::LISCross:                     s << "1(LISCross)";                     break;
        case TradeCaptureType::LISCrossNoClearing:           s << "2(LISCrossNoClearing)";           break;
        case TradeCaptureType::VWAPBenchmarkCross:           s << "3(VWAPBenchmarkCross)";           break;
        case TradeCaptureType::VWAPBenchmarkCrossNoClearing: s << "4(VWAPBenchmarkCrossNoClearing)"; break;
        case TradeCaptureType::TWAPBenchmarkCross:           s << "5(TWAPBenchmarkCross)";           break;
        case TradeCaptureType::TWAPBenchmarkCrossNoClearing: s << "6(TWAPBenchmarkCrossNoClearing)"; break;
        default: s << std::to_string(static_cast<std::underlying_type_t<TradeCaptureType>>(o)) + "(Invalid TradeCaptureType)"; break;
            // clang-format on
    };
    return s;
}

//---------------------------------------------------------------------------------------------------------------------
// OptimX Universe. IOI Add visibility to OptimX clients.
//---------------------------------------------------------------------------------------------------------------------
enum class OptimXUniverse : u8
{
    Off                      = 0,
    AllClients               = 1,
    CurrentBrokerClientsOnly = 2,
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, OptimXUniverse o)
{
    switch (o) {
            // clang-format off
        case OptimXUniverse::Off:                      s << "0(Off)";                      break;
        case OptimXUniverse::AllClients:               s << "1(AllClients)";               break;
        case OptimXUniverse::CurrentBrokerClientsOnly: s << "2(CurrentBrokerClientsOnly)"; break;
        default: s << std::to_string(static_cast<std::underlying_type_t<OptimXUniverse>>(o)) + "(Invalid OptimXUniverse)"; break;
            // clang-format on
    };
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
    Auction                        = 4, // Market at Close
    AuctionOnDemand                = 6,
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, LiquidityIndicator o)
{
    switch (o) {
            // clang-format off
        case LiquidityIndicator::AddedLiquidity:                 s << "1(AddedLiquidity)";                 break;
        case LiquidityIndicator::RemovedLiquidity:               s << "2(RemovedLiquidity)";               break;
        case LiquidityIndicator::RemovedLiquidityHiddenQuantity: s << "3(RemovedLiquidityHiddenQuantity)"; break;
        case LiquidityIndicator::Auction:                        s << "4(Auction)";                        break;
        case LiquidityIndicator::AuctionOnDemand:                s << "6(AuctionOnDemand)";                break;
        default: s << std::to_string(static_cast<std::underlying_type_t<LiquidityIndicator>>(o)) + "(Invalid LiquidityIndicator)"; break;
            // clang-format on
    };
    return s;
}

// The structs below are embedded in wire messages and must have no padding.
#pragma pack(1)

//---------------------------------------------------------------------------------------------------------------------
// Order Flags. Flags field of Order Add, Order Add Extended, Order Cancel, Order Modify, Order Modify Extended and
// IOI Add. Bit 3 is reserved; bits 4-7 are not used.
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
// Extended Flags. Second Flags field of Order Add Extended (offset 58). Only valid when OrderType = 12.
// Bits 3-5 (Routing) give the behaviour of the lit portion of a dark-to-lit sweep and are ignored unless RouteToLit is
// set. Bits 6-7 are reserved.
//---------------------------------------------------------------------------------------------------------------------
struct ExtendedFlags
{
    u8 value = 0;

    enum : u8
    {
        STPEnable  = 0x01,
        LISOnly    = 0x02,
        RouteToLit = 0x04,
    };

    enum class Routing : u8
    {
        Limit                           = 0,
        PostOnly                        = 1,
        PostOnlyCancelReplace           = 2,
        RestrictedPostOnly              = 3,
        RestrictedPostOnlyCancelReplace = 4,
    };

    Routing routing() const
    {
        return static_cast<Routing>((value >> 3U) & 0x07U);
    }

    void routing(Routing r)
    {
        value = static_cast<u8>((value & ~(0x07U << 3U)) | ((static_cast<u8>(r) & 0x07U) << 3U));
    }
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const ExtendedFlags& o)
{
    // clang-format off
    s << "[ExtendedFlags]=";
    s << "Value: " << o.value;
    // clang-format on
    return s;
}

//---------------------------------------------------------------------------------------------------------------------
// IOI Flags. Second Flags field of IOI Add (offset 54). Bits 2-7 are reserved.
//---------------------------------------------------------------------------------------------------------------------
struct IOIFlags
{
    u8 value = 0;

    enum : u8
    {
        STPEnable = 0x01,
        LISOnly   = 0x02,
    };
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const IOIFlags& o)
{
    // clang-format off
    s << "[IOIFlags]=";
    s << "Value: " << o.value;
    // clang-format on
    return s;
}

//---------------------------------------------------------------------------------------------------------------------
// Trade Capture Flags. Only bit 1 (AlgoTrade) is defined, the rest are reserved.
//---------------------------------------------------------------------------------------------------------------------
struct TradeCaptureFlags
{
    u8 value = 0;

    enum : u8
    {
        AlgoTrade = 0x02,
    };
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const TradeCaptureFlags& o)
{
    // clang-format off
    s << "[TradeCaptureFlags]=";
    s << "Value: " << o.value;
    // clang-format on
    return s;
}

//---------------------------------------------------------------------------------------------------------------------
// Response Flags. Outbound Flags field of Order Add Response, Order Modify Response and Trade.
// Bit 6: 0 = Reference Price Waiver (RPW), 1 = Large in Scale (LIS). Bit 7: Dark flag. Bits 0-5 are reserved.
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
// Decision Maker. A tableSelect/shortCode pair.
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

    // Short code representing the decision maker (mapping to long code); 4 and above are Member-specified.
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
// Modification Reason (ATP 1.4 and above).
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
    MemberRequest          = 1,
    AquisForcedCancel      = 2,
    MarketClose            = 3,
    Expired                = 4,
    Reserved               = 5,
    Aborted                = 6,
    SelfTradePrevention    = 7,
    CancelOnDisconnect     = 8,
    PostOnlyCancel         = 9,
    CancelResidualQuantity = 10,
    PostOnlyCancelResting  = 11,
    MinimumRestingValue    = 12,
};

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, CancelReason o)
{
    switch (o) {
            // clang-format off
        case CancelReason::MemberRequest:          s << "1(MemberRequest)";           break;
        case CancelReason::AquisForcedCancel:      s << "2(AquisForcedCancel)";       break;
        case CancelReason::MarketClose:            s << "3(MarketClose)";             break;
        case CancelReason::Expired:                s << "4(Expired)";                 break;
        case CancelReason::Reserved:               s << "5(Reserved)";                break;
        case CancelReason::Aborted:                s << "6(Aborted)";                 break;
        case CancelReason::SelfTradePrevention:    s << "7(SelfTradePrevention)";     break;
        case CancelReason::CancelOnDisconnect:     s << "8(CancelOnDisconnect)";      break;
        case CancelReason::PostOnlyCancel:         s << "9(PostOnlyCancel)";          break;
        case CancelReason::CancelResidualQuantity: s << "10(CancelResidualQuantity)"; break;
        case CancelReason::PostOnlyCancelResting:  s << "11(PostOnlyCancelResting)";  break;
        case CancelReason::MinimumRestingValue:    s << "12(MinimumRestingValue)";    break;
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
    InvalidTimeInForce        = 12,
    OrderNotFound             = 13, // Order Not Found / Not Open
    FailedPriceRangeCheck     = 15,
    InvalidClearingAccount    = 16,
    NotSupported              = 17,
    MaxValueExceeded          = 18,
    AuctionEnded              = 19,
    DropFeedDown              = 20,
    TechnicalReject           = 21,
    StockRestricted           = 23,
    MinimumConsideration      = 24,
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
        case RejectReason::InvalidTimeInForce:        s << "12(InvalidTimeInForce)";       break;
        case RejectReason::OrderNotFound:             s << "13(OrderNotFound)";            break;
        case RejectReason::FailedPriceRangeCheck:     s << "15(FailedPriceRangeCheck)";    break;
        case RejectReason::InvalidClearingAccount:    s << "16(InvalidClearingAccount)";   break;
        case RejectReason::NotSupported:              s << "17(NotSupported)";             break;
        case RejectReason::MaxValueExceeded:          s << "18(MaxValueExceeded)";         break;
        case RejectReason::AuctionEnded:              s << "19(AuctionEnded)";             break;
        case RejectReason::DropFeedDown:              s << "20(DropFeedDown)";             break;
        case RejectReason::TechnicalReject:           s << "21(TechnicalReject)";          break;
        case RejectReason::StockRestricted:           s << "23(StockRestricted)";          break;
        case RejectReason::MinimumConsideration:      s << "24(MinimumConsideration)";     break;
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
// Order Status. Combines order status (bits 5-7) and modification, cancel or reject reason code (bits 0-4).
// E.g. Acknowledged = 0x40, Cancelled on member request = 0x61, Rejected for tick size = 0x85.
//---------------------------------------------------------------------------------------------------------------------
struct OrderStatus
{
    u8 value = 0;

    enum Status : u8
    {
        PendingNew   = 1, // Internal use only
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

} // namespace AQUIS::ATP

#endif
