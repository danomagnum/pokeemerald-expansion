"""Editor modules. Each one is a folder here and shows up as a tab.

A module folder holds:

  __init__.py   the backend. It must define:
                  TITLE = 'Tab title'
                  ORDER = 10            # tab position, lowest first
                  def meta(): ...      # read-only info the page needs (GET /api/<module>/meta)
                  def load(): ...      # the editable data (GET /api/<module>/data)
                  def validate(data):  # list of error strings, empty when OK
                  def save(data): ...  # write it back to the project (POST /api/<module>/save)
  *.js, *.css   the frontend, loaded into the page in name order. The JS calls
                App.register({...}); see web/app.js for what App offers.

Folders whose name starts with '_' are skipped, so you can keep a template there.
"""

import importlib
import os

HERE = os.path.dirname(os.path.abspath(__file__))
REQUIRED = ('TITLE', 'meta', 'load', 'validate', 'save')


def discover():
    """Returns {module_id: python module}, ordered by ORDER then id."""
    found = []
    for name in sorted(os.listdir(HERE)):
        path = os.path.join(HERE, name)
        if name.startswith(('_', '.')) or not os.path.isfile(os.path.join(path, '__init__.py')):
            continue
        mod = importlib.import_module('modules.' + name)
        missing = [attr for attr in REQUIRED if not hasattr(mod, attr)]
        if missing:
            raise SystemExit('Editor module %r is missing %s' % (name, ', '.join(missing)))
        found.append((getattr(mod, 'ORDER', 100), name, mod))
    found.sort(key=lambda t: (t[0], t[1]))
    return {name: mod for _, name, mod in found}


def frontend_files(module_id, ext):
    folder = os.path.join(HERE, module_id)
    return sorted(f for f in os.listdir(folder) if f.endswith(ext))
