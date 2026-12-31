#ifndef EQX_BTI_Header_dot_h
#define EQX_BTI_Header_dot_h

#include "Types.h"

namespace EQX::BTI {

#pragma pack(1)
struct Header
{
    u16 length{};
    u8  msgType{};
    u64 msgSeqNo{};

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

} // namespace EQX::BTI

#endif
