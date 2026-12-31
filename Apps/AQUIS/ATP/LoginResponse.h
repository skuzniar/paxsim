#ifndef AQUIS_ATP_LoginResponse_dot_h
#define AQUIS_ATP_LoginResponse_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Login Response. Sent by Aquis to accept or reject a Login.
//---------------------------------------------------------------------------------------------------------------------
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

    friend [[cppgen::auto]] std::ostream& operator<<(std::ostream& s, ResultCode o)
    {
        switch (o) {
                // clang-format off
            case ResultCode::Successful:           s << "0(Successful)";           break;
            case ResultCode::AlreadyLoggedIn:      s << "1(AlreadyLoggedIn)";      break;
            case ResultCode::SequenceNumberError:  s << "2(SequenceNumberError)";  break;
            case ResultCode::UnsupportedProtocol:  s << "3(UnsupportedProtocol)";  break;
            case ResultCode::FailedAuthentication: s << "4(FailedAuthentication)"; break;
            case ResultCode::UnknownSourceNetwork: s << "5(UnknownSourceNetwork)"; break;
            default: s << std::to_string(static_cast<std::underlying_type_t<ResultCode>>(o)) + "(Invalid ResultCode)"; break;
                // clang-format on
        };
        return s;
    }

    Header     header = { Type, sizeof(LoginResponse) };
    ResultCode resultCode{};
    u32        clientSeqNo{}; // Next sequence number Aquis expects to receive
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const LoginResponse& o)
{
    // clang-format off
    s << "[LoginResponse]=";
    s << "Header: "      << o.header      << ' ';
    s << "ResultCode: "  << o.resultCode  << ' ';
    s << "ClientSeqNo: " << o.clientSeqNo;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
