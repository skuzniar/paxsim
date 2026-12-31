#ifndef EQX_Modules_OrderFlow_dot_h
#define EQX_Modules_OrderFlow_dot_h

#include "PaxSim/Core/Streamlog.h"

#include "Common/Config.h"

#include "EQX/Context/Session.h"
#include "EQX/Context/OrderBook.h"

#include <stdexcept>
#include <string>

namespace EQX::Modules {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// EQX BTI order handling module. Accepts Order Add, Order Modify and Order Cancel messages and maintains the order
// book. Orders are identified by the MsgSeqNo of their Order Add message (BTI spec section 5.3).
//---------------------------------------------------------------------------------------------------------------------
template<typename Factory>
class OrderFlow
{
    using Config = Common::Config;

    using Header       = typename Factory::Header;
    using OrderAdd     = typename Factory::OrderAdd;
    using OrderModify  = typename Factory::OrderModify;
    using OrderCancel  = typename Factory::OrderCancel;
    using RejectReason = typename Factory::RejectReason;

public:
    template<typename Context>
    explicit OrderFlow(Context& context)
      : m_session(context)
      , m_orderbook(context)
      , m_factory(context)
    {
    }

    template<typename Context>
    OrderFlow(const Config&, Context& context)
      : m_session(context)
      , m_orderbook(context)
      , m_factory(context)
    {
    }

    template<typename Message, typename Next>
    bool put(const Message& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        const Header& header = msg;

        if (header.msgType == OrderAdd::Type) {
            return process(reinterpret_cast<const OrderAdd&>(header), next);
        }
        if (header.msgType == OrderModify::Type) {
            return process(reinterpret_cast<const OrderModify&>(header), next);
        }
        if (header.msgType == OrderCancel::Type) {
            return process(reinterpret_cast<const OrderCancel&>(header), next);
        }
        return true;
    }

private:
    // Business messages must carry increasing sequence numbers. A sequence number lower than or equal to one already
    // seen terminates the session (BTI spec section 5.2).
    void sequence(const Header& header)
    {
        if (header.msgSeqNo < static_cast<uint64_t>(m_session.iSequence())) {
            throw std::runtime_error("Sequence number error. Expecting at least: " + std::to_string(m_session.iSequence()) +
                                     ", got: " + std::to_string(header.msgSeqNo));
        }
        m_session.iSequence(static_cast<int>(header.msgSeqNo + 1));
    }

    template<typename Next>
    bool process(const OrderAdd& msg, Next& next)
    {
        log << level::debug << iflow << '[' << msg << ']' << std::endl;

        sequence(msg.header);

        auto o = m_factory.order(msg);
        if (m_orderbook.orders.insert(o).second) {
            return next.put(m_factory.accept(msg, o));
        }
        log << level::error << ts << here << ' ' << "Unable to enter order with order reference: " << Factory::clordID(msg) << std::endl;
        return next.put(m_factory.reject(msg, RejectReason::Duplicate));
    }

    template<typename Next>
    bool process(const OrderModify& msg, Next& next)
    {
        log << level::debug << iflow << '[' << msg << ']' << std::endl;

        sequence(msg.header);

        auto& idx = m_orderbook.orders.template get<Context::OrderBook::clordid>();

        auto itr = idx.find(Factory::clordID(msg));
        if (itr == idx.end()) {
            log << level::error << ts << here << ' ' << "Unknown order reference: " << Factory::clordID(msg) << std::endl;
            return next.put(m_factory.reject(msg, RejectReason::OrderNotFound));
        }

        auto o = m_factory.order(msg, *itr);
        o.status(Order::Status::Replaced);
        idx.erase(itr);
        if (m_orderbook.orders.insert(o).second) {
            return next.put(m_factory.accept(msg, o));
        }
        log << level::error << ts << here << ' ' << "Unable to modify order with order reference: " << Factory::clordID(msg) << std::endl;
        return next.put(m_factory.reject(msg, RejectReason::TechnicalReject));
    }

    template<typename Next>
    bool process(const OrderCancel& msg, Next& next)
    {
        log << level::debug << iflow << '[' << msg << ']' << std::endl;

        sequence(msg.header);

        auto& idx = m_orderbook.orders.template get<Context::OrderBook::clordid>();

        auto itr = idx.find(Factory::clordID(msg));
        if (itr == idx.end()) {
            log << level::error << ts << here << ' ' << "Unknown order reference: " << Factory::clordID(msg) << std::endl;
            return next.put(m_factory.reject(msg, RejectReason::OrderNotFound));
        }

        itr->status(Order::Status::Canceled);
        auto ret = next.put(m_factory.accept(msg, *itr));
        idx.erase(itr);

        return ret;
    }

    Context::Session&   m_session;
    Context::OrderBook& m_orderbook;
    Factory             m_factory;
};

} // namespace EQX::Modules
#endif
