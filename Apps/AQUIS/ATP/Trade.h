#ifndef AQUIS_ATP_Trade_dot_h
#define AQUIS_ATP_Trade_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Trade. Published when an order executes; also carries indicative MaC trade reports.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct Trade
{
    static constexpr uint8_t Type = 11;

    Header             header = { Type, sizeof(Trade) };
    u32                orderRef{};
    u32                quantity{};
    Price              price{}; // 0 for indicative MaC trade reports
    Side               side{};
    u32                tradeRef{}; // TVTIC
    u8                 ccpCode{};  // 1 = Self clearing, 2 and above = CCP code
    LiquidityIndicator liqIndicator{};
    u16                securityID{};
    Time               timestamp{};
    u64                userTag{};
    ResponseFlags      flags{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const Trade& o)
{
    // clang-format off
    s << "[Trade]=";
    s << "Header: "       << o.header       << ' ';
    s << "OrderRef: "     << o.orderRef     << ' ';
    s << "Quantity: "     << o.quantity     << ' ';
    s << "Price: "        << o.price        << ' ';
    s << "Side: "         << o.side         << ' ';
    s << "TradeRef: "     << o.tradeRef     << ' ';
    s << "CcpCode: "      << o.ccpCode      << ' ';
    s << "LiqIndicator: " << o.liqIndicator << ' ';
    s << "SecurityID: "   << o.securityID   << ' ';
    s << "Timestamp: "    << o.timestamp    << ' ';
    s << "UserTag: "      << o.userTag      << ' ';
    s << "Flags: "        << o.flags;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
