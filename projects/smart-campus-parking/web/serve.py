#!/usr/bin/env python3
"""Serve the evidence website as static files on the loopback interface only."""

from __future__ import annotations

import argparse
import functools
import http.server
import sys
import threading
import urllib.parse
import webbrowser
from pathlib import Path


WEB_ROOT = Path(__file__).resolve().parent
LOOPBACK_HOSTS = {"127.0.0.1", "localhost"}
FORBIDDEN_STATIC_SUFFIXES = {
    ".bat",
    ".command",
    ".exe",
    ".py",
    ".pyc",
    ".ps1",
    ".sh",
}


class EvidenceRequestHandler(http.server.SimpleHTTPRequestHandler):
    server_version = "SmartParkingStatic/1.0"

    def _is_forbidden_static_path(self) -> bool:
        decoded_path = urllib.parse.unquote(urllib.parse.urlsplit(self.path).path)
        parts = [part for part in decoded_path.split("/") if part]
        if any(part in {".", ".."} or part.startswith(".") for part in parts):
            return True
        return Path(decoded_path).suffix.lower() in FORBIDDEN_STATIC_SUFFIXES

    def _method_not_allowed(self) -> None:
        self.send_response(http.HTTPStatus.METHOD_NOT_ALLOWED)
        self.send_header("Allow", "GET, HEAD")
        self.send_header("Content-Length", "0")
        self.end_headers()

    def do_GET(self) -> None:  # noqa: N802 - inherited HTTP handler API.
        if self._is_forbidden_static_path():
            self.send_error(http.HTTPStatus.NOT_FOUND)
            return
        super().do_GET()

    def do_HEAD(self) -> None:  # noqa: N802 - inherited HTTP handler API.
        if self._is_forbidden_static_path():
            self.send_error(http.HTTPStatus.NOT_FOUND)
            return
        super().do_HEAD()

    def do_POST(self) -> None:  # noqa: N802 - inherited HTTP handler API.
        self._method_not_allowed()

    do_PUT = do_POST
    do_PATCH = do_POST
    do_DELETE = do_POST
    do_OPTIONS = do_POST

    def list_directory(self, path: str) -> None:
        del path
        self.send_error(http.HTTPStatus.NOT_FOUND)
        return None

    def end_headers(self) -> None:
        self.send_header("Content-Security-Policy", "default-src 'self'; script-src 'self'; style-src 'self'; img-src 'self' data:; connect-src 'self'; font-src 'self'; object-src 'none'; base-uri 'none'; frame-ancestors 'none'")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Referrer-Policy", "no-referrer")
        self.send_header("X-Frame-Options", "DENY")
        if self.path.endswith("/data/demo.json") or self.path.endswith("data/demo.json"):
            self.send_header("Cache-Control", "no-store")
        super().end_headers()

    def log_message(self, format_string: str, *args: object) -> None:
        print(f"[{self.log_date_time_string()}] {format_string % args}")


def create_server(
    host: str,
    requested: int,
    handler: type[http.server.SimpleHTTPRequestHandler],
) -> tuple[http.server.ThreadingHTTPServer, int]:
    for port in range(requested, requested + 10):
        try:
            return http.server.ThreadingHTTPServer((host, port), handler), port
        except OSError:
            continue
    raise RuntimeError(f"No free port in range {requested}-{requested + 9}.")


def open_browser_safely(url: str) -> None:
    try:
        webbrowser.open(url)
    except Exception as error:  # Browser launch must not stop the static server.
        print(f"Could not open the browser automatically: {error}")


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Serve static web evidence; no algorithms or shell endpoints."
    )
    parser.add_argument("--host", default="127.0.0.1", help="Loopback only.")
    parser.add_argument("--port", type=int, default=8000, help="First candidate port.")
    parser.add_argument("--no-open", action="store_true", help="Do not open a browser.")
    return parser.parse_args()


def main() -> int:
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(errors="backslashreplace")

    args = parse_args()
    if args.host not in LOOPBACK_HOSTS:
        raise SystemExit("The demo server only accepts 127.0.0.1 or localhost.")
    if not 1 <= args.port <= 65526:
        raise SystemExit("Port must be in range 1-65526.")

    handler = functools.partial(EvidenceRequestHandler, directory=str(WEB_ROOT))
    server, port = create_server(args.host, args.port, handler)
    url = f"http://{args.host}:{port}/index.html"
    print("Smart Parking Simulation Web")
    print(f"Root: {WEB_ROOT}")
    print(f"URL:  {url}")
    print("Python serves static files only. Press Ctrl+C to stop.")

    if not args.no_open:
        timer = threading.Timer(0.35, open_browser_safely, args=(url,))
        timer.daemon = True
        timer.start()

    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nStatic server stopped.")
    finally:
        server.server_close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
