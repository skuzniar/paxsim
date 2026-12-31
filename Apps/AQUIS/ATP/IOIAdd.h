#ifndef AQUIS_ATP_IOIAdd_dot_h
#define AQUIS_ATP_IOIAdd_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// IOI Add. Sends a conditional into the AMP; answered with an Order Add Response.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct IOIAdd
{
    static constexpr uint8_t Type = 27;

    Header         header = { Type, sizeof(IOIAdd) };
    u16            securityID{}; // Numeric security identifier
    OrderType      orderType{};
    TimeInForce    timeInForce{};
    Side           side{};
    u32            quantity{}; // Number of shares
    Price          price{};
    OrderCapacity  orderCapacity{};
    Account        account{}; // Clearing account identifier
    u64            userTag{};
    OrderFlags     flags{};
    DecisionMaker  decisionMaker[3]{}; // tableSelect1..3 / shortCode1..3
    u32            minQty{};           // 0 = no minimum
    IOIFlags       ioiFlags{};         // stpEnable, lisOnly
    OptimXUniverse optimXUniverse{};
    Char<50>       blotterBlacklist{}; // Blacklist as agreed with OptimX
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const IOIAdd& o)
{
    // clang-format off
    s << "[IOIAdd]=";
    s << "Header: "           << o.header           << ' ';
    s << "SecurityID: "       << o.securityID       << ' ';
    s << "OrderType: "        << o.orderType        << ' ';
    s << "TimeInForce: "      << o.timeInForce      << ' ';
    s << "Side: "             << o.side             << ' ';
    s << "Quantity: "         << o.quantity         << ' ';
    s << "Price: "            << o.price            << ' ';
    s << "OrderCapacity: "    << o.orderCapacity    << ' ';
    s << "Account: "          << o.account          << ' ';
    s << "UserTag: "          << o.userTag          << ' ';
    s << "Flags: "            << o.flags            << ' ';
    s << "DecisionMaker: "    << o.decisionMaker    << ' ';
    s << "MinQty: "           << o.minQty           << ' ';
    s << "IoiFlags: "         << o.ioiFlags         << ' ';
    s << "OptimXUniverse: "   << o.optimXUniverse   << ' ';
    s << "BlotterBlacklist: " << o.blotterBlacklist;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
