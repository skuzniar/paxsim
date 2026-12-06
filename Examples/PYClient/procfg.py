import os
import time
import json
import argparse

from pathlib    import Path

def locate(paths, predicate, *patterns):
    for p in paths:
        p = Path(p).expanduser()
        if not p.is_absolute():
            p = Path.cwd() / p
        for pattern in patterns:
            for f in p.rglob(pattern):
                if predicate(f):
                    return str(f)
    raise Exception(f"Unable to locate: {patterns} in: {paths}.")

def locatef(paths, *patterns):
    return locate(paths, lambda f: f.is_file(), *patterns)

def located(paths, *patterns):
    return locate(paths, lambda f: f.is_dir(), *patterns)

def locatex(paths, *patterns):
    return locate(paths, lambda f: f.is_file() and os.access(f, os.X_OK), *patterns)

#--------------------------------------------------------------------------------------------------
# Process configuration. Provides details about starting and stopping known and generic processes.
#--------------------------------------------------------------------------------------------------
class ProCfg:
    def __init__(self, config):
        key = type(self).__name__
        if key not in config:
            raise Exception(f"Unable to find: {key} at the top level of: {config}")
        self.config = config[key]

    #----------------------------------------------------------------------------------------------
    # Generic configurator.
    #----------------------------------------------------------------------------------------------
    class Generic:
        @classmethod
        def command(cls, config):
            key = "Command"
            if key not in config:
                raise Exception(f"Unable to find required key: {key} in: {config}")
            return config[key]

        #--- Start configuration is a pair of start command and the delay in seconds after start
        @classmethod
        def startcfg(cls, config):
            return (cls.command(config), 1)

        #--- Stop configuration is a list of kill signals to try and the delay in seconds after kill
        @classmethod
        def stopcfg(cls, config):
            signals = config['Kill'] if 'Kill' in config else []
            return (signals, 2)

        #--- Return configuration triplet consisting of name and start and stop configurations
        @classmethod
        def configuration(cls, config):
            name = config['Name'] if 'Name' in config else type(cls).__name__
            return (name, cls.startcfg(config), cls.stopcfg(config))

    #----------------------------------------------------------------------------------------------
    # Simulator configurator.
    #----------------------------------------------------------------------------------------------
    class Simulator:
        @classmethod
        def command(cls, config):
            paths = config['Paths'] if 'Paths' in config else ['.']
            print(f"Searching for simulator componenets in: {paths}.")

            simexe = locatex(paths, "PAXSim")
            simcfg = locatef([os.getcwd()], "PAXSim.cfg", "PAXSim.json5")

            return simexe + " -c " + simcfg

        @classmethod
        def startcfg(cls, config):
            return (cls.command(config), 2)

        #--- Stop configuration is a list of kill signals to try and the delay in seconds after kill
        @classmethod
        def stopcfg(cls, config):
            return ([10], 4)

        #--- Return configuration triplet consisting of name and start and stop configurations
        @classmethod
        def configuration(cls, config):
            name = config['Name'] if 'Name' in config else type(cls).__name__
            return (name, cls.startcfg(config), cls.stopcfg(config))

    #----------------------------------------------------------------------------------------------
    #--- List of names and start and stop configuration triplets for every configured process
    #----------------------------------------------------------------------------------------------
    def configurations(self):
        triplets = []
        for key, val in self.config.items():
            if key == "Simulator":
                triplets.append(self.Simulator.configuration(val))
            elif False:
                # Process other well known processes
                pass
            else:
                triplets.append(self.Generic.configuration(val))

        return triplets

def main(config):
    try:
        with open(config, "r", encoding="utf-8") as file:
            cfg = json.load(file)
            procfg = ProCfg(cfg)
            print(procfg.configurations())
    except Exception as e:
        print("Exception occured while parsing", config, ':', e)

if __name__=='__main__':
    parser = argparse.ArgumentParser(description='Process configuration')
    parser.add_argument('config', type=str, help='Configuration file')
    args = parser.parse_args()
    main(args.config)

