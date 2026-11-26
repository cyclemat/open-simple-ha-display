#!/usr/bin/env python3
"""Startet den Web-Flasher lokal: kleiner Webserver nur fuer diesen Rechner (127.0.0.1) und Browser oeffnen.
Flashen per USB verlangt im Browser eine sichere Adresse – http://localhost gilt als sicher, eine per Doppelklick
geoeffnete Datei (file://) nicht.

  python tools/flasher.py        (oder Doppelklick auf flasher.bat im Projektordner)
Beenden: Fenster schliessen bzw. Strg+C.
"""
import functools
import http.server
import os
import socketserver
import sys
import webbrowser

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PORT = 8766
URL = "http://localhost:%d/flasher/" % PORT


class Handler(http.server.SimpleHTTPRequestHandler):
    def log_message(self, fmt, *args):   # leise: nur Fehler
        if args and str(args[1]).startswith(("4", "5")):
            sys.stderr.write("%s\n" % (fmt % args))

    def end_headers(self):
        self.send_header("Cache-Control", "no-store")
        super().end_headers()


class Server(socketserver.ThreadingMixIn, http.server.HTTPServer):
    daemon_threads = True
    allow_reuse_address = True


try:
    srv = Server(("127.0.0.1", PORT), functools.partial(Handler, directory=ROOT))
except OSError:
    print("Port %d ist belegt – läuft der Flasher schon? Öffne %s" % (PORT, URL))
    webbrowser.open(URL)
    sys.exit(0)
print("Web-Flasher läuft: %s\nFenster offen lassen, solange geflasht wird. Beenden mit Strg+C." % URL)
webbrowser.open(URL)
try:
    srv.serve_forever()
except KeyboardInterrupt:
    pass
