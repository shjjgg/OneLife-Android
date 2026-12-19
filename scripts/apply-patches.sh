#!/bin/bash
# Apply the Android-port patches onto the fetched upstream checkouts.
#
# Upstream sources are kept pristine in this repository; every local change
# needed to build on Android lives as a numbered patch under patches/.
# Run fetch-upstream.sh first.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PATCH_DIR="${ROOT}/patches"
UPSTREAM="${ROOT}/upstream"

apply() {
    local patch="$1"
    local repo_dir="$2"
    if [ ! -f "${patch}" ]; then
        echo "[apply-patches] missing patch: ${patch}" >&2
        exit 1
    fi
    # Already applied? Skip so the script is idempotent.
    if git -C "${repo_dir}" apply --reverse --check "${patch}" 2>/dev/null; then
        echo "[apply-patches] $(basename "${patch}") already applied, skipping"
        return
    fi
    echo "[apply-patches] applying $(basename "${patch}") -> ${repo_dir}"
    git -C "${repo_dir}" apply --whitespace=fix "${patch}"
}

apply "${PATCH_DIR}/0001-sdl12-compat-android-dlopen.patch" "${UPSTREAM}/sdl12-compat"
apply "${PATCH_DIR}/0002-minorgems-android-port.patch"     "${UPSTREAM}/minorGems"
apply "${PATCH_DIR}/0003-onelife-keybind-positional-init.patch" "${UPSTREAM}/OneLife"
apply "${PATCH_DIR}/0004-onelife-init-stage-markers.patch" "${UPSTREAM}/OneLife"

echo "[apply-patches] done."
