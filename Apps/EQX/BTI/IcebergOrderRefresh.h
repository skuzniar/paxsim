#ifndef EQX_BTI_IcebergOrderRefresh_dot_h
#define EQX_BTI_IcebergOrderRefresh_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct IcebergOrderRefresh
{
    static constexpr uint8_t Type = 23;

    Header header = { Type, sizeof(IcebergOrderRefresh) };
    u64    orderRef{};
    u64    origAqxOrdID{};
    u64    newAqxOrdID{};
    u64    quantity{};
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

} // namespace EQX::BTI

#endif
