#ifndef AQUIS_ATP_TradeBust_dot_h
#define AQUIS_ATP_TradeBust_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Trade Bust. Notifies the Member that a trade was invalidated.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct TradeBust
{
    static constexpr uint8_t Type = 12;

    Header header = { Type, sizeof(TradeBust) };
    u32    orderRef{};
    u32    quantity{};
    Price  price{};
    Side   side{};
    u32    tradeRef{};
    Time   timestamp{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const TradeBust& o)
{
    // clang-format off
    s << "[TradeBust]=";
    s << "Header: "    << o.header    << ' ';
    s << "OrderRef: "  << o.orderRef  << ' ';
    s << "Quantity: "  << o.quantity  << ' ';
    s << "Price: "     << o.price     << ' ';
    s << "Side: "      << o.side      << ' ';
    s << "TradeRef: "  << o.tradeRef  << ' ';
    s << "Timestamp: " << o.timestamp;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
