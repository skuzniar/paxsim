#ifndef Common_Params_FillCancel_dot_h
#define Common_Params_FillCancel_dot_h

#include "PaxSim/Core/Streamlog.h"
#include "Generic.h"
#include <cstddef>

namespace Common::Params {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Fill Cancel scenario parameters.
//---------------------------------------------------------------------------------------------------------------------
class FillCancel : public Generic
{
public:
    explicit FillCancel(const Config& config)
    {
        init(config);
    }

    void init(const Config& config)
    {
        if (auto [present, cfg] = config("Control.Fill.Cancel"); present) {
            if (auto count = load(cfg); count > 0) {
                log << level::debug << ts << " Loaded " << count << " Fill Cancel entries." << std::endl;
            }
        }
    }

    void clear()
    {
        if (auto count = Generic::clear(); count > 0) {
            log << level::debug << ts << " Cleared " << count << " Fill Cancel entries." << std::endl;
        }
    }
};

} // namespace Common::Params
#endif
