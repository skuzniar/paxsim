#ifndef AQUIS_ATP_IOIInvite_dot_h
#define AQUIS_ATP_IOIInvite_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// IOI Invite. Firm up invite from Aquis; expires 300ms after the timestamp.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct IOIInvite
{
    static constexpr uint8_t Type = 28;

    Header header = { Type, sizeof(IOIInvite) };
    u32    orderRef{};
    Price  price{};
    u32    quantity{}; // Maximum quantity available to be traded
    u32    minQty{};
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

} // namespace AQUIS::ATP

#endif
