#ifndef EQX_BTI_OrderAdd_dot_h
#define EQX_BTI_OrderAdd_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct OrderAdd
{
    static constexpr uint8_t Type = 5;

    Header        header = { Type, sizeof(OrderAdd) };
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
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderAdd& o)
{
    // clang-format off
    s << "[OrderAdd]=";
    s << "Header: "        << o.header        << ' ';
    s << "SecurityID: "    << o.securityID    << ' ';
    s << "OrderType: "     << o.orderType     << ' ';
    s << "TimeInForce: "   << o.timeInForce   << ' ';
    s << "Side: "          << o.side          << ' ';
    s << "Quantity: "      << o.quantity      << ' ';
    s << "Price: "         << o.price         << ' ';
    s << "OrderCapacity: " << o.orderCapacity << ' ';
    s << "Account: "       << o.account       << ' ';
    s << "UserTag: "       << o.userTag       << ' ';
    s << "Flags: "         << o.flags         << ' ';
    s << "DecisionMaker: " << o.decisionMaker;
    // clang-format on
    return s;
}

} // namespace EQX::BTI

#endif
