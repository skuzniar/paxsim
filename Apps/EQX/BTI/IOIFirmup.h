#ifndef EQX_BTI_IOIFirmup_dot_h
#define EQX_BTI_IOIFirmup_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct IOIFirmup
{
    static constexpr uint8_t Type = 29;

    Header      header = { Type, sizeof(IOIFirmup) };
    u64         orderRef{};
    Price       price{};
    u64         quantity{};
    u64         minQty{};
    u64         userTag{};
    TimeInForce timeInForce{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const IOIFirmup& o)
{
    // clang-format off
    s << "[IOIFirmup]=";
    s << "Header: "      << o.header      << ' ';
    s << "OrderRef: "    << o.orderRef    << ' ';
    s << "Price: "       << o.price       << ' ';
    s << "Quantity: "    << o.quantity    << ' ';
    s << "MinQty: "      << o.minQty      << ' ';
    s << "UserTag: "     << o.userTag     << ' ';
    s << "TimeInForce: " << o.timeInForce;
    // clang-format on
    return s;
}

} // namespace EQX::BTI

#endif
