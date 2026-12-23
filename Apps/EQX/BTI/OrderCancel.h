#ifndef EQX_BTI_OrderCancel_dot_h
#define EQX_BTI_OrderCancel_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct OrderCancel
{
    static constexpr uint8_t Type = 7;

    Header        header = { Type, sizeof(OrderCancel) };
    u64           orderRef{};
    u64           userTag{};
    OrderFlags    flags{};
    DecisionMaker decisionMaker[3]{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
