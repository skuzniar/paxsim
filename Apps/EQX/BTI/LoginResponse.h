#ifndef EQX_BTI_LoginResponse_dot_h
#define EQX_BTI_LoginResponse_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct LoginResponse
{
    static constexpr uint8_t Type = 2;

    enum class ResultCode : u8
    {
        Successful           = 0,
        AlreadyLoggedIn      = 1,
        SequenceNumberError  = 2,
        UnsupportedProtocol  = 3,
        FailedAuthentication = 4,
        UnknownSourceNetwork = 5,
    };

    Header     header = { Type, sizeof(LoginResponse) };
    ResultCode resultCode{};
    u64        clientSeqNo{};
};
#pragma pack()

} // namespace EQX::BTI

#endif
