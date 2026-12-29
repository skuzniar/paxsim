from fixapp import FIXApp

#-------------------------------------------------------------------------------------------------
# Return client application object depending on the configuration.
#-------------------------------------------------------------------------------------------------
def Client(config, tests, stage, verbose):
    return FIXApp(config, tests, stage, verbose)

