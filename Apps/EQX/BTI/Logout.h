#ifndef EQX_BTI_Logout_dot_h
#define EQX_BTI_Logout_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct Logout
{
    static constexpr uint8_t Type = 4;

    enum class ReasonCode : u8
    {
        UserRequested       = 0,
        Admin               = 1,
        Disconnect          = 2,
        EndOfDay            = 3,
        InactivityTimeout   = 4,
        ProtocolError       = 5,
        SequenceNumberError = 6,
    };

    Header     header = { Type, sizeof(Logout) };
    ReasonCode reasonCode{};
    Char<32>   reasonText{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
