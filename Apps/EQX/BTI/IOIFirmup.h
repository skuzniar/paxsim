#ifndef EQX_BTI_IOIFirmup_dot_h
#define EQX_BTI_IOIFirmup_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct IOIFirmup
{
    static constexpr uint8_t Type = 29;

    Header      header = { Type, sizeof(IOIFirmup) };
    u64         orderRef{};
    Price       price{};
    u64         quantity{};
    u64         minQty{};
    u64         userTag{};
    TimeInForce timeInForce{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
