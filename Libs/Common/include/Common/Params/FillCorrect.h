#ifndef Common_Params_FillCorrect_dot_h
#define Common_Params_FillCorrect_dot_h

#include "PaxSim/Core/Streamlog.h"
#include "Generic.h"
#include <cstddef>

namespace Common::Params {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Fill Correct scenario parameters.
//---------------------------------------------------------------------------------------------------------------------
class FillCorrect : public Generic
{
public:
    explicit FillCorrect(const Config& config)
    {
        init(config);
    }

    void init(const Config& config)
    {
        if (auto [present, cfg] = config("Control.Fill.Correct"); present) {
            if (auto count = load(cfg); count > 0) {
                log << level::debug << ts << " Loaded " << count << " Fill Correct entries." << std::endl;
            }
        }
    }

    void clear()
    {
        if (auto count = Generic::clear(); count > 0) {
            log << level::debug << ts << " Cleared " << count << " Fill Correct entries." << std::endl;
        }
    }
};

} // namespace Common::Params
#endif
