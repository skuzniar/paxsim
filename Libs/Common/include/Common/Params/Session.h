#ifndef Common_Params_Session_dot_h
#define Common_Params_Session_dot_h

#include "PaxSim/Core/Streamlog.h"
#include "Generic.h"
#include <cstddef>

namespace Common::Params {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Session Management scenario parameters.
//---------------------------------------------------------------------------------------------------------------------
class Session
{
public:
    using Config = Common::Config;

    class Login : public Generic
    {
    public:
        explicit Login(const Config& config)
        {
            init(config);
        }

        void init(const Config& config)
        {
            if (auto [present, cfg] = config("Control.Session.Reject.Login"); present) {
                if (auto count = load(cfg); count > 0) {
                    log << level::debug << ts << " Loaded " << count << " Reject Login entries." << std::endl;
                }
            }
        }

        void clear()
        {
            if (auto count = Generic::clear(); count > 0) {
                log << level::debug << ts << " Cleared " << count << " Reject Login entries." << std::endl;
            }
        }
    };

    class Shutdown : public Generic
    {
    public:
        explicit Shutdown(const Config& config)
        {
            init(config);
        }

        void init(const Config& config)
        {
            if (auto [present, cfg] = config("Control.Session.Shutdown"); present) {
                if (auto count = load(cfg); count > 0) {
                    log << level::debug << ts << " Loaded " << count << " Shutdown entries." << std::endl;
                }
            }
        }

        void clear()
        {
            if (auto count = Generic::clear(); count > 0) {
                log << level::debug << ts << " Cleared " << count << " Shutdown entries." << std::endl;
            }
        }
    };

    explicit Session(const Config& config)
      : login(config)
      , shutdown(config)
    {
    }

    void init(const Config& config)
    {
        login.init(config);
        shutdown.init(config);
    }

    void clear()
    {
        login.clear();
        shutdown.clear();
    }

    Login    login;
    Shutdown shutdown;
};

} // namespace Common::Params
#endif
