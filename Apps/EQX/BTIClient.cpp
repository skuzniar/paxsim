#include "PaxSim/Core/IOContext.h"
#include "PaxSim/Core/Connector.h"
#include "PaxSim/Core/Pipeline.h"
#include "PaxSim/Core/Flareout.h"

#include "BTI/Factory.h"

#include "Context/Session.h"

#include "Modules/Parser.h"
#include "Modules/Session.h"
#include "Modules/Initiator.h"
#include "Modules/Writer.h"

namespace EQX::BTI {

struct Client
{
    // Context is an aggregate of context classes. Not strictly needed here since we only have one context.
    using Context = PaxSim::Core::Aggregate<Context::Session>;

    using Parser    = EQX::Modules::Parser<EQX::BTI::Factory>;
    using Writer    = EQX::Modules::Writer<EQX::BTI::Factory>;
    using Session   = EQX::Modules::Session<EQX::BTI::Factory>;
    using Initiator = EQX::Modules::Initiator<EQX::BTI::Factory>;

    // Handler will be used once the connection to the server has been completed.
    using Handler = PaxSim::Core::Pipeline<Parser, PaxSim::Core::Flareout<Session, Initiator>, Writer>;
};

void
run(const Common::Config& config, PaxSim::Core::IOContext& iocontext)
{
    // Create application context
    Client::Context context(config);

    // Expecting consistent connection configuration
    const auto& cfg = config["Session.Connector"];

    // Create connector that will activate client handler once the connection has been established
    PaxSim::Core::Connector<Client::Handler> connector(
        iocontext, static_cast<std::string>(cfg["Host"]), static_cast<int>(cfg["Port"]), static_cast<int>(cfg["Retries"]), static_cast<int>(cfg["Delay"]));

    connector.connect(config, context);
    iocontext.run();
}

} // namespace EQX::BTI
