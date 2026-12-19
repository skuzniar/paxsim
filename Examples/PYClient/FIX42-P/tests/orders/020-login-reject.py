'''O-020'''

import sys
import time

import quickfix  as fix
import impl.util as util

#--- Test case must have run method
def run(client, simctl):
    '''Login reject'''

    # Trigger login reject
    simctl.send(
            simctl.Admin.Clear(),
            simctl.Session.Reject.Login({"Reason": 10}),
            simctl.Session.Shutdown({"Reason": "Whatever"}),
            )

    time.sleep(5)

    # Clear controls to allow logins
    simctl.send(
            simctl.Admin.Clear(),
            )

    # Trigger login reject using graceful shutdown
    simctl.send(
            simctl.Admin.Clear(),
            simctl.Session.Reject.Login({"Reason": 10}),
            simctl.Session.Terminate({"Reason": "Graceful"}),
            )

    time.sleep(5)

    # Clear controls to allow logins
    simctl.send(
            simctl.Admin.Clear(),
            )

    time.sleep(5)

