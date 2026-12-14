"""Template for a new editor tab. Copy this folder to modules/<name>/ (no leading
underscore) and rename template.js; the tab appears next time editor.py starts.

The backend reads and writes one data file in the repo. Keep that file
something the build uses (like src/data/wild_encounters.json), so edits
land in git and in the ROM.
"""

import os

from shared import ROOT, load_json, write_text_atomic
import json

TITLE = 'Template'
ORDER = 100

DATA_FILE = os.path.join(ROOT, 'src', 'data', 'my_data.json')


def meta():
    """Read-only info the page needs besides App.common (maps, species, types)."""
    return {}


def load():
    return load_json(DATA_FILE)


def validate(data):
    """Return a list of readable problems; saving is refused unless it's empty."""
    return [] if isinstance(data, dict) else ['Expected an object']


def save(data):
    write_text_atomic(DATA_FILE, json.dumps(data, indent='\t') + '\n')
