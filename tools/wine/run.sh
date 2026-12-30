#!/bin/sh
# Runs a program for Windows in a container, which has no network, no privileges and no folder
# of this computer. It writes what the program writes and ends with its exit code.
#
#   docker build --tag compiler-cpp-wine tools/wine
#   tools/wine/run.sh program.exe [argument]...

set -eu
program=$1
shift
# Without --pull never, Docker would look for an image with this name on the Internet.
exec docker run --rm --interactive --pull never --network none --cap-drop ALL \
    --security-opt no-new-privileges --memory 1g --memory-swap 1g --pids-limit 128 --cpus 1 \
    compiler-cpp-wine "$@" < "$program"
