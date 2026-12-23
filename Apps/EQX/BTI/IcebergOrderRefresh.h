#ifndef EQX_BTI_IcebergOrderRefresh_dot_h
#define EQX_BTI_IcebergOrderRefresh_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct IcebergOrderRefresh
{
    static constexpr uint8_t Type = 23;

    Header header = { Type, sizeof(IcebergOrderRefresh) };
    u64    orderRef{};
    u64    origAqxOrdID{};
    u64    newAqxOrdID{};
    u64    quantity{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
