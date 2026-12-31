#ifndef EQX_BTIClient_dot_h
#define EQX_BTIClient_dot_h

#include "PaxSim/Core/IOContext.h"
#include "Common/Config.h"

namespace EQX::BTI {

void
run(const Common::Config& config, PaxSim::Core::IOContext& iocontext);

} // namespace EQX::BTI

#endif
