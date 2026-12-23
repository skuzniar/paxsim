#ifndef EQX_BTI_LogoutRequest_dot_h
#define EQX_BTI_LogoutRequest_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct LogoutRequest
{
    static constexpr uint8_t Type = 3;

    Header header = { Type, sizeof(LogoutRequest) };
};
#pragma pack()

} // namespace EQX::BTI

#endif
