#ifndef EQX_BTI_OrderAddExtended_dot_h
#define EQX_BTI_OrderAddExtended_dot_h

#include "Header.h"
#include "OrderAdd.h"
#include <type_traits>

namespace EQX::BTI {

#pragma pack(1)
struct OrderAddExtended
{
    static constexpr uint8_t Type = 21;

    Header        header = { Type, sizeof(OrderAddExtended) };
    u32           securityID{};
    OrderType     orderType{};
    TimeInForce   timeInForce{};
    Side          side{};
    u64           quantity{};
    Price         price{};
    OrderCapacity orderCapacity{};
    u16           account{};
    u64           userTag{};
    OrderFlags    flags{};
    DecisionMaker decisionMaker[3]{};
    u64           displayQuantity{};
    u64           minQty{};
    LISFlags      lisFlags{};
    u64           reserved0{};
    u64           reserved1{};
    u16           reserved2{};
    u64           reserved3{};
    u64           displayLowQty{};
    u64           displayHighQty{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderAddExtended& o)
{
    // clang-format off
    s << "[OrderAddExtended]=";
    s << "Header: "          << o.header          << ' ';
    s << "SecurityID: "      << o.securityID      << ' ';
    s << "OrderType: "       << o.orderType       << ' ';
    s << "TimeInForce: "     << o.timeInForce     << ' ';
    s << "Side: "            << o.side            << ' ';
    s << "Quantity: "        << o.quantity        << ' ';
    s << "Price: "           << o.price           << ' ';
    s << "OrderCapacity: "   << o.orderCapacity   << ' ';
    s << "Account: "         << o.account         << ' ';
    s << "UserTag: "         << o.userTag         << ' ';
    s << "Flags: "           << o.flags           << ' ';
    s << "DecisionMaker: "   << o.decisionMaker   << ' ';
    s << "DisplayQuantity: " << o.displayQuantity << ' ';
    s << "MinQty: "          << o.minQty          << ' ';
    s << "LisFlags: "        << o.lisFlags        << ' ';
    s << "Reserved0: "       << o.reserved0       << ' ';
    s << "Reserved1: "       << o.reserved1       << ' ';
    s << "Reserved2: "       << o.reserved2       << ' ';
    s << "Reserved3: "       << o.reserved3       << ' ';
    s << "DisplayLowQty: "   << o.displayLowQty   << ' ';
    s << "DisplayHighQty: "  << o.displayHighQty;
    // clang-format on
    return s;
}

} // namespace EQX::BTI

#endif
