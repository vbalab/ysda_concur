#! /usr/bin/env bash

if [[ "$EUID" -eq 0 ]]; then
  echo "This script must be run as normal user"
  exit 1
fi

set -x -e

pushd .

HOME_DIR="$HOME"
FLAMEGRAPH_NAME="FlameGraph"
FLAMEGRAPH_DIR="$HOME_DIR/$FLAMEGRAPH_NAME"

cd "$HOME_DIR"

# Create /home/{user}/bin. It is automatically added in $PATH
mkdir -p "$HOME_DIR/bin"

git clone https://github.com/brendangregg/FlameGraph.git "$FLAMEGRAPH_NAME"

ln -s "$FLAMEGRAPH_DIR/stackcollapse.pl"             "$HOME_DIR/bin/stackcollapse"
ln -s "$FLAMEGRAPH_DIR/stackcollapse-perf.pl"        "$HOME_DIR/bin/stackcollapse-perf"
ln -s "$FLAMEGRAPH_DIR/stackcollapse-pmc.pl"         "$HOME_DIR/bin/stackcollapse-pmc"
ln -s "$FLAMEGRAPH_DIR/stackcollapse-stap.pl"        "$HOME_DIR/bin/stackcollapse-stap"
ln -s "$FLAMEGRAPH_DIR/stackcollapse-instruments.pl" "$HOME_DIR/bin/stackcollapse-instruments"
ln -s "$FLAMEGRAPH_DIR/stackcollapse-vtune.pl"       "$HOME_DIR/bin/stackcollapse-vtune"
ln -s "$FLAMEGRAPH_DIR/stackcollapse-gdb.pl"         "$HOME_DIR/bin/stackcollapse-gdb"
ln -s "$FLAMEGRAPH_DIR/stackcollapse-wcp.pl"         "$HOME_DIR/bin/stackcollapse-wcp"
ln -s "$FLAMEGRAPH_DIR/flamegraph.pl"                "$HOME_DIR/bin/flamegraph"

popd

