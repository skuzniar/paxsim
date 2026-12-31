#ifndef EQX_BTI_OrderAddResponse_dot_h
#define EQX_BTI_OrderAddResponse_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct OrderAddResponse
{
    static constexpr uint8_t Type = 6;

    using Flags = ResponseFlags;

    Header      header = { Type, sizeof(OrderAddResponse) };
    u64         orderRef{};
    u64         marketDataID{};
    OrderStatus status{};
    u64         tradedQuantity{};
    Time        timestamp{};
    u64         userTag{};
    Flags       flags{};
    u16         statusDetail{};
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
    s << "Flags: "          << o.flags          << ' ';
    s << "StatusDetail: "   << o.statusDetail;
    // clang-format on
    return s;
}

} // namespace EQX::BTI

#endif
