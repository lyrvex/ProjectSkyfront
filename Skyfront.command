#!/bin/bash
set -eu

fail() {
    printf '\nSkyfront konnte nicht starten. %s\n' "$1" >&2
    if [[ -t 0 ]]; then
        read -r -p "Zum Schließen Enter drücken." || true
    fi
    exit 1
}

cd "$(dirname "$0")" || fail "Projektordner fehlt."
project="$PWD/Unreal/Skyfront/Skyfront.uproject"
[[ -f "$project" ]] || fail "Skyfront.command muss im vollständigen Projektordner liegen."

ue="${UE_ROOT:-/Users/Shared/Epic Games/UE_5.7}"
if [[ -z "${UE_ROOT:-}" && ! -d "$ue" ]]; then
    ue="/Applications/Epic Games/UE_5.7"
fi
build="$ue/Engine/Build/BatchFiles/Mac/Build.sh"
editor="$ue/Engine/Binaries/Mac/UnrealEditor.app/Contents/MacOS/UnrealEditor"
[[ -f "$build" && -x "$editor" ]] || fail "Unreal Engine 5.7 fehlt. Bei eigener Installation UE_ROOT setzen (siehe README)."
xcodebuild -version >/dev/null 2>&1 || fail "Xcode installieren, öffnen und als aktive Entwicklerumgebung auswählen."

printf 'Skyfront wird für macOS kompiliert. Der erste Start kann länger dauern.\n'
/bin/bash "$build" SkyfrontEditor Mac Development "-Project=$project" -WaitMutex || fail "Kompilierung fehlgeschlagen. Siehe Meldungen oben."
printf 'Skyfront startet.\n'
"$editor" "$project" -game -windowed -ResX=1280 -ResY=720 -NoSplash -NoSound -NoLiveCoding || fail "Unreal wurde mit einem Fehler beendet. Siehe Unreal/Skyfront/Saved/Logs."
