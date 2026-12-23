#ifndef EQX_BTI_OrderAddExtended_dot_h
#define EQX_BTI_OrderAddExtended_dot_h

#include "Header.h"
#include "OrderAdd.h"
#include <type_traits>

namespace EQX::BTI {

#pragma pack(1)
struct OrderAddExtended
{
    static constexpr uint8_t Type = 21;

    Header        header = { Type, sizeof(OrderAddExtended) };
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
    u64           displayQuantity{};
    u64           minQty{};
    LISFlags      lisFlags{};
    u64           reserved0{};
    u64           reserved1{};
    u16           reserved2{};
    u64           reserved3{};
    u64           displayLowQty{};
    u64           displayHighQty{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
