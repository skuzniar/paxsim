#ifndef Common_Params_Generic_dot_h
#define Common_Params_Generic_dot_h

#include "Common/Config.h"

#include <list>
#include <cstddef>

namespace Common::Params {

//---------------------------------------------------------------------------------------------------------------------
// Generic control parameters.
//---------------------------------------------------------------------------------------------------------------------
class Generic
{
public:
    using Config = Common::Config;

    using Selector  = Common::Config;
    using Qualifier = Common::Config;

    Generic() = default;

    auto begin() const
    {
        return parameters.begin();
    }
    auto begin()
    {
        return parameters.begin();
    }

    auto end() const
    {
        return parameters.end();
    }
    auto end()
    {
        return parameters.end();
    }

    std::size_t clear()
    {
        auto count = parameters.size();
        parameters.clear();
        return count;
    }

    using iterator = std::list<std::pair<Selector, Qualifier>>::iterator;

    iterator erase(iterator iter)
    {
        return parameters.erase(iter);
    }

protected:
    std::size_t load(const Config& config)
    {
        std::size_t bcount = parameters.size();
        for (const auto& entry : config) {
            parameters.emplace_back(entry["Selector"], entry["Qualifier"]);
        }
        return parameters.size() - bcount;
    }

    std::list<std::pair<Selector, Qualifier>> parameters;
};

} // namespace Common::Params
#endif
