#ifndef AQUIS_ATP_OrderCancel_dot_h
#define AQUIS_ATP_OrderCancel_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Order Cancel. Requests cancellation of an open order; answered with an Order Cancel Response.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct OrderCancel
{
    static constexpr uint8_t Type = 7;

    Header        header = { Type, sizeof(OrderCancel) };
    u32           orderRef{};
    u64           userTag{};
    OrderFlags    flags{};            // Optional, defaults to original order value
    DecisionMaker decisionMaker[3]{}; // tableSelect1..3 / shortCode1..3
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const OrderCancel& o)
{
    // clang-format off
    s << "[OrderCancel]=";
    s << "Header: "        << o.header        << ' ';
    s << "OrderRef: "      << o.orderRef      << ' ';
    s << "UserTag: "       << o.userTag       << ' ';
    s << "Flags: "         << o.flags         << ' ';
    s << "DecisionMaker: " << o.decisionMaker;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
