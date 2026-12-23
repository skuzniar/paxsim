#ifndef EQX_BTI_OrderModifyResponse_dot_h
#define EQX_BTI_OrderModifyResponse_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct OrderModifyResponse
{
    static constexpr uint8_t Type = 10;

    Header        header = { Type, sizeof(OrderModifyResponse) };
    u64           orderRef{};
    u64           requestRef{};
    OrderStatus   status{};
    Time          timestamp{};
    u64           userTag{};
    ResponseFlags flags{};
    u16           statusDetail{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
