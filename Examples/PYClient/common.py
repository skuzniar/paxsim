import os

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

