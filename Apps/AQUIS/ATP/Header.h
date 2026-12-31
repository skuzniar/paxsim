#ifndef AQUIS_ATP_Header_dot_h
#define AQUIS_ATP_Header_dot_h

#include "Types.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Message header common to all ATP messages (spec section 3.2.1).
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct Header
{
    u16 length{};   // Length of message including this header
    u8  msgType{};  // Message type
    u32 msgSeqNo{}; // Message sequence number, from the user or Aquis

    Header(uint8_t type, uint16_t length)
      : length(length)
      , msgType(type)
    {
    }

    std::size_t size() const
    {
        return this->length;
    }

    const char* data() const
    {
        return reinterpret_cast<const char*>(this);
    }
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const Header& o)
{
    // clang-format off
    s << "[Header]=";
    s << "Length: "   << o.length   << ' ';
    s << "MsgType: "  << o.msgType  << ' ';
    s << "MsgSeqNo: " << o.msgSeqNo;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
