#ifndef FIX_FIX42_Factory_dot_h
#define FIX_FIX42_Factory_dot_h

#include "FIX/Context/Session.h"
#include "FIX/Context/FillsBook.h"

#include "Common/Config.h"

#include "FIX/Types.h"
#include "FIX/Utils.h"

#include "PaxSim/Core/Streamlog.h"

namespace FIX::FIX42 {

using namespace PaxSim::Core;
using PaxSim::Core::log;
//---------------------------------------------------------------------------------------------------------------------
// FIX4.2 protocol message factory.
//---------------------------------------------------------------------------------------------------------------------
class Factory
{
    using Config = Common::Config;

public:
    template<typename Context>
    explicit Factory(Context& context)
      : m_session(context)
      , m_fillsbook(context)
    {
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Message arrival.
    //-----------------------------------------------------------------------------------------------------------------
    static std::pair<bool, const FIX::IMessage> message(const char* buff, std::size_t size)
    {
        FIX::IMessage imsg(buff, size);
        return { imsg.is_complete() && imsg.is_valid(), imsg };
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Heartbeat and login sequence handling
    //-----------------------------------------------------------------------------------------------------------------
    OMessage heartbeat(const std::string& testreqid = "")
    {
        auto omsg = make(msg_type::Heartbeat);
        if (!testreqid.empty()) {
            omsg.push_back_string(tag::TestReqID, testreqid);
        }
        omsg.commit();

        return omsg;
    }

    struct Logon : public IMessage
    {
        static auto type()
        {
            return msg_type::Logon;
        }
    };

    struct Logout : public IMessage
    {
        static auto type()
        {
            return msg_type::Logout;
        }
    };

    struct ResendRequest : public IMessage
    {
        static auto type()
        {
            return msg_type::ResendRequest;
        }
    };

    auto logon()
    {
        auto omsg = make(msg_type::Logon);

        omsg.push_back_int(tag::HeartBtInt, m_session.hbInterval());
        omsg.push_back_int(tag::EncryptMethod, 0);
        return omsg.commit();
    }

    auto logout(const std::string& text = "")
    {
        auto omsg = make(msg_type::Logout);

        if (!text.empty()) {
            omsg.push_back_string(tag::Text, text);
        }
        return omsg.commit();
    }

    auto gapfill()
    {
        auto omsg = make(msg_type::SequenceReset);

        omsg.push_back_char(tag::GapFillFlag, 'Y');
        omsg.push_back_int(tag::NewSeqNo, m_session.iSequence());
        return omsg.commit();
    }

    auto reset()
    {
        auto omsg = make(msg_type::SequenceReset);

        omsg.push_back_char(tag::GapFillFlag, 'N');
        omsg.push_back_int(tag::NewSeqNo, m_session.iSequence());
        return omsg.commit();
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Logon Request handling
    //-----------------------------------------------------------------------------------------------------------------
    static bool matches(const Logon& msg, const Config& config)
    {
        return true;
    }

    auto reject(const Logon& msg, const Config& params)
    {
        log << level::trace << ts << ' ' << here << ' ' << '[' << msg << ']' << std::endl;

        auto omsg = make(msg_type::Reject);

        auto reason = static_cast<std::string>(params["Reason"]);

        omsg.push_back_string(tag::RefSeqNum, msg[tag::MsgSeqNum]);
        omsg.push_back_string(tag::Text, reason);

        log << level::debug << ctlmark << '[' << omsg << ']' << std::endl;
        return omsg.commit();
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Enter Order handling
    //-----------------------------------------------------------------------------------------------------------------
    struct NewOrderSingle : public IMessage
    {
        static auto type()
        {
            return msg_type::NewOrderSingle;
        }
    };

    static auto clordID(const NewOrderSingle& msg)
    {
        return Order::ID(msg[tag::ClOrdID]);
    }

    static Order order(const NewOrderSingle& msg)
    {
        return Order(std::string(msg[tag::ClOrdID]),
                     std::string(msg[tag::Symbol]),
                     Order::template enum_cast<Order::Side>(msg[tag::Side]),
                     Order::template enum_cast<Order::Type>(msg[tag::OrdType]),
                     to_int<int>(msg[tag::OrderQty]),
                     to_float<double>(msg[tag::Price]));
    }

    static bool matches(const NewOrderSingle& msg, const Config& config)
    {
        int quantity = static_cast<int>(config["Quantity"]);
        return to_int<int>(msg[tag::OrderQty]) == quantity;
    }

    OMessage accept(const NewOrderSingle&, const Order& o)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::ExecutionReport);

        omsg.push_back_string(tag::ClOrdID, o.clordID());
        omsg.push_back_string(tag::Symbol, o.symbol());
        omsg.push_back_char(tag::Side, std::underlying_type_t<Order::Side>(o.side()));
        omsg.push_back_string(tag::OrderID, o.orderID());
        omsg.push_back_string(tag::ExecID, Order::anExecutionID());
        omsg.push_back_char(tag::ExecType, '0');
        omsg.push_back_char(tag::ExecTransType, '0');
        omsg.push_back_int(tag::OrderQty, o.quantity());
        omsg.push_back_decimal(tag::Price, split(o.price()));

        set_fills(omsg, o);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(o.status()));

        return omsg.commit();
    }

    OMessage reject(const NewOrderSingle& msg, int reason, std::string& text)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::ExecutionReport);

