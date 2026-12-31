#ifndef AQUIS_ATP_OrderModifyExtended_dot_h
#define AQUIS_ATP_OrderModifyExtended_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Order Modify Extended. Modifies an order entered with Order Add Extended.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct OrderModifyExtended
{
    static constexpr uint8_t Type = 22;

    Header        header = { Type, sizeof(OrderModifyExtended) };
    u32           orderRef{};
    Price         price{};
    u32           quantity{}; // New total order quantity
    u64           userTag{};
    OrderFlags    flags{};            // Optional, defaults to original order value
    DecisionMaker decisionMaker[3]{}; // tableSelect1..3 / shortCode1..3
    OrderCapacity orderCapacity{};    // Optional, defaults to original order value
    u32           displayQuantity{};
    u32           minQty{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderModifyExtended& o)
{
    // clang-format off
    s << "[OrderModifyExtended]=";
    s << "Header: "          << o.header          << ' ';
    s << "OrderRef: "        << o.orderRef        << ' ';
    s << "Price: "           << o.price           << ' ';
    s << "Quantity: "        << o.quantity        << ' ';
    s << "UserTag: "         << o.userTag         << ' ';
    s << "Flags: "           << o.flags           << ' ';
    s << "DecisionMaker: "   << o.decisionMaker   << ' ';
    s << "OrderCapacity: "   << o.orderCapacity   << ' ';
    s << "DisplayQuantity: " << o.displayQuantity << ' ';
    s << "MinQty: "          << o.minQty;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
