#ifndef EQX_BTI_OrderModifyResponse_dot_h
#define EQX_BTI_OrderModifyResponse_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct OrderModifyResponse
{
    static constexpr uint8_t Type = 10;

    Header        header = { Type, sizeof(OrderModifyResponse) };
    u64           orderRef{};
    u64           requestRef{};
    OrderStatus   status{};
    Time          timestamp{};
    u64           userTag{};
    ResponseFlags flags{};
    u16           statusDetail{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderModifyResponse& o)
{
    // clang-format off
    s << "[OrderModifyResponse]=";
    s << "Header: "       << o.header       << ' ';
    s << "OrderRef: "     << o.orderRef     << ' ';
    s << "RequestRef: "   << o.requestRef   << ' ';
    s << "Status: "       << o.status       << ' ';
    s << "Timestamp: "    << o.timestamp    << ' ';
    s << "UserTag: "      << o.userTag      << ' ';
    s << "Flags: "        << o.flags        << ' ';
    s << "StatusDetail: " << o.statusDetail;
    // clang-format on
    return s;
}

} // namespace EQX::BTI

#endif
