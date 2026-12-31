#ifndef EQX_BTI_Factory_dot_h
#define EQX_BTI_Factory_dot_h

#include "PaxSim/Core/Streamlog.h"

#include "EQX/BTI/Heartbeat.h"

#include "EQX/BTI/Login.h"
#include "EQX/BTI/LoginResponse.h"
#include "EQX/BTI/LogoutRequest.h"
#include "EQX/BTI/Logout.h"

#include "EQX/BTI/OrderAdd.h"
#include "EQX/BTI/OrderAddExtended.h"
#include "EQX/BTI/OrderAddResponse.h"

#include "EQX/BTI/OrderModify.h"
#include "EQX/BTI/OrderModifyExtended.h"
#include "EQX/BTI/OrderModifyResponse.h"

#include "EQX/BTI/OrderCancel.h"
#include "EQX/BTI/OrderCancelResponse.h"

#include "EQX/BTI/Trade.h"

#include "EQX/BTI/IOIAdd.h"
#include "EQX/BTI/IOIInvite.h"
#include "EQX/BTI/IOIFirmup.h"

#include "EQX/Context/Session.h"
#include "EQX/Types.h"

#include "Common/Config.h"

namespace EQX::BTI {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// BTI protocol message factory.
//---------------------------------------------------------------------------------------------------------------------
class Factory
{
    using Config = Common::Config;

    //-----------------------------------------------------------------------------------------------------------------
    // Expose version specific types
    //-----------------------------------------------------------------------------------------------------------------
public:
    using Header = BTI::Header;

    using Login         = BTI::Login;
    using LoginResponse = BTI::LoginResponse;
    using LogoutRequest = BTI::LogoutRequest;
    using Logout        = BTI::Logout;

    using OrderAdd            = BTI::OrderAdd;
    using OrderAddExtended    = BTI::OrderAddExtended;
    using OrderModify         = BTI::OrderModify;
    using OrderModifyExtended = BTI::OrderModifyExtended;
    using OrderCancel         = BTI::OrderCancel;

    using RejectReason = BTI::RejectReason;

