import os
import argparse
import traceback

import json5 as json

from common import locatef, locatex

#--------------------------------------------------------------------------------------------------
# Process configuration. Provides details about starting and stopping known and generic processes.
#--------------------------------------------------------------------------------------------------
class ProCfg:
    def __init__(self, config, tests, stage, verbose):
        self.tests = tests
        self.stage = stage
        self.verbose = verbose
        key = type(self).__name__
        if key not in config:
            raise Exception(f"Unable to find: {key} at the top level of: {config}")
        self.config = config[key]

    #----------------------------------------------------------------------------------------------
    # Generic configurator.
    #----------------------------------------------------------------------------------------------
    class Generic:
        @classmethod
        def command(cls, config, tests, stage, verbose):
            print(f"Using Generic configuration for: {config}")
            key = "Command"
            if key not in config:
                raise Exception(f"Unable to find required key: {key} in: {config}")
            return config[key]

        @classmethod
        def environ(cls, config, tests, stage, verbose):
            key = "Environ"
            return config[key] if key in config else {}

        #--- Start configuration is a tuple of start command, environment variables and the delay in seconds after start
        @classmethod
        def startcfg(cls, config, tests, stage, verbose):
            return (cls.command(config, tests, stage, verbose), cls.environ(config, tests, stage, verbose), 1)

        #--- Stop configuration is a list of kill signals to try and the delay in seconds after kill
        @classmethod
        def stopcfg(cls, config, tests, stage, verbose):
            signals = config['Kill'] if 'Kill' in config else []
            return (signals, 2)

        #--- Return configuration triplet consisting of name and start and stop configurations
        @classmethod
        def configuration(cls, config, tests, stage, verbose):
            name = config['Name'] if 'Name' in config else type(cls).__name__
            return (name, cls.startcfg(config, tests, stage, verbose), cls.stopcfg(config, tests, stage, verbose))

    #----------------------------------------------------------------------------------------------
    # Simulator configurator.
    #----------------------------------------------------------------------------------------------
    class Simulator:
        @classmethod
        def command(cls, config, tests, stage, verbose):
            paths = (config['Paths'] if 'Paths' in config else []) + [tests, stage]
            print(f"Searching for simulator components in: {paths}.")

            simexe = locatex(paths, "PAXSim")
            if not simexe:
                raise Exception(f"Unable to locate: PAXSim in: {paths}.")
            simcfg = locatef(paths, "PAXSim.cfg", "PAXSim.json5")
            if not simcfg:
                raise Exception(f"Unable to locate: PAXSim.cfg or PAXSim.json5 in: {paths}.")

            return simexe + " -c " + simcfg

        @classmethod
        def environ(cls, config, tests, stage, verbose):
            key = "Environ"
            return config[key] if key in config else {}

        @classmethod
        def startcfg(cls, config, tests, stage, verbose):
            return (cls.command(config, tests, stage, verbose), cls.environ(config, tests, stage, verbose), 2)

        @classmethod
        def stopcfg(cls, config, tests, stage, verbose):
            return ([], 0)

        @classmethod
        def configuration(cls, config, tests, stage, verbose):
            name = config['Name'] if 'Name' in config else type(cls).__name__
            return (name, cls.startcfg(config, tests, stage, verbose), cls.stopcfg(config, tests, stage, verbose))

    #----------------------------------------------------------------------------------------------
    #--- List of names and start and stop configuration triplets for every configured process
    #----------------------------------------------------------------------------------------------
    def configurations(self):
        triplets = []
        for key, val in self.config.items():
            key = key.split()[0]
            if key == "Simulator":
                triplets.append(self.Simulator.configuration(val, self.tests, self.stage, self.verbose))
            elif False:
                # Process other well known processes
                pass
            else:
                triplets.append(self.Generic.configuration(val, self.tests, self.stage, self.verbose))

        return triplets

def main(config):
    try:
        with open(config, "r", encoding="utf-8") as file:
            cfg = json.load(file)
            procfg = ProCfg(cfg)
            print(procfg.configurations())
    except Exception as e:
        print(f"ProCfg - Exception occured while parsing config: {e} {traceback.format_exc()}")

if __name__=='__main__':
    parser = argparse.ArgumentParser(description='Process configuration')
    parser.add_argument('config', type=str, help='Configuration file')
    args = parser.parse_args()
    main(args.config)

