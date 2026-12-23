#ifndef EQX_BTI_OrderCancelResponse_dot_h
#define EQX_BTI_OrderCancelResponse_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct OrderCancelResponse
{
    static constexpr uint8_t Type = 8;

    Header      header = { Type, sizeof(OrderCancelResponse) };
    u64         orderRef{};
    u64         requestRef{};
    OrderStatus status{};
    Time        timestamp{};
    u64         userTag{};
    u16         statusDetail{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
