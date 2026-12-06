import os
import time
import signal
import json
import argparse
import subprocess
import selectors
import threading

from procfg import ProCfg

#--------------------------------------------------------------------------------------------------
# Process controller. Runs configured processes.
#--------------------------------------------------------------------------------------------------
class ProCtl:
    def __init__(self, config):
        self.configurations = ProCfg(config).configurations()

    def start(self):

        self.procs = []
        self.sells = selectors.DefaultSelector()

        for (name, (command, timeout), stopcfg) in self.configurations:
            print(f"Starting: {name} [{command}]")

            p = subprocess.Popen(
                command.split(),
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                universal_newlines=True,
                bufsize=1,
                text=True
            )

            time.sleep(timeout)

            os.set_blocking(p.stdout.fileno(), False)
            self.procs.append((name, p, stopcfg))
            self.sells.register(p.stdout, selectors.EVENT_READ)

        # Thread control
        self.run = True
        self.thread = threading.Thread(target=self.monitor)
        self.thread.start()

    def stop(self):
        self.run = False
        self.thread.join()

        self.sells.close()
        for (name, proc, (signals, timeout)) in self.procs:
            print(f"Stopping: {name} pid={proc.pid}")

            for sig in signals:
                proc.send_signal(sig)
                try:
                    proc.wait(timeout=timeout)
                    return
                except subprocess.TimeoutExpired:
                    pass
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
        print("Starting monitor run...")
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
        print("Stopping monitor run...")

def main(config):
    try:
        with open(config, "r", encoding="utf-8") as file:
            cfg = json.load(file)
            proctl = ProCtl(cfg)

            proctl.start()
            time.sleep(10)
            proctl.stop()
    except Exception as e:
        print("Exception occured while processing", config, ':', e)

if __name__=='__main__':
    parser = argparse.ArgumentParser(description='Process control')
    parser.add_argument('config', type=str, help='Configuration file')
    args = parser.parse_args()
    main(args.config)

