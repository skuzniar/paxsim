#ifndef AQUIS_ATP_TradeCapture_dot_h
#define AQUIS_ATP_TradeCapture_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Trade Capture. Submits a LIS or Benchmark Cross trade; answered with a Trade Capture Response.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct TradeCapture
{
    static constexpr uint8_t Type = 17;

    Header            header = { Type, sizeof(TradeCapture) };
    u32               quantity{};
    Price             price{};
    u32               securityID{}; // Numeric security identifier (u32 on this message)
    TradeCaptureType  tradeCaptureType{};
    TradeCaptureFlags flags{};
    Account           account{}; // Clearing account identifier
    u64               userTag{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const TradeCapture& o)
{
    // clang-format off
    s << "[TradeCapture]=";
    s << "Header: "           << o.header           << ' ';
    s << "Quantity: "         << o.quantity         << ' ';
    s << "Price: "            << o.price            << ' ';
    s << "SecurityID: "       << o.securityID       << ' ';
    s << "TradeCaptureType: " << o.tradeCaptureType << ' ';
    s << "Flags: "            << o.flags            << ' ';
    s << "Account: "          << o.account          << ' ';
    s << "UserTag: "          << o.userTag;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
