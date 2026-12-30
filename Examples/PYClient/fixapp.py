import os
import time
import math
import argparse
import traceback
import threading
import quickfix

from datetime import datetime
from common   import locatef

__SOH__ = chr(1)

class FIXApp(quickfix.Application):
    """FIX App"""

    def __init__(self, config, tests, stage, verbose):
        super().__init__()
        self.config  = config
        self.verbose = verbose

        self.sessionID  = None
        self.sessionIDs = []
        self.UID = int(time.time())

        # Messages queue
        self.iqlock = threading.Lock()
        self.iqueue = []

        # Most relevant tag path and corresponding error message
        self.errtag = None
        self.errmsg = None

    def enabled(self):
        return True

    def start(self):
        self.config = locatef([os.getcwd()], "FIXApp.cfg")
        if not self.config:
            raise Exception(f"Unable to locate: FIXApp.cfg in: {os.getcwd()}.")
        self.settings     = quickfix.SessionSettings(self.config)
        self.storefactory = quickfix.FileStoreFactory(self.settings)
        self.logfactory   = quickfix.FileLogFactory(self.settings)
        self.initiator    = quickfix.SocketInitiator(self, self.storefactory, self.settings, self.logfactory)

        print("FIXApp - Start.")
        self.initiator.start()

        if not self.waitForLogon():
            raise Exception(f"{self.name} - Failed to logon, exiting...")

    def stop(self):
        print("FIXApp - Stop.")
        initiator = getattr(self, 'initiator', None)
        if initiator is None:
            return

        # Logout and disconnect; the Session objects stay registered while the initiator is alive
        initiator.stop()

        # Reset sequence numbers and wipe the persisted message store for every session of this initiator
        for sessionID in self.sessionIDs:
            if session := quickfix.Session.lookupSession(sessionID):
                print(f"FIXApp - Resetting session {sessionID.toString()}")
                session.reset()

        # Drop the initiator so its destructor deletes and unregisters the sessions; it holds the only references to
        # the store/log factories and settings besides ours, so release those as well
        del initiator, self.initiator
        del self.storefactory
        del self.logfactory
        del self.settings

        self.sessionID  = None
        self.sessionIDs = []
        self.purge()

    def onCreate(self, sessionID):
        # Keep a copy: the sessionID passed in is owned by QuickFIX
        sid = quickfix.SessionID()
        sid.fromString(sessionID.toString())
        self.sessionIDs.append(sid)
        print("Created Session: (%s)" % sessionID.toString())
        return

    def onLogon(self, sessionID):
        self.sessionID = sessionID
        print("Successful Logon to session '%s'." % sessionID.toString())
        return

    def onLogout(self, sessionID):
        print("Session (%s) logout!" % sessionID.toString())
        return

    def toAdmin(self, message, sessionID):
        return

    def fromAdmin(self, message, sessionID):
        self.iqlock.acquire()
        try:
            self.iqueue.append(quickfix.Message(message))
            msg = quickfix.Message(message)
            # if msg.getField(35) != "0" and msg.getField(35) != "1":
            if self.verbose:
                print(">>>", message.toString().replace(__SOH__, "|"))
        finally:
            self.iqlock.release()
        return

    def toApp(self, message, sessionID):
        return

    def fromApp(self, message, sessionID):
        self.iqlock.acquire()
        try:
            self.iqueue.append(quickfix.Message(message))
            if self.verbose:
                print(">>>", message.toString().replace(__SOH__, "|"))
        finally:
            self.iqlock.release()
        return

    def onMessage(self, message, sessionID):
        """Processing application message here"""
        pass

    def waitForLogon(self, seconds=10):
        while self.sessionID is None and seconds > 0:
            time.sleep(1)
            seconds -= 1
        return not self.sessionID is None

    def uid(self):
        self.UID += 1
        return self.UID

    def equal(self, lhs, rhs):
        if callable(getattr(lhs, "equal", None)):
            return lhs.equal(rhs)
        if isinstance(lhs, float) and not isinstance(rhs, float):
            return math.isclose(lhs, float(rhs))
        if isinstance(lhs, int) and not isinstance(rhs, int):
            return lhs == int(rhs)
        return lhs == rhs

    def capture(self, tag, msg):
        self.errtag = tag
        self.errmsg = msg

    def clear(self):
        self.errtag = None
        self.errmsg = None

    def fmterror(self):
        return (
            f"Tag: {self.errtag}, error: {self.errmsg}" if self.errtag else f"Error: {self.errmsg}"
        )

    def compare(self, dct, msg):
        for k, v in zip(dct.keys(), dct.values()):
            if msg.isSetField(k):
                f = msg.getField(k)
                if not self.equal(v, f):
                    return False, k, "Expecting " + str(v) + ", got " + str(f)
            else:
                return False, k, "Field " + str(k) + " not found"
        return True, None, None

    def match(self, hdr, bod, seconds):
        return self.match_any([(hdr, bod)], seconds)

    def match_any(self, tuples, seconds):
        dt = 0.1
        while seconds >= 0:
            self.iqlock.acquire()
            try:
                for i, m in enumerate(self.iqueue):
                    for t, (hdr, bod) in enumerate(tuples):
                        retv, errtag, errmsg = self.compare(hdr, m.getHeader())
                        if retv:
                            retv, errtag, errmsg = self.compare(bod, m)
                            if retv:
                                self.iqueue.pop(i)
                                tuples.pop(t)
                                return retv, m
                        self.capture(errtag, errmsg)
            finally:
                self.iqlock.release()
            time.sleep(dt)
            seconds -= dt
            dt = 2 * dt
        return False, None

    def send(self, msg):
        trstime = quickfix.TransactTime()
        trstime.setString(datetime.now().strftime("%Y%m%d-%H:%M:%S.%f")[:-3])
        msg.setField(trstime)

        if self.verbose:
            print("<<<", msg.toString().replace(__SOH__, "|"))

        quickfix.Session.sendToTarget(msg, self.sessionID)

    def purge(self):
        with self.iqlock:
            self.iqueue = []

    def expect(self, hdr, bod, seconds=5):
        self.clear()
        result, message = self.match(hdr, bod, seconds)
        if not result:
            raise Exception(f"Unable to match header:{hdr} body:{bod}. {self.fmterror()}")
        return message

    def expect_any(self, tuples, seconds=10):
        self.clear()
        result, message = self.match_any(tuples, seconds)
        if not result:
            raise Exception(f"Unable to match tuples:{tuples}. {self.fmterror()}")
        return message

    def expect_all(self, tuples, seconds=10):
        for i in range(0, len(tuples)):
            self.expect_any(tuples, seconds)

    # --- Drain message queue for a number of seconds and return last message
    def drain(self, seconds=0):
        m = None
        while seconds >= 0:
            self.iqlock.acquire()
            try:
                while len(self.iqueue) > 0:
                    m = self.iqueue.pop(0)
            finally:
                self.iqlock.release()
            time.sleep(1)
            seconds -= 1
        return m

def main(suite, location):
    try:
        fixapp = FIXApp()
        fixapp.start()
        time.sleep(5)
        fixapp.stop()
    except Exception as e:
        print(f"FIXApp - Exception occured while running {suite}: {e} {traceback.format_exc()}")

if __name__=='__main__':
    parser = argparse.ArgumentParser(description='FIXApp')
    parser.add_argument('suite', type=str, help='Test suite name')
    parser.add_argument('location', type=str, help='Test suite location')
    args = parser.parse_args()
    main(args.suite, args.location)

