#!/bin/sh

set -e

SHORKCOMMON_URL="https://github.com/SharktasticA/shorkcommon"
SHORKCOMMON_COMMIT="273f82435a10ede8cb2cf1a5e7383b09dbb0a9ec"
CPUINFO_DS_URL="https://github.com/SharktasticA/cpuinfo-ds"
CPUINFO_DS_COMMIT="5c8a403be8dd1a9b2c6f382121f045cec1a80b76"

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
