#! /usr/bin/env bash

if [[ "$EUID" -ne 0 ]]; then
  echo "This script must be run as root"
  exit 1
fi

set -x -e

# Necessary packages to build perf
apt install -y \
    pkg-config \
    flex \
    bison \
    libtraceevent-dev

# Packages to have all perf's capabilities
apt install -y \
    libunwind8-dev \
    libdwarf-dev \
    libelf-dev \
    libdw-dev \
    systemtap-sdt-dev \
    libssl-dev \
    libslang2-dev \
    binutils-dev \
    libzstd-dev \
    libbabeltrace-dev \
    libiberty-dev \
    libnuma-dev \
    libcap-dev

# Packages for perf's runtime
apt install -y \
    libunwind8 \
    libdwarf1 \
    libelf1 \
    libdw1 \
    systemtap \
    libslang2 \
    binutils \
    libzstd1 \
    libbabeltrace1 \
    libnuma1 \
    libcap2

pushd .

WORK_DIR=`mktemp -d`
cd "$WORK_DIR"

# Building perf
# Fetching from master is considered harmful, but it works for most of the cases
# and even fixes some others
git clone --depth 1 --branch master --single-branch https://github.com/torvalds/linux.git
cd linux/tools/perf
NO_JEVENTS=1 make

# Installing perf in local system packages
make DESTDIR=/usr/local install

# Installing man pages for perf
# NO_JEVENTS=1 make install-man

rm -rf "$WORK_DIR"

popd

# Smoke test
perf --version

