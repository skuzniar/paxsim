import os
import time
import signal
import argparse
import traceback
import subprocess
import selectors
import threading

import json5 as json

from procfg import ProCfg

#--------------------------------------------------------------------------------------------------
# Process controller. Runs configured processes.
#--------------------------------------------------------------------------------------------------
class ProCtl:
    def __init__(self, config, tests, stage, verbose):
        self.verbose = verbose

        self.configurations = ProCfg(config, tests, stage, verbose).configurations()

    def start(self):

        self.procs = []
        self.sells = selectors.DefaultSelector()

        for (name, (command, environ, timeout), stopcfg) in self.configurations:
            print(f"ProCtl - Starting: {name} [{command}]")

            for key, val in environ.items():
                os.environ[key] = val
                print(f"ProCtl - Environment variable: {key}={os.environ.get(key)}")

            proc = subprocess.Popen(
                   command.split(),
                   stdout=subprocess.PIPE,
                   stderr=subprocess.STDOUT,
                   universal_newlines=True,
                   bufsize=1,
                   text=True
            )

            try:
                proc.wait(timeout=timeout)
                if proc.returncode != 0:
                    raise Exception(f"ProCtl - Process: {name} exited with error code: {proc.returncode}")
            except subprocess.TimeoutExpired:
                os.set_blocking(proc.stdout.fileno(), False)
                self.procs.append((name, proc, stopcfg))
                self.sells.register(proc.stdout, selectors.EVENT_READ)

        # Thread control
        self.run = True
        self.thread = threading.Thread(target=self.monitor)
        self.thread.start()

    def stop(self):
        self.run = False
        if hasattr(self, 'thread'):
            self.thread.join()

        self.sells.close()
        for (name, proc, (signals, timeout)) in self.procs:
            for sig in signals:
                print(f"ProCtl - Signaling: {name} pid: {proc.pid} using signal: {sig}")
                proc.send_signal(sig)
                try:
                    proc.wait(timeout=timeout)
                    break
                except subprocess.TimeoutExpired:
                    pass

            print(f"ProCtl - Terminating: {name} pid: {proc.pid}")
            proc.terminate()
            try:
                proc.wait(timeout=5)
                break
            except subprocess.TimeoutExpired:
                pass

            print(f"ProCtl - Killing: {name} pid: {proc.pid}")
            proc.kill()

            '''
            proc.kill()
            outs, errs = proc.communicate()
            if outs:
                print(proc.pid, outs)
            if errs:
                print(proc.pid, errs)
            '''

    def monitor(self):
        print("ProCtl - Starting monitor run...")
        while self.run:
            events = self.sells.select(1)
            for key, mask in events:
                for l in key.fileobj.readlines():
                    print(l)

            for (name, proc, config) in list(self.procs):
                if proc.poll() != None:
                    outs, errs = proc.communicate()
                    if outs:
                        print(proc.pid, outs)
                    if errs:
                        print(proc.pid, errs)
                    self.procs.pop(0)
                    self.sells.unregister(proc.stdout)
        print("ProCtl - Stopping monitor run...")

def main(config):
    try:
        with open(config, "r", encoding="utf-8") as file:
            cfg = json.load(file)
            proctl = ProCtl(cfg)

            proctl.start()
            time.sleep(10)
            proctl.stop()
    except Exception as e:
        print(f"ProCtl - Exception occured while processing config: {e} {traceback.format_exc()}")

if __name__=='__main__':
    parser = argparse.ArgumentParser(description='Process control')
    parser.add_argument('config', type=str, help='Configuration file')
    args = parser.parse_args()
    main(args.config)

