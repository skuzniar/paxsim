import os

from fixapp import FIXApp
from common import locatef

#-------------------------------------------------------------------------------------------------
# Dummy placeholder for other than FIX client application.
#-------------------------------------------------------------------------------------------------
class Dummy:
    def __init__(self, config, tests, stage, verbose):
        pass

    def enabled(self):
        return False

    def start(self):
        pass

    def stop(self):
        pass

    def purge(self):
        pass

#-------------------------------------------------------------------------------------------------
# Return client application object depending on the configuration.
#-------------------------------------------------------------------------------------------------
def Client(config, tests, stage, verbose):
    if locatef([os.getcwd()], "FIXApp.cfg"):
        return FIXApp(config, tests, stage, verbose)
    return Dummy(config, tests, stage, verbose)

