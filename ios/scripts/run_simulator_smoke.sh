#!/bin/sh
# Boots an iOS simulator, installs the smoke app, runs it and streams its log.
# Fails unless the app printed "SMOKE: PASS".
#
# usage: run_simulator_smoke.sh <path/to/App.app> <bundle-id>
set -eu

APP=${1:?path to .app}
BUNDLE=${2:?bundle identifier}

UDID=$(xcrun simctl list devices available --json | python3 -c '
import json, sys
devices = json.load(sys.stdin)["devices"]
for runtime in sorted(devices):
    if "iOS" not in runtime:
        continue
    for dev in devices[runtime]:
        if dev.get("isAvailable") and dev["name"].startswith("iPhone"):
            print(dev["udid"])
            raise SystemExit
')
if [ -z "$UDID" ]; then
    echo "no iPhone simulator runtime installed" >&2
    exit 1
fi
echo "using simulator $UDID"

xcrun simctl boot "$UDID" 2>/dev/null || true
xcrun simctl bootstatus "$UDID" -b
xcrun simctl install "$UDID" "$APP"

LOG=$(mktemp)
xcrun simctl launch --console-pty "$UDID" "$BUNDLE" > "$LOG" 2>&1 &
LAUNCH=$!
for _ in $(seq 1 120); do
    if grep -qE "SMOKE: (PASS|FAIL)" "$LOG"; then
        break
    fi
    sleep 1
done
kill "$LAUNCH" 2>/dev/null || true

echo "---- app output ----"
cat "$LOG"
echo "--------------------"
grep -q "SMOKE: PASS" "$LOG"
