#ifndef EQX_BTI_Heartbeat_dot_h
#define EQX_BTI_Heartbeat_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct Heartbeat
{
    static constexpr uint8_t Type = 0;

    Header header = { Type, sizeof(Heartbeat) };
};
#pragma pack()

} // namespace EQX::BTI

#endif
