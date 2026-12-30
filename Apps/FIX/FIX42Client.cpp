#include "PaxSim/Core/IOContext.h"
#include "PaxSim/Core/Connector.h"
#include "PaxSim/Core/Pipeline.h"
#include "PaxSim/Core/Flareout.h"

#include "FIX42/Factory.h"

#include "Context/Session.h"

#include "Modules/Parser.h"
#include "Modules/Session.h"
#include "Modules/Initiator.h"
#include "Modules/Feeder.h"
#include "Modules/Writer.h"

#include "Common/Params/Session.h"

namespace FIX::FIX42 {

struct Client
{
    // Context is an aggregate of context classes. Not strictly needed here since we only have one context.
    using Context = PaxSim::Core::Aggregate<Common::Params::Session, Context::Session, Context::FillsBook>;

    using Parser    = FIX::Modules::Parser<FIX::FIX42::Factory>;
    using Writer    = FIX::Modules::Writer<FIX::FIX42::Factory>;
    using Session   = FIX::Modules::Session<FIX::FIX42::Factory>;
    using Initiator = FIX::Modules::Initiator<FIX::FIX42::Factory>;
    using Feeder    = FIX::Modules::Feeder<FIX::FIX42::Factory>;

    // Handler will be used once the connection to the server has been completed.
    using Handler = PaxSim::Core::Pipeline<Parser, PaxSim::Core::Flareout<Session, Initiator, Feeder>, Writer>;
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

} // namespace FIX::FIX42
