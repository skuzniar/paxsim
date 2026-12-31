#ifndef AQUIS_ATP_OrderAddResponse_dot_h
#define AQUIS_ATP_OrderAddResponse_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Order Add Response. Accepts or rejects an Order Add, Order Add Extended or IOI Add.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct OrderAddResponse
{
    static constexpr uint8_t Type = 6;

    Header        header = { Type, sizeof(OrderAddResponse) };
    u32           orderRef{};
    u32           marketDataID{}; // 0 if cancelled (IOC) or fully traded on entry
    OrderStatus   status{};
    u32           tradedQuantity{};
    Time          timestamp{};
    u64           userTag{};
    ResponseFlags flags{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderAddResponse& o)
{
    // clang-format off
    s << "[OrderAddResponse]=";
    s << "Header: "         << o.header         << ' ';
    s << "OrderRef: "       << o.orderRef       << ' ';
    s << "MarketDataID: "   << o.marketDataID   << ' ';
    s << "Status: "         << o.status         << ' ';
    s << "TradedQuantity: " << o.tradedQuantity << ' ';
    s << "Timestamp: "      << o.timestamp      << ' ';
    s << "UserTag: "        << o.userTag        << ' ';
    s << "Flags: "          << o.flags;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
