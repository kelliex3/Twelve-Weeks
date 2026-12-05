"""Local test server for the social editor: serves site/ like t2r-web, a logged-in social /api/me, the music beds from a local folder
and /api/news from the live site. For trying the editor on a PC only (no login, no secrets).

  python tools/social/devserver.py --music path/to/social-music [--assets site-assets-dir] [--port 7031]
"""
import argparse, http.server, json, mimetypes, os, re, urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
SITE = os.path.normpath(os.path.join(HERE, "..", "..", "site"))
mimetypes.add_type("text/javascript", ".js")
mimetypes.add_type("font/ttf", ".ttf")
mimetypes.add_type("audio/ogg", ".ogg")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--music", required=True)
    ap.add_argument("--assets", default=os.path.join(SITE, "assets"))
    ap.add_argument("--port", type=int, default=7031)
    ap.add_argument("--clips", help="folder served at /dev-clips/ (test clips)")
    a = ap.parse_args()

    class H(http.server.BaseHTTPRequestHandler):
        def send(self, code, body, ctype):
            self.send_response(code)
            self.send_header("Content-Type", ctype)
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-cache")
            self.end_headers()
            if self.command != "HEAD":
                self.wfile.write(body)

        def do_HEAD(self):
            self.do_GET()

        def do_GET(self):
            p = self.path.split("?")[0]
            if p == "/api/me":
                return self.send(200, json.dumps({"loggedIn": True, "id": "s76561190000000000", "player": None, "admin": False, "social": True, "translator": []}).encode(), "application/json")
            if p == "/api/news":
                try:
                    body = urllib.request.urlopen("https://twelve-weeks.com/api/news", timeout=10).read()
                except Exception:
                    body = b"[]"
                return self.send(200, body, "application/json")
            if p == "/api/social/music":
                return self.send(200, open(os.path.join(a.music, "tracks.json"), "rb").read(), "application/json")
            m = re.fullmatch(r"/api/social/music/([a-z0-9-]{1,40}\.ogg)", p)
            if m:
                return self.send(200, open(os.path.join(a.music, m.group(1)), "rb").read(), "audio/ogg")
            if a.clips and p.startswith("/dev-clips/"):
                f = os.path.join(a.clips, os.path.basename(p))
                if os.path.isfile(f):
                    return self.send(200, open(f, "rb").read(), "video/mp4")
            if p in ("/", ""):
                p = "/index.html"
            rel = p.lstrip("/")
            if ".." in rel:
                return self.send(404, b"no", "text/plain")
            f = os.path.join(a.assets, rel[len("assets/"):]) if rel.startswith("assets/") else os.path.join(SITE, rel)
            if not os.path.isfile(f):
                return self.send(404, b"not found", "text/plain")
            self.send(200, open(f, "rb").read(), mimetypes.guess_type(f)[0] or "application/octet-stream")

        def do_POST(self):
            # dev only: save a canvas frame (/dev-save/<name>.jpg) next to the test clips, to look at it full size
            m = re.fullmatch(r"/dev-save/([a-z0-9-]{1,40}\.(jpg|png|mp4))", self.path)
            if not (a.clips and m):
                return self.send(404, b"no", "text/plain")
            n = int(self.headers.get("Content-Length", "0"))
            open(os.path.join(a.clips, m.group(1)), "wb").write(self.rfile.read(n))
            self.send(200, b"ok", "text/plain")

        def log_message(self, *x):
            pass

    print("social editor dev server on http://127.0.0.1:%d/social.html" % a.port, flush=True)
    http.server.ThreadingHTTPServer(("127.0.0.1", a.port), H).serve_forever()


if __name__ == "__main__":
    main()
