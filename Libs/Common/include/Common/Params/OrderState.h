#ifndef Common_Params_OrderState_dot_h
#define Common_Params_OrderState_dot_h

#include "PaxSim/Core/Streamlog.h"
#include "Generic.h"
#include <cstddef>

namespace Common::Params {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Order State scenario parameters.
//---------------------------------------------------------------------------------------------------------------------
class OrderState
{
public:
    using Config = Common::Config;

    class Restate : public Generic
    {
    public:
        explicit Restate(const Config& config)
        {
            init(config);
        }

        void init(const Config& config)
        {
            if (auto [present, cfg] = config("Control.Order.State.Restate"); present) {
                if (auto count = load(cfg); count > 0) {
                    log << level::debug << ts << " Loaded " << count << " Order Restate entries." << std::endl;
                }
            }
        }

        void clear()
        {
            if (auto count = Generic::clear(); count > 0) {
                log << level::debug << ts << " Cleared " << count << " Order Restate entries." << std::endl;
            }
        }
    };

    class Refresh : public Generic
    {
    public:
        explicit Refresh(const Config& config)
        {
            init(config);
        }

        void init(const Config& config)
        {
            if (auto [present, cfg] = config("Control.Order.State.Refresh"); present) {
                if (auto count = load(cfg); count > 0) {
                    log << level::debug << ts << " Loaded " << count << " Order Refresh entries." << std::endl;
                }
            }
        }

        void clear()
        {
            if (auto count = Generic::clear(); count > 0) {
                log << level::debug << ts << " Cleared " << count << " Order Refresh entries." << std::endl;
            }
        }
    };

    explicit OrderState(const Config& config)
      : restate(config)
      , refresh(config)
    {
    }

    void init(const Config& config)
    {
        restate.init(config);
        refresh.init(config);
    }

    void clear()
    {
        restate.clear();
        refresh.clear();
    }

    Restate restate;
    Refresh refresh;
};

} // namespace Common::Params
#endif
