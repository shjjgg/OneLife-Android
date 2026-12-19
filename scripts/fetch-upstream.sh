#!/bin/bash
# Fetch the three upstream game repositories and SDL2 at pinned revisions.
# Sources are kept outside this repo (see .gitignore) so the Android-port
# repository stays small and focused on patches / glue / build scripts.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=upstream.conf
source "${ROOT}/scripts/upstream.conf"

DEST="${ROOT}/upstream"
mkdir -p "${DEST}"

fetch_pinned() {
    local name="$1" url="$2" ref="$3"
    local dir="${DEST}/${name}"

    if [ -d "${dir}/.git" ]; then
        echo "[fetch-upstream] ${name}: existing clone, fetching ${ref}"
        git -C "${dir}" fetch --depth 1 origin "${ref}" || \
            git -C "${dir}" fetch origin
    else
        # Partial, shallow clone: CI only needs the pinned tree, not history.
        echo "[fetch-upstream] ${name}: cloning ${url} @ ${ref}"
        git clone --no-checkout --depth 1 --filter=blob:none "${url}" "${dir}"
        git -C "${dir}" fetch --depth 1 origin "${ref}"
    fi
    git -C "${dir}" checkout --force "${ref}"
    git -C "${dir}" reset --hard "${ref}"
    echo "[fetch-upstream] ${name}: $(git -C "${dir}" rev-parse --short HEAD)"
}

fetch_pinned "OneLife"      "${UPSTREAM_ONELIFE_URL}"  "${UPSTREAM_ONELIFE_REF}"
fetch_pinned "OneLifeData7" "${UPSTREAM_DATA7_URL}"   "${UPSTREAM_DATA7_REF}"
fetch_pinned "minorGems"    "${UPSTREAM_GEMS_URL}"    "${UPSTREAM_GEMS_REF}"
fetch_pinned "SDL2"         "${SDL2_URL}"             "${SDL2_REF}"
fetch_pinned "sdl12-compat" "${SDL12_COMPAT_URL}"      "${SDL12_COMPAT_REF}"

echo "[fetch-upstream] done. Sources under ${DEST}"
