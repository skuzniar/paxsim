#ifndef EQX_BTI_IOIAdd_dot_h
#define EQX_BTI_IOIAdd_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct IOIAdd
{
    static constexpr uint8_t Type = 27;

    Header        header = { Type, sizeof(IOIAdd) };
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
    u64           minQty{};
    LISFlags      lisFlags{};
    u8            reserved{};
    Char<50>      reserved_{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const IOIAdd& o)
{
    // clang-format off
    s << "[IOIAdd]=";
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
    s << "DecisionMaker: " << o.decisionMaker << ' ';
    s << "MinQty: "        << o.minQty        << ' ';
    s << "LisFlags: "      << o.lisFlags      << ' ';
    s << "Reserved: "      << o.reserved      << ' ';
    s << "Reserved_: "     << o.reserved_;
    // clang-format on
    return s;
}

} // namespace EQX::BTI

#endif
