#ifndef EQX_Modules_Writer_dot_h
#define EQX_Modules_Writer_dot_h

#include "PaxSim/Core/RWBuffer.h"
#include "PaxSim/Core/Streamlog.h"
#include "PaxSim/Core/Types.h"

#include "EQX/Context/Session.h"

#include "Common/Config.h"

namespace EQX::Modules {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// EQX protocol output handler. Outgoing messages must have been created in the output buffer.
//---------------------------------------------------------------------------------------------------------------------
template<typename Factory>
class Writer
{
public:
    using Config = Common::Config;

    template<typename Context>
    Writer(ORWBuffer& obuf, Context& context)
      : m_obuf(obuf)
      , m_session(context)
      , m_factory(context)
    {
    }

    template<typename Context>
    Writer(ORWBuffer& obuf, const Config&, Context& context)
      : m_obuf(obuf)
      , m_session(context)
      , m_factory(context)
    {
    }

    template<typename Message>
    bool put(const Message& msg)
    {
        log << level::trace << ts << here << std::endl;
        std::memcpy(m_obuf.wpos(), msg.header.data(), msg.header.size());
        m_obuf.wmove(msg.header.size());
        log << level::info << out << '[' << msg << ']' << std::endl;
        m_latest = std::chrono::steady_clock::now();
        return false;
    }

    // Send heartbeat message if no other message was sent for the heartbeat interval
    timepoint timeout(timepoint now)
    {
        log << level::trace << ts << here << std::endl;
        if (m_session.state() == Context::Session::State::Normal) {
            if (now >= m_latest + std::chrono::seconds(m_session.HBInterval)) {
                if (m_session.type() == Context::Session::Type::Client) {
                    put(m_factory.clientHeartbeat());
                } else {
                    put(m_factory.serverHeartbeat());
                }
            }
        }
        return m_latest + std::chrono::seconds(m_session.HBInterval);
    }

private:
    ORWBuffer&        m_obuf;
    Context::Session& m_session;
    Factory           m_factory;

    timepoint m_latest = std::chrono::steady_clock::now();
};

} // namespace EQX::Modules
#endif
