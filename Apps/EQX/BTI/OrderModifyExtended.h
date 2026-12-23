#ifndef EQX_BTI_OrderModifyExtended_dot_h
#define EQX_BTI_OrderModifyExtended_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct OrderModifyExtended
{
    static constexpr uint8_t Type = 22;

    Header        header = { Type, sizeof(OrderModifyExtended) };
    u64           orderRef{};
    Price         price{};
    u64           quantity{};
    u64           userTag{};
    OrderFlags    flags{};
    DecisionMaker decisionMaker[3]{};
    OrderCapacity orderCapacity{};
    u64           displayQuantity{};
    u64           minQty{};
    u64           reserved{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
