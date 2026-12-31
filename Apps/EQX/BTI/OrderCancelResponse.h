#ifndef EQX_BTI_OrderCancelResponse_dot_h
#define EQX_BTI_OrderCancelResponse_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct OrderCancelResponse
{
    static constexpr uint8_t Type = 8;

    Header      header = { Type, sizeof(OrderCancelResponse) };
    u64         orderRef{};
    u64         requestRef{};
    OrderStatus status{};
    Time        timestamp{};
    u64         userTag{};
    u16         statusDetail{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderCancelResponse& o)
{
    // clang-format off
    s << "[OrderCancelResponse]=";
    s << "Header: "       << o.header       << ' ';
    s << "OrderRef: "     << o.orderRef     << ' ';
    s << "RequestRef: "   << o.requestRef   << ' ';
    s << "Status: "       << o.status       << ' ';
    s << "Timestamp: "    << o.timestamp    << ' ';
    s << "UserTag: "      << o.userTag      << ' ';
    s << "StatusDetail: " << o.statusDetail;
    // clang-format on
    return s;
}

} // namespace EQX::BTI

#endif
