import os
import argparse
import traceback

import json5 as json

from pathlib    import Path
from contextlib import chdir

from proctl import ProCtl
from simctl import SimCtl
from fixapp import FIXApp
from logmon import LogMon
from loader import Loader
from runner import Runner

class TheApp:
    def __init__(self, name, tests, stage):
        self.name = name

        tests = Path(tests).expanduser()
        stage = Path(stage).expanduser()
        self.tests = tests if tests.is_absolute() else Path.cwd() / tests
        self.stage = stage if stage.is_absolute() else Path.cwd() / stage

        self.loctuples = self.locations()

    def locations(self):
        files = []
        for pattern in [self.name + '.' + "json", self.name + '.' + "json5"]:
            for f in self.tests.rglob(pattern):
                if f.is_file():
                    files.append(str(f))
        print(f"{self.name} - files: {files}")

        #--- Loctuples is a list of tuples each containing a suite name, its location and the config dictionary
        loctuples = list()
        for f in files:
            path = os.path.dirname(f)
            with open(f, "r", encoding="utf-8") as file:
                data = json.load(file)
                name = data["Name"]
                loctuples.append((name, path, data))

        print(f"{self.name} - loctuples: {loctuples}")
        return loctuples

    # --- Test cases entry points
    def run(self, interactive):
        if len(self.loctuples) == 0:
            print(f"{self.name} - Nothing to do. Exiting...")
            return

        # Pretend we chose the suite to run
        suite, location, config = next(iter(self.loctuples))
        print(f"{self.name} - Selected suite: {suite} @ {location}")

        with chdir(location):
            print(f"{self.name} - Running suite: {suite} @ {Path.cwd()}")

            proctl = ProCtl(config, str(self.tests), str(self.stage), interactive)
            simctl = SimCtl(config, str(self.tests), str(self.stage), interactive)
            fixapp = FIXApp(config, str(self.tests), str(self.stage), interactive)
            logmon = LogMon(config, str(self.tests), str(self.stage), interactive)
            loader = Loader(config, str(self.tests), str(self.stage), interactive)

            try:
                proctl.start()
                simctl.start()
                fixapp.start()
                logmon.start()

                if interactive:
                    self.interact(loader, fixapp, simctl, logmon)
                else:
                    self.execute(loader, fixapp, simctl, logmon)

            except Exception as e:
                print(f"{self.name} - Exception occured: {e} {traceback.format_exc()}")

            logmon.stop()
            fixapp.stop()
            simctl.stop()
            proctl.stop()

    def execute(self, loader, fixapp, simctl, logmon):
        if not fixapp.waitForLogon():
            print(f"{self.name} - Failed to logon, exiting...")
            return

        runner = Runner(fixapp, simctl, logmon)
        for idx in range(1, loader.size() + 1):
            try:
                runner.run(loader.file(idx))
            except Exception as e:
                print(f"{self.name} - Exception occured: {e} {traceback.format_exc()}")
                #--- TODO - may choose to continue
                break

    def interact(self, loader, fixapp, simctl, logmon):
        def prompt():
            print("h     - Print this message.")
            print("s     - Scan for test cases.")
            print("l     - List available test cases.")
            print("#|all - Run n-th test case or all.")
            print("q     - Quit.")

        if not fixapp.waitForLogon():
            print(f"{self.name} - Failed to logon, exiting...")
            return

        runner = Runner(fixapp, simctl, logmon)

        while True:
            try:
                opt = str(input("==> ")).strip()
            except Exception as e:
                break

            if not opt:
                continue
            if  opt == 'h' or opt == '?':
                prompt()
                continue
            if  opt == 's':
                loader.scan()
                print(f"{self.name} - Loaded {loader.size()} test cases")
                continue
            if  opt == 'l':
                loader.list()
                continue
            if  opt == 'q':
                break
            if  opt == 'all':
                for idx in range(1, loader.size() + 1):
                    runner.run(loader.file(idx))
                continue
            else:
                try:
                    idx = int(opt)
                    if idx > 0 and idx <= loader.size():
                        runner.run(loader.file(idx))
                        continue
                except Exception as e:
                    print(f"{self.name} - Exception occured: {e} {traceback.format_exc()}")
                    continue

                print(f"{self.name} - Invalid option: {opt}")

def main(name, tests, stage, interactive):
    try:
        theapp = TheApp(name, tests, stage)
        theapp.run(interactive)
    except Exception as e:
        print(f"TheApp - Exception occured: {e} {traceback.format_exc()}")

if __name__=='__main__':
    parser = argparse.ArgumentParser(description='The App')
    parser.add_argument('-n', '--name', type=str, default='TheApp', help='Application name')
    parser.add_argument('-t', '--tests', type=str, default='.', help='Root directory containing test suites')
    parser.add_argument('-s', '--stage', type=str, default='.', help='Staging directory containing executables')
    parser.add_argument('-i', '--interactive', help='Interactive mode', action='store_true')
    args = parser.parse_args()
    print(f"Tests: {args.tests} Stage: {args.stage} Interactive: {args.interactive}")
    main(args.name, args.tests, args.stage, args.interactive)

