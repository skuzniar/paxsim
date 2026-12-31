#include "PaxSim/Core/IOContext.h"
#include "PaxSim/Core/Acceptor.h"
#include "PaxSim/Core/Pipeline.h"
#include "PaxSim/Core/Flareout.h"

#include "Context/Session.h"
#include "Context/OrderBook.h"
#include "Context/FillsBook.h"

#include "Modules/Parser.h"
#include "Modules/Session.h"
#include "Modules/OrderFlow.h"
#include "Modules/OrderReject.h"
#include "Modules/OrderFill.h"
#include "Modules/OrderCancel.h"
#include "Modules/OrderCancelOnDisconnect.h"
#include "Modules/Writer.h"

#include "Common/Control/Parser.h"
#include "Common/Control/Admin.h"
#include "Common/Control/Loader.h"
#include "Common/Control/Writer.h"

#include "BTI/Factory.h"

#include "Common/Params/Session.h"
#include "Common/Params/OrderReject.h"
#include "Common/Params/OrderState.h"
#include "Common/Params/OrderFill.h"
#include "Common/Params/OrderCancel.h"
#include "Common/Params/FillCancel.h"

#include "Common/Config.h"

namespace EQX::BTI {

struct Server
{
    // Params is an aggregate of parameter classes.
    using Params =
        Aggregate<Common::Params::Session, Common::Params::OrderReject, Common::Params::OrderState, Common::Params::OrderFill, Common::Params::OrderCancel>;

    // Books is an aggregate of various storage classes
    using Books = Aggregate<Context::OrderBook, Context::FillsBook>;

    // Context is an aggregate of all classes that must last past the handler session.
    using Context = Aggregate<Context::Session, Books, Params>;

    using Parser                  = EQX::Modules::Parser<EQX::BTI::Factory>;
    using Session                 = EQX::Modules::Session<EQX::BTI::Factory>;
    using OrderFlow               = EQX::Modules::OrderFlow<EQX::BTI::Factory>;
    using OrderReject             = EQX::Modules::OrderReject<EQX::BTI::Factory>;
    using OrderFill               = EQX::Modules::OrderFill<EQX::BTI::Factory>;
    using OrderCancel             = EQX::Modules::OrderCancel<EQX::BTI::Factory>;
    using OrderCancelOnDisconnect = EQX::Modules::OrderCancelOnDisconnect<EQX::BTI::Factory>;
    using Writer                  = EQX::Modules::Writer<EQX::BTI::Factory>;

    // Handler will be used once the session has been created.
    using Handler =
        PaxSim::Core::Pipeline<Parser, PaxSim::Core::Flareout<Session, OrderReject, OrderFlow, OrderCancelOnDisconnect, OrderCancel, OrderFill>, Writer>;

    using CtlParser = Common::Control::Parser;
    using CtlAdmin  = Common::Control::Admin<Params, Books>;
    using CtlLoader = Common::Control::Loader<Params>;
    using CtlWriter = Common::Control::Writer;

    // Controller handles control commands
    using Controller = PaxSim::Core::Pipeline<CtlParser, PaxSim::Core::Flareout<CtlAdmin, CtlLoader>, CtlWriter>;
};

void
run(const Common::Config& config, PaxSim::Core::IOContext& iocontext)
{
    // Create application context
    Server::Context context(config);

    // Create application acceptor that will activate server handler once the connection has been established
    PaxSim::Core::Acceptor<typename Server::Handler> appacceptor(iocontext, static_cast<int>(config["Session.Acceptor.Port"]));
    appacceptor.listen(config, context);

    // Create controller acceptor that will activate control handler once the connection has been established
    PaxSim::Core::Acceptor<typename Server::Controller> ctlacceptor(iocontext, static_cast<int>(config["Control.Acceptor.Port"]));
    ctlacceptor.listen(config, context);

    iocontext.run();
}

} // namespace EQX::BTI
