#ifndef EQX_Modules_OrderFill_dot_h
#define EQX_Modules_OrderFill_dot_h

#include "Common/Modules/OrderFill.h"

#include "EQX/Context/OrderBook.h"
#include "EQX/Context/FillsBook.h"

namespace EQX::Modules {

//---------------------------------------------------------------------------------------------------------------------
// Order fill handling module.
//---------------------------------------------------------------------------------------------------------------------
template<typename Factory>
using OrderFill = Common::Modules::OrderFill<Context::OrderBook, Context::FillsBook, Factory>;

} // namespace EQX::Modules
#endif
