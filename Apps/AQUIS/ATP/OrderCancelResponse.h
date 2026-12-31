#ifndef AQUIS_ATP_OrderCancelResponse_dot_h
#define AQUIS_ATP_OrderCancelResponse_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Order Cancel Response. Accepts or rejects an Order Cancel; also used for unsolicited cancels.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct OrderCancelResponse
{
    static constexpr uint8_t Type = 8;

    Header      header = { Type, sizeof(OrderCancelResponse) };
    u32         orderRef{};
    u32         requestRef{}; // msgSeqNo of the Order Cancel, 0 for Aquis or MaC generated cancels
    OrderStatus status{};
    Time        timestamp{};
    u64         userTag{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderCancelResponse& o)
{
    // clang-format off
    s << "[OrderCancelResponse]=";
    s << "Header: "     << o.header     << ' ';
    s << "OrderRef: "   << o.orderRef   << ' ';
    s << "RequestRef: " << o.requestRef << ' ';
    s << "Status: "     << o.status     << ' ';
    s << "Timestamp: "  << o.timestamp  << ' ';
    s << "UserTag: "    << o.userTag;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
