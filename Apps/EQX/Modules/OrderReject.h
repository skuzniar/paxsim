#ifndef EQX_Modules_OrderReject_dot_h
#define EQX_Modules_OrderReject_dot_h

#include "PaxSim/Core/Streamlog.h"

#include "Common/Config.h"
#include "Common/Params/OrderReject.h"

#include "EQX/Context/OrderBook.h"

namespace EQX::Modules {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Order reject handling module.
//---------------------------------------------------------------------------------------------------------------------
template<typename Factory>
class OrderReject
{
    using Config = Common::Config;
    using Params = Common::Params::OrderReject;

    using Header = typename Factory::Header;

    using OrderAdd            = Factory::OrderAdd;
    using OrderAddExtended    = Factory::OrderAddExtended;
    using OrderModify         = Factory::OrderModify;
    using OrderModifyExtended = Factory::OrderModifyExtended;
    using OrderCancel         = Factory::OrderCancel;

public:
    template<typename Context>
    explicit OrderReject(Context& context)
      : m_orderbook(context)
      , m_params(context)
      , m_factory(context)
    {
    }

    template<typename Context>
    OrderReject(const Config&, Context& context)
      : m_orderbook(context)
      , m_params(context)
      , m_factory(context)
    {
    }

    template<typename Message, typename Next>
    bool put(const Message& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;
        const auto& header = reinterpret_cast<const Header&>(msg);

        if (header.msgType == OrderAdd::Type) {
            return process(reinterpret_cast<const OrderAdd&>(header), next);
        }
        if (header.msgType == OrderAddExtended::Type) {
            return process(reinterpret_cast<const OrderAddExtended&>(header), next);
        }
        if (header.msgType == OrderModify::Type) {
            return process(reinterpret_cast<const OrderModify&>(header), next);
        }
        if (header.msgType == OrderModifyExtended::Type) {
            return process(reinterpret_cast<const OrderModifyExtended&>(header), next);
        }
        if (header.msgType == OrderCancel::Type) {
            return process(reinterpret_cast<const OrderCancel&>(header), next);
        }
        return true;
    }

private:
    using clordid = Context::OrderBook::clordid;

    template<typename Next>
    bool process(const OrderAdd& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;
        for (const auto& [selector, qualifier] : m_params.enter) {
            if (selector.empty() || m_factory.matches(msg, selector)) {
                next.put(m_factory.reject(msg, qualifier));
                return false;
            }
        }
        return true;
    }

    template<typename Next>
    bool process(const OrderAddExtended& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;
        for (const auto& [selector, qualifier] : m_params.enter) {
            if (selector.empty() || m_factory.matches(msg, selector)) {
                next.put(m_factory.reject(msg, qualifier));
                return false;
            }
        }
        return true;
    }

    template<typename Next>
    bool process(const OrderModify& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;
        auto& idx = m_orderbook.orders.get<clordid>();

        if (auto itr = idx.find(Factory::clordID(msg)); itr != idx.end()) {
            for (const auto& [selector, qualifier] : m_params.replace) {
                if (selector.empty() || m_factory.matches(*itr, selector)) {
                    next.put(m_factory.reject(msg, *itr, qualifier));
                    return false;
                }
            }
        }
        return true;
    }

    template<typename Next>
    bool process(const OrderModifyExtended& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;
        auto& idx = m_orderbook.orders.get<clordid>();

        if (auto itr = idx.find(Factory::clordID(msg)); itr != idx.end()) {
            for (const auto& [selector, qualifier] : m_params.replace) {
                if (selector.empty() || m_factory.matches(*itr, selector)) {
                    next.put(m_factory.reject(msg, *itr, qualifier));
                    return false;
                }
            }
        }
        return true;
    }

    template<typename Next>
    bool process(const OrderCancel& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;
        auto& idx = m_orderbook.orders.get<clordid>();

        if (auto itr = idx.find(Factory::clordID(msg)); itr != idx.end()) {
            for (const auto& [selector, qualifier] : m_params.cancel) {
                if (selector.empty() || m_factory.matches(*itr, selector)) {
                    next.put(m_factory.reject(msg, *itr, qualifier));
                    return false;
                }
            }
        }
        return true;
    }

    Context::OrderBook& m_orderbook;
    Params&             m_params;
    Factory             m_factory;
};

} // namespace EQX::Modules
#endif