    template<typename Context>
    explicit Factory(Context& context)
      : m_session(context)
    {
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Message arrival.
    //-----------------------------------------------------------------------------------------------------------------
    static std::pair<bool, const Header&> message(const char* buff, std::size_t size)
    {
        const auto* header = reinterpret_cast<const Header*>(buff);
        if (size >= sizeof(Header)) {
            std::size_t length = header->size();
            if (size >= length) {
                return { true, *header };
            }
        }
        return { false, *header };
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Heartbeat and login sequence handling
    //-----------------------------------------------------------------------------------------------------------------
    static auto clientHeartbeat()
    {
        log << level::trace << ts << here << std::endl;
        return Heartbeat();
    }

    static auto serverHeartbeat()
    {
        log << level::trace << ts << here << std::endl;
        return Heartbeat();
    }

    auto loginRequest()
    {
        log << level::trace << ts << here << std::endl;
        return Login(m_session.UserName, m_session.Password);
    }

    static auto loginAccept()
    {
        log << level::trace << ts << here << std::endl;
        return LoginResponse();
    }

    static auto logoutRequest()
    {
        log << level::trace << ts << here << std::endl;
        return LogoutRequest();
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Enter Order handling
    //-----------------------------------------------------------------------------------------------------------------
    // The order reference is the MsgSeqNo of the Order Add message (spec section 5.3).
    static auto clordID(const OrderAdd& msg)
    {
        return msg.header.msgSeqNo;
    }

    static Order order(const OrderAdd& msg)
    {
        return Order(msg.header.msgSeqNo, msg.side, msg.securityID, msg.quantity, msg.price);
    }

    static bool matches(const OrderAdd& msg, const Config& config)
    {
        int quantity = static_cast<int>(config["Quantity"]);
        return msg.quantity == quantity;
    }

    auto accept(const OrderAdd& msg, const Order& order)
    {
        OrderAddResponse omsg;

        omsg.timestamp    = Time::now();
        omsg.userTag      = msg.userTag;
        omsg.orderRef     = order.clordID();
        omsg.marketDataID = order.orderID();
        omsg.status       = OrderStatus::Acknowledged;

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto reject(const OrderAdd& msg, RejectReason reason)
    {
        OrderAddResponse omsg;

        omsg.timestamp    = Time::now();
        omsg.userTag      = msg.userTag;
        omsg.orderRef     = msg.header.msgSeqNo;
        omsg.status       = { OrderStatus::Rejected, reason };
        omsg.statusDetail = std::underlying_type_t<RejectReason>(reason);

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto reject(const OrderAdd& msg, const Config& params)
    {
        log << level::trace << ts << ' ' << here << ' ' << '[' << msg << ']' << std::endl;
        OrderAddResponse omsg;

        int reason = static_cast<int>(params["Error"]);

        omsg.timestamp    = Time::now();
        omsg.userTag      = msg.userTag;
        omsg.orderRef     = msg.header.msgSeqNo;
        omsg.status       = { OrderStatus::Rejected, static_cast<RejectReason>(reason) };
        omsg.statusDetail = static_cast<u16>(reason);

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    static auto clordID(const OrderAddExtended& msg)
    {
        return msg.header.msgSeqNo;
    }

    static Order order(const OrderAddExtended& msg)
    {
        return Order(msg.header.msgSeqNo, msg.side, msg.securityID, msg.quantity, msg.price);
    }

    static bool matches(const OrderAddExtended& msg, const Config& config)
    {
        int quantity = static_cast<int>(config["Quantity"]);
        return msg.quantity == quantity;
    }

    auto accept(const OrderAddExtended& msg, const Order& order)
    {
        OrderAddResponse omsg;

        omsg.timestamp    = Time::now();
        omsg.userTag      = msg.userTag;
        omsg.orderRef     = order.clordID();
        omsg.marketDataID = order.orderID();
        omsg.status       = OrderStatus::Acknowledged;

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto reject(const OrderAddExtended& msg, RejectReason reason)
    {
        OrderAddResponse omsg;

        omsg.timestamp    = Time::now();
        omsg.userTag      = msg.userTag;
        omsg.orderRef     = msg.header.msgSeqNo;
        omsg.status       = { OrderStatus::Rejected, reason };
        omsg.statusDetail = std::underlying_type_t<RejectReason>(reason);

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto reject(const OrderAddExtended& msg, const Config& params)
    {
        log << level::trace << ts << ' ' << here << ' ' << '[' << msg << ']' << std::endl;
        OrderAddResponse omsg;

        int reason = static_cast<int>(params["Error"]);

        omsg.timestamp    = Time::now();
        omsg.userTag      = msg.userTag;
        omsg.orderRef     = msg.header.msgSeqNo;
        omsg.status       = { OrderStatus::Rejected, static_cast<RejectReason>(reason) };
        omsg.statusDetail = static_cast<u16>(reason);

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Replace Order handling
    //-----------------------------------------------------------------------------------------------------------------
    static auto clordID(const OrderModify& msg)
    {
        return msg.orderRef;
    }

    // A modified order keeps its original order reference (spec section 5.3).
    static Order order(const OrderModify& msg, const Order& o)
    {
        Order oo(o.clordID(), o.side(), o.bookID(), msg.quantity, msg.price);
        return oo;
    }

    static bool matches(const Order& order, const Config& config)
    {
        int quantity = static_cast<int>(config["Quantity"]);
        return order.quantity() == quantity;
    }

    auto accept(const OrderModify& msg, const Order& order)
    {
        OrderModifyResponse omsg;

        omsg.timestamp  = Time::now();
        omsg.orderRef   = order.clordID();
        omsg.requestRef = msg.header.msgSeqNo;
        omsg.status     = { OrderStatus::Modified, ModifyReason::ModificationAccepted };
        omsg.userTag    = msg.userTag;

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto reject(const OrderModify& msg, RejectReason reason)
    {
        OrderModifyResponse omsg;

        omsg.timestamp    = Time::now();
        omsg.orderRef     = msg.orderRef;
        omsg.requestRef   = msg.header.msgSeqNo;
        omsg.status       = { OrderStatus::Rejected, reason };
        omsg.userTag      = msg.userTag;
        omsg.statusDetail = std::underlying_type_t<RejectReason>(reason);

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto reject(const OrderModify& msg, const Order& order, const Config& params)
    {
        log << level::trace << ts << ' ' << here << ' ' << '[' << msg << ']' << std::endl;
        OrderModifyResponse omsg;

        int reason = static_cast<int>(params["Error"]);

        omsg.timestamp    = Time::now();
        omsg.orderRef     = order.clordID();
        omsg.requestRef   = msg.header.msgSeqNo;
        omsg.status       = { OrderStatus::Rejected, static_cast<RejectReason>(reason) };
        omsg.userTag      = msg.userTag;
        omsg.statusDetail = static_cast<u16>(reason);

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    static auto clordID(const OrderModifyExtended& msg)
    {
        return msg.orderRef;
    }

    // A modified order keeps its original order reference (spec section 5.3).
    static Order order(const OrderModifyExtended& msg, const Order& o)
    {
        Order oo(o.clordID(), o.side(), o.bookID(), msg.quantity, msg.price);
        return oo;
    }

    auto accept(const OrderModifyExtended& msg, const Order& order)
    {
        OrderModifyResponse omsg;

        omsg.timestamp  = Time::now();
        omsg.orderRef   = order.clordID();
        omsg.requestRef = msg.header.msgSeqNo;
        omsg.status     = { OrderStatus::Modified, ModifyReason::ModificationAccepted };
        omsg.userTag    = msg.userTag;

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto reject(const OrderModifyExtended& msg, RejectReason reason)
    {
        OrderModifyResponse omsg;

        omsg.timestamp    = Time::now();
        omsg.orderRef     = msg.orderRef;
        omsg.requestRef   = msg.header.msgSeqNo;
        omsg.status       = { OrderStatus::Rejected, reason };
        omsg.userTag      = msg.userTag;
        omsg.statusDetail = std::underlying_type_t<RejectReason>(reason);

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto reject(const OrderModifyExtended& msg, const Order& order, const Config& params)
    {
        log << level::trace << ts << ' ' << here << ' ' << '[' << msg << ']' << std::endl;
        OrderModifyResponse omsg;

        int reason = static_cast<int>(params["Error"]);

        omsg.timestamp    = Time::now();
        omsg.orderRef     = order.clordID();
        omsg.requestRef   = msg.header.msgSeqNo;
        omsg.status       = { OrderStatus::Rejected, static_cast<RejectReason>(reason) };
        omsg.userTag      = msg.userTag;
        omsg.statusDetail = static_cast<u16>(reason);

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Cancel Order handling
    //-----------------------------------------------------------------------------------------------------------------
    static auto clordID(const OrderCancel& msg)
    {
        return msg.orderRef;
    }

    auto accept(const OrderCancel& msg, const Order& order)
    {
        OrderCancelResponse omsg;

        omsg.timestamp  = Time::now();
        omsg.orderRef   = order.clordID();
        omsg.requestRef = msg.header.msgSeqNo;
        omsg.status     = { OrderStatus::Cancelled, CancelReason::MemberRequest };
        omsg.userTag    = msg.userTag;

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto reject(const OrderCancel& msg, RejectReason reason)
    {
        OrderCancelResponse omsg;

        omsg.timestamp    = Time::now();
        omsg.orderRef     = msg.orderRef;
        omsg.requestRef   = msg.header.msgSeqNo;
        omsg.status       = { OrderStatus::Rejected, reason };
        omsg.userTag      = msg.userTag;
        omsg.statusDetail = std::underlying_type_t<RejectReason>(reason);

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto reject(const OrderCancel& msg, const Order& order, const Config& params)
    {
        log << level::trace << ts << ' ' << here << ' ' << '[' << msg << ']' << std::endl;
        OrderCancelResponse omsg;

        int reason = static_cast<int>(params["Error"]);

        omsg.timestamp    = Time::now();
        omsg.orderRef     = order.clordID();
        omsg.requestRef   = msg.header.msgSeqNo;
        omsg.status       = { OrderStatus::Rejected, static_cast<RejectReason>(reason) };
        omsg.userTag      = msg.userTag;
        omsg.statusDetail = static_cast<u16>(reason);

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Unsolicited Order cancel handling
    //-----------------------------------------------------------------------------------------------------------------
    auto cancel(const Order& order, const Config& params)
    {
        std::string reason = static_cast<std::string>(params["Reason"]);

        OrderCancelResponse omsg;

        omsg.timestamp = Time::now();
        omsg.orderRef  = order.clordID();
        omsg.status    = { OrderStatus::Cancelled, CancelReason::MemberRequest };
        // omsg.userTag    = msg.userTag;

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    auto cancel(const Order& order)
    {
        OrderCancelResponse omsg;

        omsg.timestamp = Time::now();
        omsg.orderRef  = order.clordID();
        omsg.status    = { OrderStatus::Cancelled, CancelReason::MemberRequest };
        // omsg.userTag    = msg.userTag;

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Trade handling
    //-----------------------------------------------------------------------------------------------------------------
    static bool matches(const Fill& fill, const Config& config)
    {
        auto quantity = static_cast<int>(config["Quantity"]);
        auto price    = static_cast<double>(config["Price"]);
        // TODO - handle just one param
        return fill.quantity() == quantity && fill.price() == price;
    }

    auto report(const Fill& fill, const Order& order, const Config& config)
    {
        Trade omsg;

        omsg.timestamp    = Time::now();
        omsg.orderRef     = order.clordID();
        omsg.quantity     = fill.quantity();
        omsg.price        = fill.price();
        omsg.side         = order.side();
        omsg.tradeRef     = fill.executionID();
        omsg.liqIndicator = LiquidityIndicator::RemovedLiquidity;
        omsg.securityID   = order.bookID();
        // omsg.userTag   = ;
        omsg.flags = ResponseFlags::LargeInScale;

        log << level::debug << oflow << '[' << omsg << ']' << std::endl;

        return omsg;
    }

private:
    Context::Session& m_session;
};

} // namespace EQX::BTI
#endif
