#!/bin/bash
# Lay the bundled runtime data tree out under the APK assets directory so the
# Java AssetExtractor can copy it into filesDir on first launch.
#
# Layout matches the game's working-directory expectations (see
# AndroidFiles.cpp): Data7 world content at the asset root, gameSource UI
# art / languages / default settings beside it.
#
# By default files are copied. Set ASSETS_USE_SYMLINKS=1 to symlink instead
# (local development only; aapt2/AssetExtractor should use real files in a
# shipping build).
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DATA7="${ROOT}/upstream/OneLifeData7"
GAMESRC="${ROOT}/upstream/OneLife/gameSource"
ASSETS="${ROOT}/android/app/src/main/assets"

mkdir -p "${ASSETS}"

# World content shipped in OneLifeData7.
DATA7_DIRS=( animations categories faces ground music objects overlays scenes sounds sprites transitions )
# Client-side content shipped alongside the game source.
GAMESRC_DIRS=( graphics languages otherSounds settings )

install_entry() {
    local src="$1"
    local dst="$2"
    if [ ! -e "${src}" ]; then
        echo "[link-assets] warning: source missing: ${src}" >&2
        return
    fi
    rm -rf "${dst}"
    if [ "${ASSETS_USE_SYMLINKS:-0}" = "1" ]; then
        ln -sfn "${src}" "${dst}"
    else
        cp -a "${src}" "${dst}"
    fi
}

for d in "${DATA7_DIRS[@]}"; do
    install_entry "${DATA7}/${d}" "${ASSETS}/${d}"
done

for d in "${GAMESRC_DIRS[@]}"; do
    install_entry "${GAMESRC}/${d}" "${ASSETS}/${d}"
done

# Loose top-level files the game opens from the working directory.
install_entry "${GAMESRC}/reverbImpulseResponse.aiff" "${ASSETS}/reverbImpulseResponse.aiff"
install_entry "${GAMESRC}/wordList.txt"                "${ASSETS}/wordList.txt"
install_entry "${DATA7}/dataVersionNumber.txt"        "${ASSETS}/dataVersionNumber.txt"

echo "[link-assets] assets staged under ${ASSETS}"
