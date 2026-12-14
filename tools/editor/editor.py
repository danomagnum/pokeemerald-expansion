#!/usr/bin/env python3
"""Local editor for the FireRed/LeafGreen data in this pokeemerald-expansion tree.

    python3 tools/editor/editor.py [--port 8723] [--no-browser]

Opens a page (only reachable from this machine) with one tab per editor
module in tools/editor/modules/. Rebuild the ROM afterwards with `make firered`.
"""

import argparse
import json
import os
import re
import sys
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import shared  # noqa: E402
from modules import discover, frontend_files  # noqa: E402

WEB = os.path.join(HERE, 'web')
MODULES_DIR = os.path.join(HERE, 'modules')
CONTENT_TYPES = {'.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8',
                 '.css': 'text/css; charset=utf-8'}
SAFE_NAME = re.compile(r'^[A-Za-z0-9_\-]+\.(js|css|html)$')


class Handler(BaseHTTPRequestHandler):
    modules = {}

    def log_message(self, fmt, *args):
        pass

    def send(self, code, body, ctype='application/json'):
        if not isinstance(body, bytes):
            body = json.dumps(body).encode()
        self.send_response(code)
        self.send_header('Content-Type', ctype)
        self.send_header('Content-Length', str(len(body)))
        self.send_header('Cache-Control', 'no-store')
        self.end_headers()
        self.wfile.write(body)

    def send_file(self, folder, name):
        if not SAFE_NAME.match(name):
            return self.send(404, {'error': 'not found'})
        path = os.path.join(folder, name)
        if not os.path.isfile(path):
            return self.send(404, {'error': 'not found'})
        with open(path, 'rb') as f:
            self.send(200, f.read(), CONTENT_TYPES[os.path.splitext(name)[1]])

    def do_GET(self):
        parts = [p for p in self.path.split('?')[0].split('/') if p]
        try:
            if not parts:
                return self.send_file(WEB, 'index.html')
            if len(parts) == 1:
                return self.send_file(WEB, parts[0])
            if parts[0] == 'modules' and len(parts) == 3 and parts[1] in self.modules:
                return self.send_file(os.path.join(MODULES_DIR, parts[1]), parts[2])
            if parts[0] == 'api':
                if parts[1:] == ['modules']:
                    return self.send(200, [{
                        'id': mid, 'title': mod.TITLE,
                        'scripts': ['/modules/%s/%s' % (mid, f) for f in frontend_files(mid, '.js')],
                        'styles': ['/modules/%s/%s' % (mid, f) for f in frontend_files(mid, '.css')],
                    } for mid, mod in self.modules.items()])
                if parts[1:] == ['common']:
                    return self.send(200, shared.common_meta())
                if len(parts) == 3 and parts[1] in self.modules:
                    mod = self.modules[parts[1]]
                    if parts[2] == 'meta':
                        return self.send(200, mod.meta())
                    if parts[2] == 'data':
                        return self.send(200, mod.load())
            self.send(404, {'error': 'not found'})
        except Exception as e:  # Show the problem in the page instead of hanging it
            self.send(500, {'errors': ['%s: %s' % (type(e).__name__, e)]})

    def do_POST(self):
        parts = [p for p in self.path.split('/') if p]
        if len(parts) != 3 or parts[0] != 'api' or parts[2] != 'save' or parts[1] not in self.modules:
            return self.send(404, {'error': 'not found'})
        # Only accept saves from the editor page itself.
        origin = self.headers.get('Origin')
        if origin and origin != 'http://%s' % self.headers.get('Host'):
            return self.send(403, {'errors': ['Cross-origin save refused']})
        try:
            length = int(self.headers.get('Content-Length', 0))
            data = json.loads(self.rfile.read(length))
        except (ValueError, json.JSONDecodeError):
            return self.send(400, {'errors': ['Invalid JSON']})
        mod = self.modules[parts[1]]
        try:
            errors = mod.validate(data)
            if errors:
                return self.send(400, {'errors': errors})
            mod.save(data)
        except Exception as e:
            return self.send(500, {'errors': ['%s: %s' % (type(e).__name__, e)]})
        self.send(200, {'ok': True})


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--port', type=int, default=8723)
    parser.add_argument('--no-browser', action='store_true')
    args = parser.parse_args()

    Handler.modules = discover()
    server = ThreadingHTTPServer(('127.0.0.1', args.port), Handler)
    url = 'http://127.0.0.1:%d/' % args.port
    print('Editor running at %s with: %s (Ctrl+C to stop)' % (
        url, ', '.join(m.TITLE for m in Handler.modules.values())))
    if not args.no_browser:
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass


if __name__ == '__main__':
    main()
