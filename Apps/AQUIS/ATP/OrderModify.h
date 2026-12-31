#ifndef AQUIS_ATP_OrderModify_dot_h
#define AQUIS_ATP_OrderModify_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Order Modify. Modifies price and/or quantity of an open order; answered with an Order Modify Response.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct OrderModify
{
    static constexpr uint8_t Type = 9;

    Header        header = { Type, sizeof(OrderModify) };
    u32           orderRef{};
    Price         price{};
    u32           quantity{}; // New total order quantity
    u64           userTag{};
    OrderFlags    flags{};            // Optional, defaults to original order value
    DecisionMaker decisionMaker[3]{}; // tableSelect1..3 / shortCode1..3
    OrderCapacity orderCapacity{};    // Optional, defaults to original order value
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderModify& o)
{
    // clang-format off
    s << "[OrderModify]=";
    s << "Header: "        << o.header        << ' ';
    s << "OrderRef: "      << o.orderRef      << ' ';
    s << "Price: "         << o.price         << ' ';
    s << "Quantity: "      << o.quantity      << ' ';
    s << "UserTag: "       << o.userTag       << ' ';
    s << "Flags: "         << o.flags         << ' ';
    s << "DecisionMaker: " << o.decisionMaker << ' ';
    s << "OrderCapacity: " << o.orderCapacity;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
