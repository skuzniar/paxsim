#ifndef AQUIS_ATP_LogoutRequest_dot_h
#define AQUIS_ATP_LogoutRequest_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Logout Request. Sent by the trading Member to close the session. Header only.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct LogoutRequest
{
    static constexpr uint8_t Type = 3;

    Header header = { Type, sizeof(LogoutRequest) };
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const LogoutRequest& o)
{
    // clang-format off
    s << "[LogoutRequest]=";
    s << "Header: " << o.header;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
