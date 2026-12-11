#ifndef CancelPending_h
#define CancelPending_h

#include "PacketHeader.h"

namespace OUCH::OUCH50 {

#pragma pack(1)
struct CancelPending
{
    static constexpr char Type = 'P';

    enum class Reason : uint8_t
    {
        CancelPendingCompletionOfAuction = 'A',
        SystemProcessing                 = 'S',
    };

    friend [[cppgen::auto]] std::ostream& operator<<(std::ostream& s, Reason o)
    {
        switch (o) {
                // clang-format off
            case Reason::CancelPendingCompletionOfAuction: s << "'A'(CancelPendingCompletionOfAuction)"; break;
            case Reason::SystemProcessing:                 s << "'S'(SystemProcessing)";                 break;
            default: s << std::to_string(static_cast<std::underlying_type_t<Reason>>(o)) + "(Invalid Reason)"; break;
                // clang-format on
        };
        return s;
    }

    template<typename T>
    static [[cppgen::auto]] T enum_cast(std::string_view v);

    template<>
    [[cppgen::auto]] Reason enum_cast<Reason>(std::string_view v)
    {
        // clang-format off
        if (v == "CancelPendingCompletionOfAuction") return Reason::CancelPendingCompletionOfAuction;
        if (v == "SystemProcessing")                 return Reason::SystemProcessing;
        // clang-format on
        throw std::out_of_range("Value " + std::string(v) + " is outside of Reason enumeration range.");
    }

    SequencedData header = { Type, sizeof(CancelPending) };
    Timestamp     timestamp;
    UserRefNum    userRefNum;
    Reason        reason;
    // Appendages;
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const CancelPending& o)
{
    // clang-format off
    s << "[CancelPending]=";
    s << "Header: "            << o.header            << ' ';
    s << "Timestamp: "         << o.timestamp         << ' ';
    s << "UserRefNum: "        << o.userRefNum        << ' ';
    s << "Reason: "            << o.reason;
    // clang-format on
    return s;
}

} // namespace OUCH::OUCH50

#endif
