import importlib.util

from inspect import signature

class Runner:
    def __init__(self, client, simctl, logmon):
        self.client = client
        self.simctl = simctl
        self.logmon = logmon

    def load(self, path):
        # Create a module spec from the given path
        spec = importlib.util.spec_from_file_location("module_name", path)

        # Load the module from the created spec
        module = importlib.util.module_from_spec(spec)

        # Execute the module to make its attributes accessible
        spec.loader.exec_module(module)

        # Return the imported module
        return module

    #--- Build argument list from the argument names. By enforcing argument naming we can choose which arguments to use.
    def args(self, sig):
        argtuples = []
        for argname in list(arg.lower() for arg in sig.parameters.keys()):
            if argname == 'client':
                argtuples.append((argname, self.client))
            elif argname == 'simctl':
                argtuples.append((argname, self.simctl))
            elif argname == 'logmon':
                argtuples.append((argname, self.logmon))
            else:
                argnames = ['client', 'simctl', 'logmon'] 
                raise Exception(f"Invalid argument name: {argname}. Supported argument names are: {argnames}")
        return argtuples

    def run(self, path):
        print("Running [%s]" % path)

        # Purge exchange messages that should be irrelevant at this point
        self.client.purge()
        self.logmon.purge()

        module = self.load(path)

        argtuples = self.args(signature(module.run))

        # Ensure all the arguments required by the test case are valid
        for (argn, argv) in argtuples:
            if not argv.enabled():
                raise Exception(f"Test case {module.__file__} requires argument: {argn} which has not been configured.")

        # Peel of second part of tuples and pass it to the test case
        args = [t[1] for t in argtuples]
        module.run(*args)


