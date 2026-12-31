#ifndef EQX_BTI_IOIInvite_dot_h
#define EQX_BTI_IOIInvite_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct IOIInvite
{
    static constexpr uint8_t Type = 28;

    Header header = { Type, sizeof(IOIInvite) };
    u64    orderRef{};
    Price  price{};
    u64    quantity{};
    u64    minQty{};
    Time   timestamp{};
    u64    userTag{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const IOIInvite& o)
{
    // clang-format off
    s << "[IOIInvite]=";
    s << "Header: "    << o.header    << ' ';
    s << "OrderRef: "  << o.orderRef  << ' ';
    s << "Price: "     << o.price     << ' ';
    s << "Quantity: "  << o.quantity  << ' ';
    s << "MinQty: "    << o.minQty    << ' ';
    s << "Timestamp: " << o.timestamp << ' ';
    s << "UserTag: "   << o.userTag;
    // clang-format on
    return s;
}

} // namespace EQX::BTI

#endif
