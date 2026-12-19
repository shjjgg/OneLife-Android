#!/bin/bash
# Crash-independent log collector (sidecar).
#
# The in-app logger writes one flushed line per message to the app-private
# filesDir/logs directory and mirrors to logcat. This collector runs outside
# the app process: it does not call into the app, so it can pull logs after
# the app has crashed or been killed. Output goes to a local ./logs/ folder.
#
# Usage:
#   scripts/collect-logs.sh [serial]
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="${ROOT}/logs/$(date +%Y%m%d-%H%M%S)"
PKG="com.oneline.android"

ADB=adb
if [ "${1:-}" != "" ]; then
    ADB="adb -s ${1}"
fi

mkdir -p "${OUT}"

echo "[collect-logs] pulling durable app logs (filesDir/logs)"
# Run as the shell user; run-as works on debuggable builds.
${ADB} shell "run-as ${PKG} ls -R files/logs 2>/dev/null" > "${OUT}/file-list.txt" || true
${ADB} exec-out "run-as ${PKG} tar -cf - files/logs 2>/dev/null" > "${OUT}/app-logs.tar" || true

echo "[collect-logs] dumping logcat (OneLife tag + crash/tombstone markers)"
${ADB} logcat -d -v threadtime > "${OUT}/logcat-full.txt" || true
${ADB} logcat -d -v threadtime -s OneLife:* SDL:* AndroidRuntime:* DEBUG:* \
    > "${OUT}/logcat-filtered.txt" || true

echo "[collect-logs] listing native tombstones and ANR traces"
${ADB} shell "ls -l /data/tombstones/ 2>/dev/null" > "${OUT}/tombstones.txt" || true
${ADB} shell "ls -l /data/anr/ 2>/dev/null" > "${OUT}/anr.txt" || true

echo "[collect-logs] device info"
${ADB} shell getprop > "${OUT}/device-props.txt" || true

echo "[collect-logs] done -> ${OUT}"
