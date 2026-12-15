#ifndef OUCH_Modules_OrderRestate_dot_h
#define OUCH_Modules_OrderRestate_dot_h

#include "PaxSim/Core/Streamlog.h"

#include "Common/Config.h"
#include "Common/Params/OrderRestate.h"

#include "OUCH/Context/OrderBook.h"

namespace OUCH::Modules {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Order restatement handling module.
//---------------------------------------------------------------------------------------------------------------------
template<typename Factory>
class OrderRestate
{
public:
    using Config = Common::Config;
    using Params = Common::Params::OrderRestate;

    using OrderBook = Context::OrderBook;

    template<typename Context>
    explicit OrderRestate(Context& context)
      : m_orderbook(context)
      , m_params(context)
      , m_factory(context)
    {
    }

    template<typename Context>
    OrderRestate(const Config&, Context& context)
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
    }

private:
    using Order = OrderBook::Order;

    template<typename Next>
    void restate(Next& next)
    {
        log << level::trace << ts << ' ' << here << std::endl;
        for (const auto& order : m_orderbook) {
            if (order.alive()) {
                for (auto itr = m_params.begin(); itr != m_params.end();) {
                    const auto& [selector, qualifier] = *itr;
                    if (selector.empty() || m_factory.matches(order, selector)) {
                        restate(order, qualifier, next);
                        itr = m_params.erase(itr);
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

    OrderBook& m_orderbook;
    Params&    m_params;
    Factory    m_factory;
};

} // namespace OUCH::Modules
#endif
