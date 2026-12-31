#ifndef AQUIS_ATP_IcebergOrderRefresh_dot_h
#define AQUIS_ATP_IcebergOrderRefresh_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Iceberg Order Refresh. Notifies the Member that an iceberg order was refreshed from reserve.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct IcebergOrderRefresh
{
    static constexpr uint8_t Type = 23;

    Header header = { Type, sizeof(IcebergOrderRefresh) };
    u32    orderRef{};
    u32    origAqxOrdID{}; // Market data ID of the original order
    u32    newAqxOrdID{};  // Market data ID of the refreshed order
    u32    quantity{};     // Refreshed display quantity
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const IcebergOrderRefresh& o)
{
    // clang-format off
    s << "[IcebergOrderRefresh]=";
    s << "Header: "       << o.header       << ' ';
    s << "OrderRef: "     << o.orderRef     << ' ';
    s << "OrigAqxOrdID: " << o.origAqxOrdID << ' ';
    s << "NewAqxOrdID: "  << o.newAqxOrdID  << ' ';
    s << "Quantity: "     << o.quantity;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
