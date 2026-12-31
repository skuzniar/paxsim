#ifndef AQUIS_ATP_OrderAddExtended_dot_h
#define AQUIS_ATP_OrderAddExtended_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Order Add Extended. Order Add with iceberg, minimum quantity, dark and sweep attributes.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct OrderAddExtended
{
    static constexpr uint8_t Type = 21;

    Header        header = { Type, sizeof(OrderAddExtended) };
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
    u32           displayQuantity{};  // Iceberg display quantity, 0 for non-iceberg orders
    u32           minQty{};           // Only valid for OrderType 2, 3 or 12; 0 = no minimum
    ExtendedFlags extendedFlags{};    // stpEnable, lisOnly, routeToLit, routing
    u64           reserved{};
    u64           designatedOrderID{}; // Contra order ID provided by OptimX, 0 if not applicable
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderAddExtended& o)
{
    // clang-format off
    s << "[OrderAddExtended]=";
    s << "Header: "            << o.header            << ' ';
    s << "SecurityID: "        << o.securityID        << ' ';
    s << "OrderType: "         << o.orderType         << ' ';
    s << "TimeInForce: "       << o.timeInForce       << ' ';
    s << "Side: "              << o.side              << ' ';
    s << "Quantity: "          << o.quantity          << ' ';
    s << "Price: "             << o.price             << ' ';
    s << "OrderCapacity: "     << o.orderCapacity     << ' ';
    s << "Account: "           << o.account           << ' ';
    s << "UserTag: "           << o.userTag           << ' ';
    s << "Flags: "             << o.flags             << ' ';
    s << "DecisionMaker: "     << o.decisionMaker     << ' ';
    s << "DisplayQuantity: "   << o.displayQuantity   << ' ';
    s << "MinQty: "            << o.minQty            << ' ';
    s << "ExtendedFlags: "     << o.extendedFlags     << ' ';
    s << "Reserved: "          << o.reserved          << ' ';
    s << "DesignatedOrderID: " << o.designatedOrderID;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
