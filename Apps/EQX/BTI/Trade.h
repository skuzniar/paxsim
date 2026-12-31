#ifndef EQX_BTI_Trade_dot_h
#define EQX_BTI_Trade_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct Trade
{
    static constexpr uint8_t Type = 11;

    Header             header = { Type, sizeof(Trade) };
    u64                orderRef{};
    u64                quantity{};
    Price              price{};
    Side               side{};
    u64                tradeRef{};
    u8                 reserved{};
    LiquidityIndicator liqIndicator{};
    u32                securityID{};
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
    s << "Reserved: "     << o.reserved     << ' ';
    s << "LiqIndicator: " << o.liqIndicator << ' ';
    s << "SecurityID: "   << o.securityID   << ' ';
    s << "Timestamp: "    << o.timestamp    << ' ';
    s << "UserTag: "      << o.userTag      << ' ';
    s << "Flags: "        << o.flags;
    // clang-format on
    return s;
}

} // namespace EQX::BTI

#endif
