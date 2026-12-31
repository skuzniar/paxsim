#ifndef AQUIS_ATP_Logout_dot_h
#define AQUIS_ATP_Logout_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Logout. Sent by Aquis; the TCP/IP connection is closed immediately afterwards.
//---------------------------------------------------------------------------------------------------------------------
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

    friend [[cppgen::auto]] std::ostream& operator<<(std::ostream& s, ReasonCode o)
    {
        switch (o) {
                // clang-format off
            case ReasonCode::UserRequested:       s << "0(UserRequested)";       break;
            case ReasonCode::Admin:               s << "1(Admin)";               break;
            case ReasonCode::Disconnect:          s << "2(Disconnect)";          break;
            case ReasonCode::EndOfDay:            s << "3(EndOfDay)";            break;
            case ReasonCode::InactivityTimeout:   s << "4(InactivityTimeout)";   break;
            case ReasonCode::ProtocolError:       s << "5(ProtocolError)";       break;
            case ReasonCode::SequenceNumberError: s << "6(SequenceNumberError)"; break;
            default: s << std::to_string(static_cast<std::underlying_type_t<ReasonCode>>(o)) + "(Invalid ReasonCode)"; break;
                // clang-format on
        };
        return s;
    }

    Header     header = { Type, sizeof(Logout) };
    ReasonCode reasonCode{};
    Char<32>   reasonText{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const Logout& o)
{
    // clang-format off
    s << "[Logout]=";
    s << "Header: "     << o.header     << ' ';
    s << "ReasonCode: " << o.reasonCode << ' ';
    s << "ReasonText: " << o.reasonText;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
