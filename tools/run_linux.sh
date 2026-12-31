#!/usr/bin/env bash
# Opens Portable Justice on Linux, with the Proton that Steam installed. Steam does not have to be open.
#
#   tools/run_linux.sh FOLDER [game.iso]     FOLDER: the one with PortableJustice.exe
#
# Without the image, the game uses the one in FOLDER/recompdata/settings.txt. The files of Proton go to FOLDER/proton.
#   GPU=name    uses the graphics card with this in its name (such as GPU=NVIDIA); the game needs one with rasterizer ordered views
#   LOG=1       writes the log of Proton to FOLDER/proton
set -euo pipefail
[[ $# -ge 1 && -f "$1/PortableJustice.exe" ]] || { sed -n '4,9s/^# \{0,1\}//p' "$0" >&2; exit 2; }
here="$(readlink -f "$1")"

for steam in "$HOME/.local/share/Steam" "$HOME/.steam/steam" "$HOME/snap/steam/common/.local/share/Steam" "$HOME/.var/app/com.valvesoftware.Steam/data/Steam"; do
  proton="$steam/steamapps/common/Proton - Experimental/proton" runtime="$steam/steamapps/common/SteamLinuxRuntime_4/_v2-entry-point"
  [[ -x "$proton" && -x "$runtime" ]] && break
  proton=
done
[[ -n "$proton" ]] || { echo "Install \"Proton Experimental\" and \"Steam Linux Runtime 4.0\" in Steam (Library, Tools)." >&2; exit 1; }

export STEAM_COMPAT_CLIENT_INSTALL_PATH="$steam" STEAM_COMPAT_DATA_PATH="$here/proton" SteamAppId=0 SteamGameId=0
export PROTON_USE_WOW64=1                      # the 32-bit game with the 64-bit drivers: nothing for i386 has to be installed
export WINEDLLOVERRIDES="d3d11=n;dxgi=n"       # DXVK
# Without this, the card waits for each draw before the next one. The shaders already keep the order of the pixels (Overlap, in d3d11_backend.cpp).
export DXVK_CONFIG="${DXVK_CONFIG:-d3d11.relaxedGraphicsBarriers=True}"
export DXVK_LOG_PATH=none PRESSURE_VESSEL_FILESYSTEMS_RW="$here"
mkdir -p "$STEAM_COMPAT_DATA_PATH"
[[ -z "${GPU:-}" ]] || export DXVK_FILTER_DEVICE_NAME="$GPU"
[[ "${LOG:-}" != 1 ]] || export PROTON_LOG=1 PROTON_LOG_DIR="$STEAM_COMPAT_DATA_PATH"

game=()
if [[ $# -ge 2 ]]; then
  image="$(readlink -e "$2")" || { echo "Could not find $2" >&2; exit 1; }
  export PRESSURE_VESSEL_FILESYSTEMS_RO="$(dirname "$image")"
  game=(--game "Z:${image//\//\\}")            # Z: is the root of Linux
fi
cd "$here"
run() { "$runtime" --verb=waitforexitandrun -- "$proton" "$@"; }
# The first time, "run" makes the prefix. It also asks for the Steam client, which is not needed, so the game itself goes straight to Wine.
[[ -f "$STEAM_COMPAT_DATA_PATH/version" ]] || run run wineboot >/dev/null 2>&1 || true
run runinprefix "$here/PortableJustice.exe" "${game[@]}"
