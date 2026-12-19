import os
import time
import argparse
import traceback
import threading

import json5 as json

from pathlib import Path

# --- Locate set of files given a list of paths and file name patterns
def locate(paths, patterns):
    files = []
    for p in paths:
        p = Path(p).expanduser()
        if not p.is_absolute():
            p = Path.cwd() / p
        for pattern in patterns:
            for f in p.rglob(pattern):
                if f.is_file():
                    files.append(str(f))
    return files

class LogMon:
    def __init__(self, config, tests, stage, verbose):
        self.verbose = verbose
        self.config = config["LogMon"] if "LogMon" in config else None

        # List of log filenames
        self.logs = []

        # Lists of file descriptors and their sizes
        self.files = []
        self.sizes = []

        # Log messages queue
        self.lqlock = threading.Lock()
        self.lqueue = []

        # Most relevant matching path and coresponding error message
        self.errpath = []
        self.errmesg = None

    def enabled(self):
        return self.config is not None

    def locate(self, seconds=10):
        if self.config:
            paths = self.config["Paths"] if "Paths" in self.config else []
            names = self.config["Names"] if "Names" in self.config else []

            while len(logs := locate(paths, names)) != len(names) and seconds > 0:
                time.sleep(1)
                seconds -= 1
            if len(logs) != len(names):
                raise Exception(f"Unable to locate: {names} in: {paths}.")
            self.logs = logs

    def start(self):
        print("LogMon - Start.")
        self.locate()
        for log in self.logs:
            file = open(log, "r")
            size = self.currsize(file)
            self.files.append(file)
            self.sizes.append(size)
            print("LogMon - Opened:", log, file.fileno(), size)

        # Thread control
        self.run = True
        self.thread = threading.Thread(target=self.monitor)
        self.thread.start()

    def stop(self):
        print("LogMon - Stop.")
        for file in self.files:
            print("LogMon - Closed:", file.fileno())
            file.close()
        self.run = False

        if hasattr(self, "thread"):
            self.thread.join()

    def monitor(self):
        print("LogMon - Starting monitor run...")
        while self.run:
            for i, (f, s) in enumerate(zip(self.files, self.sizes)):
                cs = self.currsize(f)
                if s < cs:
                    # print("File changed:", f.fileno())
                    self.callback(f.readlines())
                    self.sizes[i] = cs
            time.sleep(0.1)
        print("LogMon - Stopped monitor run...")

    def currsize(self, fileobj):
        info = os.fstat(fileobj.fileno())
        return info.st_size

    def callback(self, lines):
        with self.lqlock:
            for line in lines:
                # print("------------:", len(self.lqueue), ' ', line)
                try:
                    self.lqueue.append(json.loads(line.strip()))
                except json.JSONDecodeError as e:
                    pass

    def purge(self):
        with self.lqlock:
            self.lqueue = []

    def equal(self, lhs, rhs):
        if callable(getattr(lhs, "equal", None)):
            return lhs.equal(rhs)
        return lhs == rhs

    def find_sub_object(self, obj, key):
        if isinstance(obj, dict):
            if key in obj:
                return obj[key]
            for v in obj.values():
                result = self.find_sub_object(v, key)
                if result is not None:
                    return result
        return None

    def clear(self):
        self.errpath = []
        self.errmesg = None

    def capture(self, path, mesg):
        if not self.errpath or len(self.errpath) < len(path):
            self.errpath = path
            self.errmesg = mesg

    def fmterror(self):
        return (
            f"Path: {'.'.join(self.errpath)}, error: {self.errmesg}"
            if self.errpath
            else f"Error: {self.errmesg}"
        )

    def compare(self, dct, obj, path):
        if isinstance(dct, dict):
            for k, v in dct.items():
                sub = self.find_sub_object(obj, k)
                if not sub:
                    return False, path, "Element " + k + " not found"
                path.append(k)
                retv, retp, retm = self.compare(v, sub, path)
                if not retv:
                    return retv, retp, retm
                path.pop()
            return True, path, None
        return self.equal(dct, obj), path, "Expecting " + str(dct) + ", got " + str(obj)

    def match(self, dct, seconds):
        return self.match_any([dct], seconds)

    def match_any(self, dcts, seconds):
        dt = 0.1
        while seconds >= 0:
            with self.lqlock:
                for i, msg in enumerate(self.lqueue):
                    for dct in dcts:
                        retv, path, errm = self.compare(dct, msg, [])
                        if retv:
                            self.lqueue.pop(i)
                            return retv, msg
                        self.capture(path, errm)

            time.sleep(dt)
            seconds -= dt
            dt = 2 * dt
        return False, None

    def expect(self, dct, seconds=5):
        self.clear()
        result, message = self.match(dct, seconds)
        if not result:
            raise Exception(f"Unable to match: {dct}. {self.fmterror()}")
        return message

    def expect_any(self, dcts, seconds=5):
        self.clear()
        result, message = self.match_any(dcts, seconds)
        if not result:
            raise Exception(
                f"Unable to match: {dcts}. Path: {'.'.join(self.errpath)}, error: {self.errmesg}"
            )
        return message

    def expect_all(self, tuples, seconds=5):
        for i in range(0, len(tuples)):
            self.expect_any(tuples, seconds)


def main(suite, location):
    try:
        logmon = LogMon(None)
        logmon.start()
        time.sleep(10)
        logmon.stop()
    except Exception as e:
        print(f"LogMon - Exception occured while running {suite}: {e} {traceback.format_exc()}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Log monitor")
    parser.add_argument("suite", type=str, help="Test suite name")
    parser.add_argument("location", type=str, help="Test suite location")
    args = parser.parse_args()
    main(args.suite, args.location)
