#ifndef EQX_Modules_OrderCancel_dot_h
#define EQX_Modules_OrderCancel_dot_h

#include "Common/Modules/OrderCancel.h"

#include "EQX/Context/OrderBook.h"

namespace EQX::Modules {

//---------------------------------------------------------------------------------------------------------------------
// Order cancel handling module.
//---------------------------------------------------------------------------------------------------------------------
template<typename Factory>
using OrderCancel = Common::Modules::OrderCancel<Context::OrderBook, Factory>;

} // namespace EQX::Modules
#endif
