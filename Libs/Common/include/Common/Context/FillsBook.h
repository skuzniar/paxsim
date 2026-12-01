#ifndef Common_Context_FillsBook_dot_h
#define Common_Context_FillsBook_dot_h

#include "PaxSim/Core/Streamlog.h"

#include <boost/multi_index_container.hpp>
#include <boost/multi_index/mem_fun.hpp>
#include <boost/multi_index/member.hpp>
#include <boost/multi_index/ordered_index.hpp>

namespace Common::Context {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Order book. Collection of fills
//---------------------------------------------------------------------------------------------------------------------
namespace bmi = boost::multi_index;

template<typename F>
struct FillsBook
{
    using Fill = F;

    struct orderid
    {};

    using orderid_t = decltype(std::declval<Fill>().orderID());

    // Collection of fills
    bmi::multi_index_container<
        // clang-format off
        Fill,
            bmi::indexed_by <
                bmi::ordered_non_unique < bmi::tag<orderid>, bmi::const_mem_fun<Fill, orderid_t, &Fill::orderID>>
            >
        > fills;
    // clang-format on

    template<typename Config>
    explicit FillsBook(const Config& config)
    {
    }

    auto begin() const
    {
        return fills.begin();
    }
    auto begin()
    {
        return fills.begin();
    }

    auto end() const
    {
        return fills.end();
    }
    auto end()
    {
        return fills.end();
    }

    void clear()
    {
        if (auto count = fills.size(); count > 0) {
            fills.clear();
            log << level::debug << ts << " Cleared " << count << " fills." << std::endl;
        }
    }

    // Compute the total fills for the order
    [[nodiscard]] std::pair<unsigned, double> cumulative(orderid_t id) const
    {
        const auto& oidx = fills.template get<orderid>();

        unsigned qty = 0;
        double   avg = 0;

        auto range = oidx.equal_range(id);
        for (auto itr = range.first; itr != range.second; ++itr) {
            if (itr->alive()) {
                qty += itr->quantity();
                avg += itr->quantity() * itr->price();
            }
        }
        return { qty, avg > 0 ? avg / qty : 0 };
    }
};

} // namespace Common::Context
#endif
