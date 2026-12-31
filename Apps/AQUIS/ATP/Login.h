#ifndef AQUIS_ATP_Login_dot_h
#define AQUIS_ATP_Login_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Login. Sent by the trading Member to establish or re-establish a trading session.
//---------------------------------------------------------------------------------------------------------------------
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
    u16      protocolVersion = 0x020b; // ATP 2.11: major version in MSB, minor version in LSB
    Char<16> senderID{};
    Char<16> password{};
    u16      inactivityTimeout{}; // Seconds, optional
    u32      atpSeqNo{};          // Next sequence number expected from Aquis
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

} // namespace AQUIS::ATP

#endif
