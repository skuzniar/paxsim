import os
import argparse
import traceback
import time
import shutil

import json5 as json

from pathlib import Path
from common  import located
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
        for pattern in [self.name + "." + "json", self.name + "." + "json5"]:
            for f in self.tests.rglob(pattern):
                if f.is_file():
                    files.append(str(f))
        print(f"{self.name} - files: {files}")

        # --- Loctuples is a list of tuples each containing a suite name, its location and the config dictionary
        loctuples = list()
        for f in files:
            path = os.path.dirname(f)
            with open(f, "r", encoding="utf-8") as file:
                data = json.load(file)
                name = data["Name"]
                loctuples.append((name, path, data))

        print(f"{self.name} - loctuples: {loctuples}")
        return loctuples

    def makeworkspace(self, location, config):
        key = "Workspace"
        if key not in config:
            raise Exception(f"Unable to find workspace definition key: {key} in: {config}")
        wkconf = config[key]

        key = "Paths"
        if key not in wkconf:
            raise Exception(f"Unable to find paths definition key: {key} in: {wkconf}")
        paths = wkconf[key]

        wkroot = Path(wkconf["Name"] if "Name" in wkconf else "_workspace_")
        if wkroot.exists() and wkroot.is_dir():
            shutil.rmtree(wkroot)
        wkroot.mkdir(parents=True, exist_ok=True)

        with chdir(wkroot):
            print(f"{self.name} - Preparing workspace at: {wkroot}")
            for path in paths:
                Path(path).mkdir(parents=True, exist_ok=True)

            replicas = wkconf["Replicate"] if "Replicate" in wkconf else []
            for replica in replicas:
                rpath = located([location], replica)
                shutil.copytree(rpath, replica, dirs_exist_ok=True)

        return wkroot

    # --- Test cases entry points
    def run(self, interactive):
        if len(self.loctuples) == 0:
            print(f"{self.name} - Nothing to do. Exiting...")
            return

        for suite, location, config in self.loctuples:
            print(f"====================== I={interactive} {self.name} - Selected suite: {suite}")
            self.runone(suite, location, config, interactive)

    # --- Test cases entry points
    def runone(self, suite, location, config, interactive):
        with chdir(self.makeworkspace(location, config)):
            print(f"{self.name} - Running suite: {suite} @ {Path.cwd()}")

            proctl = ProCtl(config, location, str(self.stage), interactive)
            simctl = SimCtl(config, location, str(self.stage), interactive)
            fixapp = FIXApp(config, location, str(self.stage), interactive)
            logmon = LogMon(config, location, str(self.stage), interactive)
            loader = Loader(config, location, str(self.stage), interactive)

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
                # --- TODO - may choose to continue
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
            if opt == "h" or opt == "?":
                prompt()
                continue
            if opt == "s":
                loader.scan()
                print(f"{self.name} - Loaded {loader.size()} test cases")
                continue
            if opt == "l":
                loader.list()
                continue
            if opt == "q":
                break
            if opt == "all":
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


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="The App")
    parser.add_argument("-n", "--name", type=str, default="TheApp", help="Application name")
    parser.add_argument(
        "-t", "--tests", type=str, default=".", help="Root directory containing test suites"
    )
    parser.add_argument(
        "-s", "--stage", type=str, default=".", help="Staging directory containing executables"
    )
    parser.add_argument("-i", "--interactive", help="Interactive mode", action="store_true")
    args = parser.parse_args()
    print(f"Tests: {args.tests} Stage: {args.stage} Interactive: {args.interactive}")
    main(args.name, args.tests, args.stage, args.interactive)
