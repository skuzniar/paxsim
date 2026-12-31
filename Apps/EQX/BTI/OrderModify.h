#ifndef EQX_BTI_OrderModify_dot_h
#define EQX_BTI_OrderModify_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct OrderModify
{
    static constexpr uint8_t Type = 9;

    Header        header = { Type, sizeof(OrderModify) };
    u64           orderRef{};
    Price         price{};
    u64           quantity{};
    u64           userTag{};
    OrderFlags    flags{};
    DecisionMaker decisionMaker[3]{};
    OrderCapacity orderCapacity{};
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

} // namespace EQX::BTI

#endif
