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

} // namespace EQX::BTI

#endif
