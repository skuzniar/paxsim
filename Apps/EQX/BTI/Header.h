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

} // namespace EQX::BTI

#endif
