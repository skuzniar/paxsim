#ifndef Common_Params_OrderFill_dot_h
#define Common_Params_OrderFill_dot_h

#include "PaxSim/Core/Streamlog.h"
#include "Generic.h"
#include <cstddef>

namespace Common::Params {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Order Fill scenario parameters.
//---------------------------------------------------------------------------------------------------------------------
class OrderFill : public Generic
{
public:
    explicit OrderFill(const Config& config)
    {
        init(config);
    }

    void init(const Config& config)
    {
        if (auto [present, cfg] = config("Control.Order.Fill"); present) {
            if (auto count = load(cfg); count > 0) {
                log << level::debug << ts << " Loaded " << count << " Order Fill entries." << std::endl;
            }
        }
    }

    void clear()
    {
        if (auto count = Generic::clear(); count > 0) {
            log << level::debug << ts << " Cleared " << count << " Order Fill entries." << std::endl;
        }
    }
};

} // namespace Common::Params
#endif
