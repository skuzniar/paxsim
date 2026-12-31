#ifndef AQUIS_ATP_OrderModifyResponse_dot_h
#define AQUIS_ATP_OrderModifyResponse_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Order Modify Response. Accepts or rejects an Order Modify, Order Modify Extended or IOI Firmup.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct OrderModifyResponse
{
    static constexpr uint8_t Type = 10;

    Header        header = { Type, sizeof(OrderModifyResponse) };
    u32           orderRef{};
    u32           requestRef{}; // msgSeqNo of the Order Modify
    OrderStatus   status{};
    Time          timestamp{};
    u64           userTag{};
    ResponseFlags flags{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderModifyResponse& o)
{
    // clang-format off
    s << "[OrderModifyResponse]=";
    s << "Header: "     << o.header     << ' ';
    s << "OrderRef: "   << o.orderRef   << ' ';
    s << "RequestRef: " << o.requestRef << ' ';
    s << "Status: "     << o.status     << ' ';
    s << "Timestamp: "  << o.timestamp  << ' ';
    s << "UserTag: "    << o.userTag    << ' ';
    s << "Flags: "      << o.flags;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
