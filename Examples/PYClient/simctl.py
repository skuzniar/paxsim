import socket
import errno

import json5 as json

#--------------------------------------------------------------------------------------------------
# Simulator controller. Connects to simulator control port and sends controller commands.
#--------------------------------------------------------------------------------------------------
class Control:
    def __init__(self, config, tests, stage, verbose):
        cfg = config['SimCtl'] if 'SimCtl' in config else None
        if cfg:
            self.host = cfg["Host"]
            self.port = cfg["Port"]
            self.sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        else:
            self.host = None
            self.port = None
            self.sock = None

        self.verbose = verbose

    def enabled(self):
        return self.host and self.port

    def start(self):
        if self.host:
            print(f"SimCtl - Starting simulator controller at {self.host}:{self.port}")
        '''
        try:
            self.sock.connect((self.host, self.port))
        except socket.error:
            pass
        '''

    def stop(self):
        if self.sock:
            print(f"SimCtl - Stopping simulator controller at {self.host}:{self.port}")
            self.sock.close()

    def send(self, *commands):
        if not self.connected():
            self.sock.connect((self.host, self.port))
        for command in commands:
            string = json.dumps(command)
            self.sock.send(bytes(string + '\0', "utf-8"))

        response = self.sock.recv(1024)
        if response and self.verbose:
            print(response.decode("utf-8"))

    def connected(self):
        try:
            self.sock.getpeername()
            return True
        except socket.error as err:
            if err.errno in (errno.ENOTCONN, errno.EBADF):
                return False
            raise  # Re-raise unexpected errors   

    #----------------------------------------------------------------------------------------------
    # Convenience classes and static methods to simplify constructing controller commands.
    #----------------------------------------------------------------------------------------------
    @classmethod
    def form(cls, name, selector, qualifier=None):
        return {name:[{"Selector":selector, "Qualifier":qualifier}]} if qualifier else {name:[{"Selector":{}, "Qualifier":selector}]}

    #--- Administrative commands the deal with thr context
    class Admin:
        @classmethod
        def wrap(cls, name, command):
            ret = {name: command}
            for n in reversed(cls.__qualname__.split('.')):
                ret = {n: ret}
            return ret

        @classmethod
        def Clear(cls, qualifier=None):
            return cls.wrap("Clear", qualifier if qualifier else {})

    #--- Session commands
    class Session:
        @classmethod
        def wrap(cls, name, selector, qualifier=None):
            ret = Control.form(name, selector, qualifier)
            for n in reversed(cls.__qualname__.split('.')):
                ret = {n: ret}
            return ret

        @classmethod
        def Shutdown(cls, selector, qualifier=None):
            return cls.wrap("Shutdown", selector, qualifier)

        @classmethod
        def Terminate(cls, selector, qualifier=None):
            return cls.wrap("Terminate", selector, qualifier)

        class Reject:
            @classmethod
            def wrap(cls, name, selector, qualifier=None):
                ret = Control.form(name, selector, qualifier)
                for n in reversed(cls.__qualname__.split('.')):
                    ret = {n: ret}
                return ret

            @classmethod
            def Login(cls, selector, qualifier=None):
                return cls.wrap("Login", selector, qualifier)

    #--- Order flow and order store commands
    class Order:
        @classmethod
        def wrap(cls, name, selector, qualifier=None):
            ret = Control.form(name, selector, qualifier)
            for n in reversed(cls.__qualname__.split('.')):
                ret = {n: ret}
            return ret

        class Reject:
            @classmethod
            def wrap(cls, name, selector, qualifier=None):
                ret = Control.form(name, selector, qualifier)
                for n in reversed(cls.__qualname__.split('.')):
                    ret = {n: ret}
                return ret

            @classmethod
            def Enter(cls, selector, qualifier=None):
                return cls.wrap("Enter", selector, qualifier)

            @classmethod
            def Replace(cls, selector, qualifier=None):
                return cls.wrap("Replace", selector, qualifier)

            @classmethod
            def Cancel(cls, selector, qualifier=None):
                return cls.wrap("Cancel", selector, qualifier)

        @classmethod
        def Cancel(cls, selector, qualifier=None):
            return cls.wrap("Cancel", selector, qualifier)

        @classmethod
        def Restate(cls, selector, qualifier=None):
            return cls.wrap("Restate", selector, qualifier)

        @classmethod
        def Refresh(cls, selector, qualifier=None):
            return cls.wrap("Refresh", selector, qualifier)

        @classmethod
        def Fill(cls, selector, qualifier=None):
            return cls.wrap("Fill", selector, qualifier)

    #--- Fill commands
    class Fill:
        @classmethod
        def wrap(cls, name, selector, qualifier=None):
            ret = Control.form(name, selector, qualifier)
            for n in reversed(cls.__qualname__.split('.')):
                ret = {n: ret}
            return ret

        @classmethod
        def Cancel(cls, selector, qualifier=None):
            return cls.wrap("Cancel", selector, qualifier)

        @classmethod
        def Correct(cls, selector, qualifier=None):
            return cls.wrap("Correct", selector, qualifier)


#--- Only export the alias
SimCtl = Control
__all__ = ['SimCtl'] 

