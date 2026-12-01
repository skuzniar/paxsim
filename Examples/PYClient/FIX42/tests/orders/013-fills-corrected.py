"""O-013"""

import sys
import time

import quickfix as fix
import impl.util as util


# --- Test case must have run method
def run(client, simctl):
    """Fills corrected"""

    # Clear simulator controls and put blank fill and fill correct inctructions
    simctl.send(
        simctl.Admin.Clear(),
        simctl.Order.Fill([
            {"Quantity": 101, "Price": 1.23},
            {"Quantity": 202, "Price": 2.34},
        ]),
        simctl.Fill.Correct({"Reason": "UserRequested", "Quantity": 100, "Price": 1.23}),
    )

    # -- New Buy order with four fills
    nor = util.fixmsg(util.new_order_header, util.new_order_body, __doc__, client)
    nor.setField(fix.OrdType("2"))
    nor.setField(fix.Price(48.20))
    nor.setField(fix.Side("1"))
    nor.setField(fix.OrderQty(6104))

    client.send(nor)
    client.expect({35: "8"}, {39: "0", 150: "0", 11: nor.getField(11)})

    # Two partial fills and fill corrections
    client.expect_all([
        ({35: "8"}, {39: "1", 150: "1", 11: nor.getField(11), 31: 1.23, 32: 101, 151: 6003}),
        ({35: "8"}, {39: "1", 150: "1", 11: nor.getField(11), 31: 2.34, 32: 202, 151: 5801}),
        ({35: "8"}, {39: "1", 150: "5", 11: nor.getField(11), 31: 1.23, 32: 100}),
        ({35: "8"}, {39: "1", 150: "5", 11: nor.getField(11), 31: 1.23, 32: 100}),
    ])

    # Clear simulator controls to prevent further corrections
    simctl.send(simctl.Admin.Clear({"Parameters": True}))

    # -- Cancel order
    can = util.fixmsg(util.cancel_order_header, util.cancel_order_body, __doc__, client)
    can.setField(fix.OrigClOrdID(nor.getField(11)))
    can.setField(fix.OrdType(nor.getField(40)))
    can.setField(fix.Side(nor.getField(54)))

    client.send(can)
    client.expect({35: "8"}, {39: "4", 150: "4", 11: can.getField(11), 41: can.getField(41)})
