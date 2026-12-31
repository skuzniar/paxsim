#ifndef EQX_BTI_Login_dot_h
#define EQX_BTI_Login_dot_h

#include "Header.h"

namespace EQX::BTI {

#pragma pack(1)
struct Login
{
    static constexpr uint8_t Type = 1;

    Login() = default;

    Login(std::string_view user, std::string_view password)
      : senderID(user)
      , password(password)
    {
    }

    Header   header          = { Type, sizeof(Login) };
    u16      protocolVersion = 0x0405; // ATP 4.5
    Char<16> senderID{};
    Char<16> password{};
    u16      inactivityTimeout{};
    u64      atpSeqNo{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const Login& o)
{
    // clang-format off
    s << "[Login]=";
    s << "Header: "            << o.header            << ' ';
    s << "ProtocolVersion: "   << o.protocolVersion   << ' ';
    s << "SenderID: "          << o.senderID          << ' ';
    s << "Password: "          << o.password          << ' ';
    s << "InactivityTimeout: " << o.inactivityTimeout << ' ';
    s << "AtpSeqNo: "          << o.atpSeqNo;
    // clang-format on
    return s;
}

} // namespace EQX::BTI

#endif
