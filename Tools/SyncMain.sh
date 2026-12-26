#!/bin/sh
# Git for Windows supplies sh. Only update a clean main on the official remote.
set -eu
local_only() {
    echo "Skyfront bleibt lokal: $1"
    exit 0
}

[ "$(git symbolic-ref --quiet --short HEAD || :)" = main ] || local_only "anderer Branch oder Commit."
case "$(git remote get-url origin 2>/dev/null || :)" in
    https://github.com/lyrvex/ProjectSkyfront|https://github.com/lyrvex/ProjectSkyfront.git|git@github.com:lyrvex/ProjectSkyfront.git) ;;
    *) local_only "origin ist nicht das Skyfront-Projekt." ;;
esac
for state in MERGE_HEAD REBASE_HEAD rebase-merge rebase-apply CHERRY_PICK_HEAD REVERT_HEAD BISECT_START; do
    [ ! -e "$(git rev-parse --git-path "$state")" ] || local_only "Git-Vorgang noch offen."
done
changes=$(git status --porcelain --untracked-files=normal)
[ -z "$changes" ] || local_only "eigene Dateien oder Aenderungen gefunden."

export GIT_TERMINAL_PROMPT=0 GCM_INTERACTIVE=never
echo "Skyfront sucht auf GitHub nach Updates ..."
if ! git -c http.lowSpeedLimit=100 -c http.lowSpeedTime=15 fetch --no-tags --no-recurse-submodules \
    https://github.com/lyrvex/ProjectSkyfront.git refs/heads/main:refs/remotes/origin/main; then
    local_only "Update nicht abrufbar."
fi
target=$(git rev-parse --verify 'refs/remotes/origin/main^{commit}')
if ! git merge-base --is-ancestor HEAD "$target"; then
    local_only "lokale Commits auf main. Bitte mit Codex pruefen."
fi
if [ "$(git rev-parse HEAD)" != "$target" ]; then
    git merge --ff-only --no-overwrite-ignore "$target"
fi
echo "Skyfront main: $(git rev-parse --short HEAD)"
