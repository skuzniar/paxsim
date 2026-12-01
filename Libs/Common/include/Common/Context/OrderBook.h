#ifndef Common_Context_OrderBook_dot_h
#define Common_Context_OrderBook_dot_h

#include "PaxSim/Core/Streamlog.h"

#include <boost/multi_index_container.hpp>
#include <boost/multi_index/mem_fun.hpp>
#include <boost/multi_index/member.hpp>
#include <boost/multi_index/ordered_index.hpp>

namespace Common::Context {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Order book. Collection of orders
//---------------------------------------------------------------------------------------------------------------------
namespace bmi = boost::multi_index;

template<typename O>
struct OrderBook
{
    using Order = O;

    struct orderid
    {};
    struct clordid
    {};

    using orderid_t = decltype(std::declval<Order>().orderID());
    using clordid_t = decltype(std::declval<Order>().clordID());

    using Container = bmi::multi_index_container<
        // clang-format off
        Order,
            bmi::indexed_by <
                bmi::ordered_unique     < bmi::tag<orderid>, bmi::const_mem_fun<Order, orderid_t, &Order::orderID>>,
                bmi::ordered_unique     < bmi::tag<clordid>, bmi::const_mem_fun<Order, clordid_t, &Order::clordID>>
            >
        >;
    // clang-format on

    Container orders;

    // Get the type of the index tagged with 'my_tag'
    using ByOrderID_t = typename Container::template index<orderid>::type;
    using ByClOrdID_t = typename Container::template index<clordid>::type;

    ByOrderID_t& ByOrderID = orders.template get<orderid>();
    ByClOrdID_t& ByClOrdID = orders.template get<clordid>();

    template<typename Config>
    explicit OrderBook(const Config& config)
    {
    }

    auto begin() const
    {
        return orders.begin();
    }
    auto begin()
    {
        return orders.begin();
    }

    auto end() const
    {
        return orders.end();
    }
    auto end()
    {
        return orders.end();
    }

    void clear()
    {
        if (auto count = orders.size(); count > 0) {
            orders.clear();
            log << level::debug << ts << " Cleared " << count << " orders." << std::endl;
        }
    }
};

} // namespace Common::Context
#endif
