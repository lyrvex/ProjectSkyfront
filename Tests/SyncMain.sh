#!/usr/bin/env bash
# Offline Git fixture. The launcher fetch URL is mapped to a local repository.
set -euo pipefail
cd "$(dirname "$0")/.."
root=$PWD
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
export GIT_CONFIG_GLOBAL="$work/gitconfig" GIT_CONFIG_NOSYSTEM=1
git config --global user.name SkyfrontTest
git config --global user.email test@example.invalid
git init -q -b main "$work/source"
cd "$work/source"
mkdir Tools
cp "$root/Tools/SyncMain.sh" Tools/
echo old > version
git add .
git commit -qm base
git clone -q . "$work/PC clone"
git config --global url."$work/source".insteadOf https://github.com/lyrvex/ProjectSkyfront.git
echo new > version
git commit -qam update
cd "$work/PC clone"
sync_main() { git -c 'alias.skyfront-sync=!sh Tools/SyncMain.sh' skyfront-sync; }
sync_main
[[ $(cat version) == old ]]
git remote set-url origin git@github.com:lyrvex/ProjectSkyfront.git
git switch -qc feature
sync_main
[[ $(cat version) == old ]]
git switch -q main
echo local > version
sync_main
[[ $(cat version) == local ]]
git restore version
touch own-file
sync_main
[[ $(cat version) == old ]]
mv own-file "$work/"
sync_main
[[ $(cat version) == new ]]
[[ $(git rev-parse HEAD) == "$(git rev-parse origin/main)" ]]
sync_main
echo pc > version
git commit -qam local
echo upstream > "$work/source/version"
git -C "$work/source" commit -qam upstream
sync_main
[[ $(cat version) == pc ]]
mv "$work/source" "$work/unavailable"
sync_main
[[ $(cat version) == pc ]]
echo "SyncMain OK"
