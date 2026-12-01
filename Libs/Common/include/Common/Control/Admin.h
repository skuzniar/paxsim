#ifndef Common_Control_Admin_dot_h
#define Common_Control_Admin_dot_h

#include "PaxSim/Core/Streamlog.h"

#include "Common/Config.h"

namespace Common::Control {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// Control Admin command processor.
//---------------------------------------------------------------------------------------------------------------------
template<typename Params, typename Books>
class Admin
{
    using Config = Common::Config;

public:
    template<typename Context>
    explicit Admin(Context& context)
      : m_params(context)
      , m_books(context)
    {
    }

    template<typename Context>
    Admin(const Config&, Context& context)
      : m_params(context)
      , m_books(context)
    {
    }

    template<typename Next>
    bool put(const char* msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;
        try {
            Config config(msg);
            if (auto [present, qualifier] = config("Control.Admin.Clear"); present) {
                clear(qualifier, next);
                return false;
            }
        } catch (const std::exception& e) {
            next.put(e.what());
            return false;
        }
        return true;
    }

private:
    template<typename Next>
    void clear(const Config& qualifier, Next& next)
    {
        if (qualifier.empty()) {
            m_params.clear();
            m_books.clear();
        } else {
            if (auto [present, on] = qualifier("Parameters"); present && static_cast<bool>(on)) {
                m_params.clear();
            }
            if (auto [present, on] = qualifier("Books"); present && static_cast<bool>(on)) {
                m_books.clear();
            }
        }
        next.put("OK");
    }

    Params& m_params;
    Books&  m_books;
};

} // namespace Common::Control
#endif
