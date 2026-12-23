#ifndef EQX_BTI_Trade_dot_h
#define EQX_BTI_Trade_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct Trade
{
    static constexpr uint8_t Type = 11;

    Header             header = { Type, sizeof(Trade) };
    u64                orderRef{};
    u64                quantity{};
    Price              price{};
    Side               side{};
    u64                tradeRef{};
    u8                 reserved{};
    LiquidityIndicator liqIndicator{};
    u32                securityID{};
    Time               timestamp{};
    u64                userTag{};
    ResponseFlags      flags{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
