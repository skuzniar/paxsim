import os
import json
import argparse
import traceback

from pathlib    import Path
from contextlib import chdir

from proctl import ProCtl
from simctl import SimCtl
from fixapp import FIXApp
from logmon import LogMon
from loader import Loader
from runner import Runner

class TheApp:
    ME = 'TheApp'

    def __init__(self, root):
        self.me = type(self).__name__
        self.loctuples = self.locations(root)

    def locations(self, root):
        #--- Find the set of testable locations
        root = Path(root).expanduser()
        if not root.is_absolute():
            root = Path.cwd() / root
        pattern = type(self).__name__ + '.' + "json"

        files = []
        for f in root.rglob(pattern):
            if f.is_file():
                files.append(str(f))
        print(f"TheApp - files: {files}")

        #--- Loctuples is a list of tuples each containing a suite name, its location and the config dictionary
        loctuples = list()
        for f in files:
            path = os.path.dirname(f)
            with open(f, "r", encoding="utf-8") as file:
                data = json.load(file)
                name = data["Name"]
                loctuples.append((name, path, data))

        print(f"TheApp - loctuples: {loctuples}")
        return loctuples

    # --- Test cases entry points
    def run(self, interactive):
        if len(self.loctuples) == 0:
            print(f"TheApp - Nothing to do. Exiting...")
            return

        # Pretend we chose the suite to run
        suite, location, config = next(iter(self.loctuples))
        print(f"TheApp - Selected suite: {suite} @ {location}")

        with chdir(location):
            print(f"TheApp - Running suite: {suite} @ {Path.cwd()}")

            proctl = ProCtl(config, interactive)
            simctl = SimCtl(config, interactive)
            fixapp = FIXApp(config, interactive)
            logmon = LogMon(config, interactive)
            loader = Loader(config, interactive)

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
                print(f"TheApp - Exception occured: {e}")

            logmon.stop()
            fixapp.stop()
            simctl.stop()
            proctl.stop()

    def execute(self, loader, fixapp, simctl, logmon):
        if not fixapp.waitForLogon():
            print(f"TheApp - Failed to logon, exiting...")
            return

        runner = Runner(fixapp, simctl, logmon)
        for idx in range(1, loader.size() + 1):
            try:
                runner.run(loader.file(idx))
            except Exception as e:
                print(f"TheApp - Exception occured: {e} {traceback.format_exc()}")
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
            print(f"TheApp - Failed to logon, exiting...")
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
                print(f"TheApp - Loaded {loader.size()} test cases")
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
                    print(f"TheApp - Exception occured: {e} {traceback.format_exc()}")
                    continue

                print(f"TheApp - Invalid option: {opt}")

def main(root, interactive):
    try:
        theapp = TheApp(root)
        theapp.run(interactive)
    except Exception as e:
        print("Exception occured:", e)

if __name__=='__main__':
    parser = argparse.ArgumentParser(description='The App')
    parser.add_argument('-r', '--root', type=str, default='.', help='Root directory containing test suite')
    parser.add_argument('-i', '--interactive', help='Interactive mode', action='store_true')
    args = parser.parse_args()
    print("root: ", args.root)
    print("interactive: ", args.interactive)
    main(args.root, args.interactive)

