import json
import subprocess
from urllib.parse import urlparse
from http.server import ThreadingHTTPServer, SimpleHTTPRequestHandler
from openpilot.common.params import Params

params = Params()

EXCLUSIVE_DEV_MODES = [
    "JoystickDebugMode",
    "LongitudinalManeuverMode",
    "LateralManeuverMode",
    "WaypointMode",
]

BOOL_KEYS = {
    "ExperimentalMode",
    "ExperimentalModeConfirmed",
    "IsMetric",
    "IsLdwEnabled",
    "AlwaysOnDM",
    "RecordFront",
    "RecordAudio",
    "OpenpilotEnabledToggle",
    "AlphaLongitudinalEnabled",
    "ShowDebugInfo",
    *EXCLUSIVE_DEV_MODES,
}

def read_param_value(key: str):
    if key in BOOL_KEYS:
        return params.get_bool(key)
    val = params.get(key)
    if isinstance(val, bytes):
        return val.decode("utf-8", errors="replace")
    return "" if val is None else str(val)

class Handler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory="/data/comma_view", **kwargs)

    def log_message(self, format, *args):
        pass

    def _json(self, code, payload):
        body = json.dumps(payload, ensure_ascii=False).encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        parsed = urlparse(self.path)
        if parsed.path == "/api/state":
            all_list = []
            for k in sorted(params.all_keys()):
                ks = k.decode() if isinstance(k, bytes) else str(k)
                all_list.append({"key": ks, "value": read_param_value(ks), "is_bool": ks in BOOL_KEYS})

            ip_out = subprocess.getoutput("hostname -I").strip()
            ssid_out = subprocess.getoutput("iwgetid -r 2>/dev/null").strip()

            self._json(200, {
                "params": all_list,
                "system": {
                    "ip": ip_out,
                    "ssid": ssid_out or "N/A",
                }
            })
            return
        super().do_GET()

    def do_POST(self):
        parsed = urlparse(self.path)
        length = int(self.headers.get("Content-Length", "0"))
        raw = self.rfile.read(length).decode("utf-8", errors="replace")
        data = json.loads(raw or "{}")

        if parsed.path == "/api/param":
            key = data.get("key", "").strip()
            if not key:
                self._json(400, {"error": "key required"})
                return

            if key in BOOL_KEYS:
                state = bool(data.get("value"))
                if key in EXCLUSIVE_DEV_MODES:
                    params.put_bool(key, state)
                    if state:
                        for other in EXCLUSIVE_DEV_MODES:
                            if other != key:
                                params.put_bool(other, False)
                        if key == "LateralManeuverMode":
                            params.put_bool("ExperimentalMode", False)
                elif key == "ExperimentalMode":
                    if state:
                        params.put_bool("ExperimentalModeConfirmed", True)
                    params.put_bool("ExperimentalMode", state)
                elif key == "AlphaLongitudinalEnabled" and not state:
                    params.remove("AlphaLongitudinalEnabled")
                else:
                    params.put_bool(key, state)
            else:
                val = str(data.get("value", ""))
                params.put(key, val)

            self._json(200, {"ok": True, "key": key, "value": read_param_value(key)})
            return

        if parsed.path == "/api/action":
            action = data.get("action", "")
            if action == "reboot":
                self._json(200, {"ok": True, "message": "재부팅 명령을 전송했습니다."})
                subprocess.Popen(["sudo", "reboot"])
                return
            if action == "poweroff":
                self._json(200, {"ok": True, "message": "전원 종료 명령을 전송했습니다."})
                subprocess.Popen(["sudo", "poweroff"])
                return
            self._json(400, {"error": "unknown action"})
            return

        self._json(404, {"error": "not found"})

if __name__ == "__main__":
    server = ThreadingHTTPServer(("0.0.0.0", 8080), Handler)
    print("Serving Comma 4 Tablet UI on http://0.0.0.0:8080")
    server.serve_forever()
