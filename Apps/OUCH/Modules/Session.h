#ifndef OUCH_Modules_Session_dot_h
#define OUCH_Modules_Session_dot_h

#include "PaxSim/Core/Streamlog.h"

#include "Common/Params/Session.h"

#include "OUCH/Context/Session.h"

#include "Common/Config.h"

namespace OUCH::Modules {

using namespace PaxSim::Core;
using PaxSim::Core::log;

//---------------------------------------------------------------------------------------------------------------------
// OUCH protocol Session. Validates incoming messages and handles login sequence.
//---------------------------------------------------------------------------------------------------------------------
template<typename Factory>
class Session
{
    using Config = Common::Config;
    using Params = Common::Params::Session;

    using State = Context::Session::State;

    using PacketHeader         = typename Factory::PacketHeader;
    using SequencedData        = typename Factory::SequencedData;
    using UnsequencedData      = typename Factory::UnsequencedData;
    using LoginRequest         = typename Factory::LoginRequest;
    using LogoutRequest        = typename Factory::LogoutRequest;
    using LoginAccepted        = typename Factory::LoginAccepted;
    using AccountQuery         = typename Factory::AccountQuery;
    using AccountQueryResponse = typename Factory::AccountQueryResponse;

public:
    template<typename Context>
    explicit Session(Context& context)
      : m_session(context)
      , m_params(context)
      , m_factory(context)
    {
        m_session.state(State::LogonWait);
    }

    template<typename Context>
    Session(const Config&, Context& context)
      : m_session(context)
      , m_params(context)
      , m_factory(context)
    {
        m_session.state(State::LogonWait);
    }

    template<typename Message, typename Next>
    bool put(const Message& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        validate(msg);

        if (msg.type == LoginRequest::Type) {
            return process(reinterpret_cast<const LoginRequest&>(msg), next);
        }
        if (msg.type == LoginAccepted::Type) {
            return process(reinterpret_cast<const LoginAccepted&>(msg), next);
        }
        if (msg.type == LogoutRequest::Type) {
            return process(reinterpret_cast<const LogoutRequest&>(msg), next);
        }
        if (msg.type == UnsequencedData::Type) {
            const auto& header = reinterpret_cast<const UnsequencedData&>(msg);
            if (header.type == AccountQuery::Type) {
                return process(reinterpret_cast<const AccountQuery&>(msg), next);
            }
        }
        if (msg.type == SequencedData::Type) {
            const auto& header = reinterpret_cast<const SequencedData&>(msg);
            if (header.type == AccountQueryResponse::Type) {
                return process(reinterpret_cast<const AccountQueryResponse&>(msg), next);
            }
        }
        return true;
    }

    // Terminate session if necessary
    template<typename Next>
    void eval(Next& next)
    {
        log << level::trace << ts << here << std::endl;
        shutdown(next);
        terminate(next);
    }

private:
    void validate(const PacketHeader& msg)
    {
        log << level::trace << ts << here << std::endl;
        if (auto state = m_session.state(); state == State::LogonSent && msg.type != LoginAccepted::Type) {
            throw std::runtime_error("Logon Accepted must be the first message.");
        }
        if (auto state = m_session.state(); state == State::LogonWait && msg.type != LoginRequest::Type) {
            throw std::runtime_error("Logon Request must be the first message.");
        }
    }

    template<typename Next>
    bool process(const LoginRequest& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        if (auto state = m_session.state(); state != State::LogonWait) {
            throw std::runtime_error("Unexpected Logon Request message at this time. " + to_string(m_session.state()));
        }
        if (msg.userName != m_session.UserName) {
            throw std::runtime_error("Invalid user name. Expecting: " + m_session.UserName + ", got: " + std::string(msg.userName));
        }
        if (msg.password != m_session.Password) {
            throw std::runtime_error("Invalid password. Expecting: " + m_session.Password + ", got: " + std::string(msg.password));
        }

        if (m_session.state() == State::LogonWait) {
            for (const auto& [selector, qualifier] : m_params.login) {
                if (selector.empty() || m_factory.matches(msg, selector)) {
                    next.put(m_factory.reject(msg, qualifier));
                    return false;
                }
            }
            next.put(m_factory.loginAccept());
        }

        m_session.state(State::Normal);
        return false;
    }

    template<typename Next>
    bool process(const LoginAccepted& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        if (auto state = m_session.state(); state != State::LogonSent) {
            throw std::runtime_error("Unexpected Logon Accepted message at this time. " + to_string(m_session.state()));
        }
        next.put(m_factory.accountQuery());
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
    bool process(const AccountQuery& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        next.put(m_factory.accountQueryResponse());
        return false;
    }

    template<typename Next>
    bool process(const AccountQueryResponse& msg, Next& next)
    {
        log << level::trace << ts << here << std::endl;

        m_session.oSequence(msg.nextUserRefNum);

        return false;
    }

    template<typename Next>
    void shutdown(Next& next)
    {
        if (m_session.state() == State::Normal) {
            log << level::debug << ts << here << std::endl;
            for (const auto& [_, qualifier] : m_params.shutdown) {
                shutdown(qualifier, next);
            }
        }
    }

    template<typename Next>
    void shutdown(const Config& config, Next& next)
    {
        log << level::debug << ts << here << std::endl;
        if (auto [present, reason] = config("Reason"); present) {
            throw std::runtime_error("Shutting down with reason: " + static_cast<std::string>(reason));
        }
        throw std::runtime_error("Shutting down.");
    }

    template<typename Next>
    void terminate(Next& next)
    {
        if (m_session.state() == State::Normal) {
            log << level::debug << ts << here << std::endl;
            for (const auto& [_, qualifier] : m_params.terminate) {
                terminate(qualifier, next);
            }
        }
    }

    template<typename Next>
    void terminate(const Config& config, Next& next)
    {
        log << level::debug << ts << here << std::endl;
        // TODO - graceful shutdown
        if (auto [present, reason] = config("Reason"); present) {
            throw std::runtime_error("Terminating with reason: " + static_cast<std::string>(reason));
        }
        throw std::runtime_error("Terminating terminate.");
    }

private:
    Context::Session& m_session;
    Params&           m_params;
    Factory           m_factory;
};

} // namespace OUCH::Modules
#endif