        omsg.push_back_string(tag::ClOrdID, msg[tag::ClOrdID]);
        omsg.push_back_string(tag::Symbol, msg[tag::Symbol]);
        omsg.push_back_string(tag::Side, msg[tag::Side]);
        omsg.push_back_string(tag::OrderID, Order::anOrderID());
        omsg.push_back_string(tag::ExecID, Order::anExecutionID());
        omsg.push_back_char(tag::ExecType, '8');
        omsg.push_back_char(tag::ExecTransType, '0');
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(Order::Status::Rejected));
        omsg.push_back_int(tag::OrderQty, 0);
        omsg.push_back_int(tag::LeavesQty, 0);
        omsg.push_back_int(tag::CumQty, 0);
        omsg.push_back_decimal(tag::Price, split(to_float(msg[tag::Price])));
        omsg.push_back_decimal(tag::AvgPx, split(0));
        omsg.push_back_int(tag::OrdRejReason, reason);
        omsg.push_back_string(tag::Text, text);

        return omsg.commit();
    }

    OMessage reject(const NewOrderSingle& msg, const Config& params)
    {
        auto omsg = make(msg_type::ExecutionReport);

        int         reason = static_cast<int>(params["Reason"]);
        std::string text   = static_cast<std::string>(params["Text"]);

        omsg.push_back_string(tag::ClOrdID, msg[tag::ClOrdID]);
        omsg.push_back_string(tag::Symbol, msg[tag::Symbol]);
        omsg.push_back_string(tag::Side, msg[tag::Side]);
        omsg.push_back_string(tag::OrderID, Order::anOrderID());
        omsg.push_back_string(tag::ExecID, Order::anExecutionID());
        omsg.push_back_char(tag::ExecType, '8');
        omsg.push_back_char(tag::ExecTransType, '0');
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(Order::Status::Rejected));
        omsg.push_back_int(tag::OrderQty, 0);
        omsg.push_back_int(tag::LeavesQty, 0);
        omsg.push_back_int(tag::CumQty, 0);
        omsg.push_back_string(tag::Price, msg[tag::Price]);
        omsg.push_back_decimal(tag::AvgPx, split(0));
        omsg.push_back_int(tag::OrdRejReason, reason);
        omsg.push_back_string(tag::Text, text);

        return omsg.commit();
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Replace Order handling
    //-----------------------------------------------------------------------------------------------------------------
    struct OrderCancelReplaceRequest : public IMessage
    {
        static auto type()
        {
            return msg_type::OrderCancelReplaceRequest;
        }
    };

    static auto clordID(const OrderCancelReplaceRequest& msg)
    {
        return Order::ID(msg[tag::OrigClOrdID]);
    }

    static Order order(const OrderCancelReplaceRequest& msg, const Order& o)
    {
        Order order(
            std::string(msg[tag::ClOrdID]), o.symbol(), o.side(), o.type(), to_int(msg[tag::OrderQty], o.quantity()), to_float(msg[tag::Price], o.price()));
        order.status(Order::Status::Replaced);
        return order;
    }

    static bool matches(const Order& order, const Config& config)
    {
        int quantity = static_cast<int>(config["Quantity"]);
        return order.quantity() == quantity;
    }

    OMessage accept(const OrderCancelReplaceRequest& msg, const Order& o)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::ExecutionReport);

        omsg.push_back_string(tag::ClOrdID, o.clordID());
        omsg.push_back_string(tag::OrigClOrdID, msg[tag::OrigClOrdID]);
        omsg.push_back_string(tag::Symbol, o.symbol());
        omsg.push_back_char(tag::Side, std::underlying_type_t<Order::Side>(o.side()));
        omsg.push_back_string(tag::OrderID, o.orderID());
        omsg.push_back_string(tag::ExecID, Order::anExecutionID());
        omsg.push_back_char(tag::ExecType, '5');
        omsg.push_back_char(tag::ExecTransType, '0');
        omsg.push_back_int(tag::OrderQty, o.quantity());
        omsg.push_back_decimal(tag::Price, split(o.price()));

        set_fills(omsg, o);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(o.status()));

        return omsg.commit();
    }

    OMessage reject(const OrderCancelReplaceRequest& msg, int reason, std::string& text)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::OrderCancelReject);

        omsg.push_back_string(tag::OrderID, "NONE");
        omsg.push_back_string(tag::ClOrdID, msg[tag::ClOrdID]);
        omsg.push_back_string(tag::OrigClOrdID, msg[tag::OrigClOrdID]);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(Order::Status::Rejected));
        omsg.push_back_char(tag::CxlRejResponseTo, 'G');
        omsg.push_back_int(tag::CxlRejReason, reason);
        omsg.push_back_string(tag::Text, text);

        return omsg.commit();
    }

    OMessage reject(const OrderCancelReplaceRequest& msg, const Order& o, int reason, std::string& text)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::OrderCancelReject);

        omsg.push_back_string(tag::OrderID, "NONE");
        omsg.push_back_string(tag::ClOrdID, msg[tag::ClOrdID]);
        omsg.push_back_string(tag::OrigClOrdID, msg[tag::OrigClOrdID]);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(o.status()));
        omsg.push_back_char(tag::CxlRejResponseTo, 'G');
        omsg.push_back_int(tag::CxlRejReason, reason);
        omsg.push_back_string(tag::Text, text);

        return omsg.commit();
    }

    OMessage reject(const OrderCancelReplaceRequest& msg, const Order& order, const Config& params)
    {
        auto omsg = make(msg_type::OrderCancelReject);

        int         reason = static_cast<int>(params["Reason"]);
        std::string text   = static_cast<std::string>(params["Text"]);

        omsg.push_back_string(tag::OrderID, "NONE");
        omsg.push_back_string(tag::ClOrdID, msg[tag::ClOrdID]);
        omsg.push_back_string(tag::OrigClOrdID, msg[tag::OrigClOrdID]);
        omsg.push_back_char(tag::OrdStatus, '8');
        omsg.push_back_char(tag::CxlRejResponseTo, 'G');
        omsg.push_back_int(tag::CxlRejReason, reason);
        omsg.push_back_string(tag::Text, text);

        return omsg.commit();
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Cancel Order handling
    //-----------------------------------------------------------------------------------------------------------------
    struct OrderCancelRequest : public IMessage
    {
        static auto type()
        {
            return msg_type::OrderCancelRequest;
        }
    };

    static auto clordID(const OrderCancelRequest& msg)
    {
        return Order::ID(msg[tag::OrigClOrdID]);
    }

    OMessage accept(const OrderCancelRequest& msg, const Order& o)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::ExecutionReport);

        omsg.push_back_string(tag::ClOrdID, msg[tag::ClOrdID]);
        omsg.push_back_string(tag::OrigClOrdID, msg[tag::OrigClOrdID]);
        omsg.push_back_string(tag::Symbol, o.symbol());
        omsg.push_back_char(tag::Side, std::underlying_type_t<Order::Side>(o.side()));
        omsg.push_back_string(tag::OrderID, o.orderID());
        omsg.push_back_string(tag::ExecID, Order::anExecutionID());
        omsg.push_back_char(tag::ExecType, '4');
        omsg.push_back_char(tag::ExecTransType, '0');
        omsg.push_back_int(tag::OrderQty, o.quantity());
        omsg.push_back_decimal(tag::Price, split(o.price()));

        set_fills(omsg, o);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(o.status()));

        return omsg.commit();
    }

    OMessage reject(const OrderCancelRequest& msg, int reason, std::string& text)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::OrderCancelReject);

        omsg.push_back_string(tag::ClOrdID, msg[tag::ClOrdID]);
        omsg.push_back_string(tag::OrigClOrdID, msg[tag::OrigClOrdID]);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(Order::Status::Rejected));
        omsg.push_back_char(tag::CxlRejResponseTo, 'F');
        omsg.push_back_int(tag::CxlRejReason, reason);
        omsg.push_back_string(tag::Text, text);

        return omsg.commit();
    }

    OMessage reject(const OrderCancelRequest& msg, const Order& o, int reason, std::string& text)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::OrderCancelReject);

        omsg.push_back_string(tag::ClOrdID, msg[tag::ClOrdID]);
        omsg.push_back_string(tag::OrigClOrdID, msg[tag::OrigClOrdID]);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(o.status()));
        omsg.push_back_char(tag::CxlRejResponseTo, 'F');
        omsg.push_back_int(tag::CxlRejReason, reason);
        omsg.push_back_string(tag::Text, text);

        return omsg.commit();
    }

    OMessage reject(const OrderCancelRequest& msg, const Order& order, const Config& params)
    {
        auto omsg = make(msg_type::OrderCancelReject);

        int         reason = static_cast<int>(params["Reason"]);
        std::string text   = static_cast<std::string>(params["Text"]);

        omsg.push_back_string(tag::ClOrdID, msg[tag::ClOrdID]);
        omsg.push_back_string(tag::OrigClOrdID, msg[tag::OrigClOrdID]);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(order.status()));
        omsg.push_back_char(tag::CxlRejResponseTo, 'F');
        omsg.push_back_int(tag::CxlRejReason, reason);
        omsg.push_back_string(tag::Text, text);

        return omsg.commit();
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Unsolicited Order cancel handling
    //-----------------------------------------------------------------------------------------------------------------
    OMessage cancel(const Order& o, const std::string& text)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::ExecutionReport);

        omsg.push_back_string(tag::ClOrdID, o.clordID());
        omsg.push_back_string(tag::Symbol, o.symbol());
        omsg.push_back_char(tag::Side, std::underlying_type_t<Order::Side>(o.side()));
        omsg.push_back_string(tag::OrderID, o.orderID());
        omsg.push_back_char(tag::ExecType, '4');
        omsg.push_back_char(tag::ExecTransType, '0');
        omsg.push_back_int(tag::OrderQty, o.quantity());
        omsg.push_back_decimal(tag::Price, split(o.price()));
        omsg.push_back_int(tag::OrdRejReason, 88);
        omsg.push_back_string(tag::Text, text);

        set_fills(omsg, o);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(o.status()));

        return omsg.commit();
    }

    OMessage cancel(const Order& o, const Config& params)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::ExecutionReport);

        int         reason = static_cast<int>(params["Reason"]);
        std::string text   = static_cast<std::string>(params["Text"]);

        omsg.push_back_string(tag::ClOrdID, o.clordID());
        omsg.push_back_string(tag::Symbol, o.symbol());
        omsg.push_back_char(tag::Side, std::underlying_type_t<Order::Side>(o.side()));
        omsg.push_back_string(tag::OrderID, o.orderID());
        omsg.push_back_char(tag::ExecType, '4');
        omsg.push_back_char(tag::ExecTransType, '0');
        omsg.push_back_int(tag::OrderQty, o.quantity());
        omsg.push_back_decimal(tag::Price, split(o.price()));
        omsg.push_back_int(tag::OrdRejReason, reason);
        omsg.push_back_string(tag::Text, text);

        set_fills(omsg, o);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(o.status()));

        return omsg.commit();
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Trade and trade cancel handling
    //-----------------------------------------------------------------------------------------------------------------
    static bool matches(const Fill& fill, const Config& config)
    {
        auto quantity = static_cast<int>(config["Quantity"]);
        auto price    = static_cast<double>(config["Price"]);
        // TODO - handle just one param
        return fill.quantity() == quantity && fill.price() == price;
    }

    OMessage report(const Fill& fill, const Order& o, const Config& cfg)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::ExecutionReport);

        omsg.push_back_string(tag::ClOrdID, o.clordID());
        omsg.push_back_string(tag::Symbol, o.symbol());
        omsg.push_back_char(tag::Side, std::underlying_type_t<Order::Side>(o.side()));
        omsg.push_back_string(tag::OrderID, o.orderID());
        omsg.push_back_string(tag::ExecID, fill.executionID());
        omsg.push_back_char(tag::ExecTransType, '0');
        omsg.push_back_int(tag::OrderQty, o.quantity());
        omsg.push_back_decimal(tag::Price, split(o.price()));
        omsg.push_back_int(tag::LastQty, fill.quantity());
        omsg.push_back_decimal(tag::LastPx, split(fill.price()));

        set_fills(omsg, o);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(o.status()));
        omsg.push_back_char(tag::ExecType, o.status() == Order::Status::Filled ? '2' : '1');

        return omsg.commit();
    }

    OMessage cancel(const Fill& fill, const Order& o, const Config& params)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::ExecutionReport);

        omsg.push_back_string(tag::ClOrdID, o.clordID());
        omsg.push_back_string(tag::Symbol, o.symbol());
        omsg.push_back_char(tag::Side, std::underlying_type_t<Order::Side>(o.side()));
        omsg.push_back_string(tag::OrderID, o.orderID());
        omsg.push_back_char(tag::ExecType, '5');
        omsg.push_back_char(tag::ExecTransType, '1');
        omsg.push_back_int(tag::OrderQty, o.quantity());
        omsg.push_back_decimal(tag::Price, split(o.price()));
        omsg.push_back_int(tag::LastQty, 0);
        omsg.push_back_decimal(tag::LastPx, split(0));

        set_fills(omsg, o);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(o.status()));

        return omsg.commit();
    }

    OMessage correct(const Fill& fill, const Order& o, const Config& params)
    {
        log << level::trace << oflow << here << std::endl;
        auto omsg = make(msg_type::ExecutionReport);

        omsg.push_back_string(tag::ClOrdID, o.clordID());
        omsg.push_back_string(tag::Symbol, o.symbol());
        omsg.push_back_char(tag::Side, std::underlying_type_t<Order::Side>(o.side()));
        omsg.push_back_string(tag::OrderID, o.orderID());
        omsg.push_back_char(tag::ExecType, '5');
        omsg.push_back_char(tag::ExecTransType, '1');
        omsg.push_back_int(tag::OrderQty, o.quantity());
        omsg.push_back_decimal(tag::Price, split(o.price()));
        omsg.push_back_int(tag::LastQty, fill.quantity());
        omsg.push_back_decimal(tag::LastPx, split(fill.price()));

        set_fills(omsg, o);
        omsg.push_back_char(tag::OrdStatus, std::underlying_type_t<Order::Status>(o.status()));

        return omsg.commit();
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Client application support
    //-----------------------------------------------------------------------------------------------------------------
    OMessage enterOrder()
    {
        auto omsg = make(msg_type::NewOrderSingle);

        omsg.push_back_string(tag::ClOrdID, Order::anOrderID());
        omsg.push_back_string(tag::Symbol, "IBM");
        omsg.push_back_char(tag::Side, std::underlying_type_t<Order::Side>(Order::Side::Buy));
        omsg.push_back_char(tag::OrdType, std::underlying_type_t<Order::Type>(Order::Type::Limit));
        omsg.push_back_int(tag::OrderQty, 100);
        omsg.push_back_decimal(tag::Price, split(100.8));

        return omsg.commit();
    }

private:
    OMessage make(const char* msgtype)
    {
        OMessage omsg(m_buff.data(), m_buff.size(), m_session.beginString());

        omsg.push_back_string(tag::MsgType, msgtype);
        omsg.push_back_string(tag::SenderCompID, m_session.senderCompID());
        omsg.push_back_string(tag::TargetCompID, m_session.targetCompID());
        omsg.push_back_int(tag::MsgSeqNum, m_session.oSequenceAdvance());
        omsg.push_back_timestamp(tag::SendingTime, std::chrono::system_clock::now());

        return omsg;
    }

    template<typename Message>
    void set_fills(Message& msg, const Order& o)
    {
        auto [cumqty, avgprx] = m_fillsbook.cumulative(o.orderID());

        if (cumqty > 0 && o.status() != Order::Status::Canceled) {
            o.setStatus(cumqty == o.quantity() ? Order::Status::Filled : Order::Status::PartiallyFilled);
        }

        msg.push_back_int(tag::LeavesQty, o.quantity() - cumqty);
        msg.push_back_int(tag::CumQty, cumqty);
        msg.push_back_decimal(tag::AvgPx, split(avgprx));
    }

    Context::Session&      m_session;
    Context::FillsBook&    m_fillsbook;
    std::array<char, 1024> m_buff;
};

} // namespace FIX::FIX42
#endif
