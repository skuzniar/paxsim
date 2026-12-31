#ifndef AQUIS_ATP_IOIFirmup_dot_h
#define AQUIS_ATP_IOIFirmup_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// IOI Firmup. Response to an IOI Invite; answered with an Order Modify Response.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct IOIFirmup
{
    static constexpr uint8_t Type = 29;

    Header header = { Type, sizeof(IOIFirmup) };
    u32    orderRef{};
    Price  price{};
    u32    quantity{};
    u32    minQty{}; // 0 = no minimum
    u64    userTag{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const IOIFirmup& o)
{
    // clang-format off
    s << "[IOIFirmup]=";
    s << "Header: "   << o.header   << ' ';
    s << "OrderRef: " << o.orderRef << ' ';
    s << "Price: "    << o.price    << ' ';
    s << "Quantity: " << o.quantity << ' ';
    s << "MinQty: "   << o.minQty   << ' ';
    s << "UserTag: "  << o.userTag;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
