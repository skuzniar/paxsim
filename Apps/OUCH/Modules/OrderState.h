#ifndef OUCH_Modules_OrderState_dot_h
#define OUCH_Modules_OrderState_dot_h

#include "PaxSim/Core/Streamlog.h"

#include "Common/Config.h"
#include "Common/Params/OrderState.h"

#include "OUCH/Context/OrderBook.h"

namespace OUCH::Modules {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Order refresh and restatement handling module.
//---------------------------------------------------------------------------------------------------------------------
template<typename Factory>
class OrderState
{
public:
    using Config = Common::Config;
    using Params = Common::Params::OrderState;

    using OrderBook = Context::OrderBook;

    template<typename Context>
    explicit OrderState(Context& context)
      : m_orderbook(context)
      , m_params(context)
      , m_factory(context)
    {
    }

    template<typename Context>
    OrderState(const Config&, Context& context)
      : m_orderbook(context)
      , m_params(context)
      , m_factory(context)
    {
    }

    // Examine order book and generate restatements if necessary
    template<typename Next>
    void eval(Next& next)
    {
        log << level::trace << ts << ' ' << here << std::endl;
        restate(next);
        refresh(next);
    }

private:
    using Order = OrderBook::Order;

    template<typename Next>
    void restate(Next& next)
    {
        log << level::trace << ts << ' ' << here << std::endl;
        for (const auto& order : m_orderbook) {
            if (order.alive()) {
                for (auto itr = m_params.restate.begin(); itr != m_params.restate.end();) {
                    const auto& [selector, qualifier] = *itr;
                    if (selector.empty() || m_factory.matches(order, selector)) {
                        restate(order, qualifier, next);
                        itr = m_params.restate.erase(itr);
                    } else {
                        ++itr;
                    }
                }
            }
        }
    }

    template<typename Next>
    void restate(const Order& order, const Config& cfg, Next& next)
    {
        log << level::trace << ts << ' ' << here << ' ' << cfg << std::endl;
        next.put(m_factory.restate(order, cfg));
    }

    template<typename Next>
    void refresh(Next& next)
    {
        log << level::trace << ts << ' ' << here << std::endl;
        for (const auto& order : m_orderbook) {
            if (order.alive()) {
                for (auto itr = m_params.refresh.begin(); itr != m_params.refresh.end();) {
                    const auto& [selector, qualifier] = *itr;
                    if (selector.empty() || m_factory.matches(order, selector)) {
                        refresh(order, qualifier, next);
                        itr = m_params.refresh.erase(itr);
                    } else {
                        ++itr;
                    }
                }
            }
        }
    }

    template<typename Next>
    void refresh(const Order& order, const Config& cfg, Next& next)
    {
        log << level::trace << ts << ' ' << here << ' ' << cfg << std::endl;
        next.put(m_factory.refresh(order, cfg));
    }

    OrderBook& m_orderbook;
    Params&    m_params;
    Factory    m_factory;
};

} // namespace OUCH::Modules
#endif
