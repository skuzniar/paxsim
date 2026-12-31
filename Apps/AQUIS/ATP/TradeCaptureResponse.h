#ifndef AQUIS_ATP_TradeCaptureResponse_dot_h
#define AQUIS_ATP_TradeCaptureResponse_dot_h

#include "Header.h"

namespace AQUIS::ATP {

//---------------------------------------------------------------------------------------------------------------------
// Trade Capture Response. Accepts or rejects a Trade Capture.
//---------------------------------------------------------------------------------------------------------------------
#pragma pack(1)
struct TradeCaptureResponse
{
    static constexpr uint8_t Type = 18;

    Header      header = { Type, sizeof(TradeCaptureResponse) };
    OrderStatus status{};
    u32         tradeRef{};   // TVTIC
    u32         requestRef{}; // msgSeqNo of the Trade Capture
    u64         userTag{};
};
#pragma pack()

inline [[cppgen::auto]] std::ostream&
operator<<(std::ostream& s, const TradeCaptureResponse& o)
{
    // clang-format off
    s << "[TradeCaptureResponse]=";
    s << "Header: "     << o.header     << ' ';
    s << "Status: "     << o.status     << ' ';
    s << "TradeRef: "   << o.tradeRef   << ' ';
    s << "RequestRef: " << o.requestRef << ' ';
    s << "UserTag: "    << o.userTag;
    // clang-format on
    return s;
}

} // namespace AQUIS::ATP

#endif
