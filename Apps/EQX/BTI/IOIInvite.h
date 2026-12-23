#ifndef EQX_BTI_IOIInvite_dot_h
#define EQX_BTI_IOIInvite_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct IOIInvite
{
    static constexpr uint8_t Type = 28;

    Header header = { Type, sizeof(IOIInvite) };
    u64    orderRef{};
    Price  price{};
    u64    quantity{};
    u64    minQty{};
    Time   timestamp{};
    u64    userTag{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
