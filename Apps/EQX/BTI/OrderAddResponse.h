#ifndef EQX_BTI_OrderAddResponse_dot_h
#define EQX_BTI_OrderAddResponse_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct OrderAddResponse
{
    static constexpr uint8_t Type = 6;

    using Flags = ResponseFlags;

    Header      header = { Type, sizeof(OrderAddResponse) };
    u64         orderRef{};
    u64         marketDataID{};
    OrderStatus status{};
    u64         tradedQuantity{};
    Time        timestamp{};
    u64         userTag{};
    Flags       flags{};
    u16         statusDetail{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
