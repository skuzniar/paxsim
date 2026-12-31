#ifndef EQX_Modules_Session_dot_h
#define EQX_Modules_Session_dot_h

#include "PaxSim/Core/Streamlog.h"

#include "EQX/Context/Session.h"

#include "Common/Config.h"

namespace EQX::Modules {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// EQX protocol Session. Validates incoming messages and handles login sequence.
//---------------------------------------------------------------------------------------------------------------------
template<typename Factory>
class Session
{
    using Config = Common::Config;
    using State  = Context::Session::State;

    using Header        = typename Factory::Header;
    using Login         = typename Factory::Login;
    using LoginResponse = typename Factory::LoginResponse;
    using LogoutRequest = typename Factory::LogoutRequest;
    using Logout        = typename Factory::Logout;

public:
    template<typename Context>
    explicit Session(Context& context)
      : m_session(context)
      , m_factory(context)
    {
        m_session.state(State::LogonWait);
    }

    template<typename Context>
    Session(const Config&, Context& context)
      : m_session(context)
      , m_factory(context)
    {
        m_session.state(State::LogonWait);
    }

    template<typename Message, typename Next>
    bool put(const Message& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        validate(msg);

        if (msg.msgType == Login::Type) {
            return process(reinterpret_cast<const Login&>(msg), next);
        }
        if (msg.msgType == LoginResponse::Type) {
            return process(reinterpret_cast<const LoginResponse&>(msg), next);
        }
        if (msg.msgType == LogoutRequest::Type) {
            return process(reinterpret_cast<const LogoutRequest&>(msg), next);
        }
        if (msg.msgType == Logout::Type) {
            return process(reinterpret_cast<const Logout&>(msg), next);
        }
        return true;
    }

private:
    void validate(const Header& msg)
    {
        log << level::trace << ts << here << std::endl;
        if (auto state = m_session.state(); state == State::LogonSent && msg.msgType != LoginResponse::Type) {
            throw std::runtime_error("Logon Accepted must be the first message.");
        }
        if (auto state = m_session.state(); state == State::LogonWait && msg.msgType != Login::Type) {
            throw std::runtime_error("Logon Request must be the first message.");
        }
    }

    template<typename Next>
    bool process(const Login& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        if (auto state = m_session.state(); state != State::LogonWait) {
            throw std::runtime_error("Unexpected Logon Request message at this time. " + to_string(m_session.state()));
        }
        if (msg.senderID != m_session.UserName) {
            throw std::runtime_error("Invalid user name. Expecting: " + m_session.UserName + ", got: " + std::string(msg.senderID));
        }
        if (msg.password != m_session.Password) {
            throw std::runtime_error("Invalid password. Expecting: " + m_session.Password + ", got: " + std::string(msg.password));
        }

        if (m_session.state() == State::LogonWait) {
            next.put(m_factory.loginAccept());
        }

        m_session.state(State::Normal);
        return false;
    }

    template<typename Next>
    bool process(const LoginResponse& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        if (auto state = m_session.state(); state != State::LogonSent) {
            throw std::runtime_error("Unexpected Logon Response message at this time. " + to_string(m_session.state()));
        }
        m_session.state(State::Normal);
        return false;
    }

    template<typename Next>
    bool process(const LogoutRequest& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        next.put(m_factory.logoutRequest());
        m_session.state(State::LogonWait);
        throw std::runtime_error("Terminating session after logout.");
    }

    template<typename Next>
    bool process(const Logout& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        // next.put(m_factory.logoutRequest());
        m_session.state(State::LogonWait);
        throw std::runtime_error("Terminating session after logout.");
    }

private:
    Context::Session& m_session;
    Factory           m_factory;
};

} // namespace EQX::Modules
#endif
