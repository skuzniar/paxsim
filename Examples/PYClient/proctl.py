import os
import time
import argparse
import subprocess
import selectors
import threading

from pathlib    import Path
from contextlib import chdir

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

def locate_f(paths, *patterns):
    return locate(paths, lambda f: f.is_file(), *patterns)

def locate_d(paths, *patterns):
    return locate(paths, lambda f: f.is_dir(), *patterns)

def locate_x(paths, *patterns):
    return locate(paths, lambda f: f.is_file() and os.access(f, os.X_OK), *patterns)

#--------------------------------------------------------------------------------------------------
# Process controller. Runs processes it deems necessary. Here just exchange simulator.
#--------------------------------------------------------------------------------------------------
class ProCtl:
    def __init__(self, config):
        self.config = config

    # Simulator command
    def simcmd(self):
        paths = [
                '~/git/paxsim',
                '~/dvlp/paxsim',
           ]

        simexe = locate_x(paths, "PAXSim")
        simcfg = locate_f([os.getcwd()], "PAXSim.cfg", "PAXSim.json5")

        cmd = None
        if simexe and simcfg:
            cmd = simexe + " -c " + simcfg
        return cmd

    def start(self):
        commands = [ self.simcmd(), ]

        self.procs = []
        self.sells = selectors.DefaultSelector()

        for command in commands:
            print("Starting: ", command)

            p = subprocess.Popen(
                command.split(),
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                universal_newlines=True,
                bufsize=1,
                text=True
            )

            os.set_blocking(p.stdout.fileno(), False)
            self.procs.append(p)
            self.sells.register(p.stdout, selectors.EVENT_READ)

        # Thread control
        self.run = True
        self.thread = threading.Thread(target=self.monitor)
        self.thread.start()

    def stop(self):
        self.run = False
        self.thread.join()

        self.sells.close()
        for proc in self.procs:
            print("Stopping process", proc.pid)
            proc.kill()
            '''
            outs, errs = proc.communicate()
            if outs:
                print(proc.pid, outs)
            if errs:
                print(proc.pid, errs)
            '''

    def monitor(self):
        print("Starting monitor run...")
        while self.run:
            events = self.sells.select(1)
            for key, mask in events:
                for l in key.fileobj.readlines():
                    print(l)

            for proc in list(self.procs):
                if proc.poll() != None:
                    outs, errs = proc.communicate()
                    if outs:
                        print(proc.pid, outs)
                    if errs:
                        print(proc.pid, errs)
                    self.procs.remove(proc)
                    self.sells.unregister(proc.stdout)
        print("Stopping monitor run...")

def main(suite, location):
    try:
        with chdir(location):
            proctl = ProCtl()
            proctl.start()
            time.sleep(5)
            proctl.stop()
    except Exception as e:
        print("Exception occured while running", suite, ':', e)

if __name__=='__main__':
    parser = argparse.ArgumentParser(description='Process control')
    parser.add_argument('suite', type=str, help='Test suite name')
    parser.add_argument('location', type=str, help='Test suite location')
    args = parser.parse_args()
    main(args.suite, args.location)

