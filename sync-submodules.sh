#!/bin/sh

set -e

SHORKCOMMON_URL="https://github.com/SharktasticA/shorkcommon"
SHORKCOMMON_COMMIT="6ea055ddd744e12e5dfa35ff62b60e9dce8f4c3f"
CPUINFO_DS_URL="https://github.com/SharktasticA/cpuinfo-ds"
CPUINFO_DS_COMMIT="6a9e45538c5714179e7e35cd7bb35b998e346578"

sync_dir()
{
    DIR="$1"
    URL="$2"
    COMMIT="$3"

    TARBALL="$(mktemp)"
    trap 'rm -f "$TARBALL"' EXIT
    wget -O "$TARBALL" "$URL/archive/$COMMIT.tar.gz"

    rm -rf "$DIR"
    mkdir -p "$DIR"
    tar -xzf "$TARBALL" -C "$DIR" --strip-components=1
    echo "$COMMIT" > "$DIR/.commit"

    rm -f "$TARBALL"
    trap - EXIT
}

if [ -e .git ]; then
    git submodule update --init shorkcommon cpuinfo-ds
else
    sync_dir shorkcommon "$SHORKCOMMON_URL" "$SHORKCOMMON_COMMIT"
    sync_dir cpuinfo-ds "$CPUINFO_DS_URL" "$CPUINFO_DS_COMMIT"
fi
