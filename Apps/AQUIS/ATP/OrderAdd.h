#ifndef AQUIS_ATP_OrderAdd_dot_h
#define AQUIS_ATP_OrderAdd_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Order Add. Enters an order for a security; answered with an Order Add Response.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct OrderAdd
{
    static constexpr uint8_t Type = 5;

    Header        header = { Type, sizeof(OrderAdd) };
    u16           securityID{}; // Numeric security identifier
    OrderType     orderType{};
    TimeInForce   timeInForce{};
    Side          side{};
    u32           quantity{}; // Number of shares
    Price         price{};
    OrderCapacity orderCapacity{};
    Account       account{}; // Clearing account identifier
    u64           userTag{};
    OrderFlags    flags{};
    DecisionMaker decisionMaker[3]{}; // tableSelect1..3 / shortCode1..3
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

} // namespace AQUIS::ATP

#endif
