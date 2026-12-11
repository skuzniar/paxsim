#ifndef ReplacePending_h
#define ReplacePending_h

#include "PacketHeader.h"

namespace OUCH::OUCH50 {

#pragma pack(1)
struct ReplacePending
{
    static constexpr char Type = 'N';

    enum class Reason : uint8_t
    {
        ReplacePendingCompletionOfAuction = 'A',
        SystemProcessing                  = 'S',
    };

    friend [[cppgen::auto]] std::ostream& operator<<(std::ostream& s, Reason o)
    {
        switch (o) {
                // clang-format off
            case Reason::ReplacePendingCompletionOfAuction: s << "'A'(ReplacePendingCompletionOfAuction)"; break;
            case Reason::SystemProcessing:                  s << "'S'(SystemProcessing)";                 break;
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
        if (v == "ReplacePendingCompletionOfAuction") return Reason::ReplacePendingCompletionOfAuction;
        if (v == "SystemProcessing")                  return Reason::SystemProcessing;
        // clang-format on
        throw std::out_of_range("Value " + std::string(v) + " is outside of Reason enumeration range.");
    }

    SequencedData header = { Type, sizeof(ReplacePending) };
    Timestamp     timestamp;
    UserRefNum    origUserRefNum;
    UserRefNum    userRefNum;
    Reason        reason;
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const ReplacePending& o)
{
    // clang-format off
    s << "[ReplacePending]=";
    s << "Header: "         << o.header         << ' ';
    s << "Timestamp: "      << o.timestamp      << ' ';
    s << "OrigUserRefNum: " << o.origUserRefNum << ' ';
    s << "UserRefNum: "     << o.userRefNum     << ' ';
    s << "Reason: "         << o.reason;
    // clang-format on
    return s;
}

} // namespace OUCH::OUCH50

#endif
