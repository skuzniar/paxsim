#ifndef AQUIS_ATP_Heartbeat_dot_h
#define AQUIS_ATP_Heartbeat_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Heartbeat. Header only; msgSeqNo carries the next business message sequence number.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct Heartbeat
{
    static constexpr uint8_t Type = 0;

    Header header = { Type, sizeof(Heartbeat) };
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const Heartbeat& o)
{
    // clang-format off
    s << "[Heartbeat]=";
    s << "Header: " << o.header;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
