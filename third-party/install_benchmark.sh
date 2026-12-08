#!/bin/bash

set -euo pipefail

cd "$(dirname "$0")"

# fetch source for header-only use of benchmark/src/cycleclock.h
# link against system Google Benchmark (e.g., apt libbenchmark-dev)
# adapted from https://stackoverflow.com/a/43136160
mkdir benchmark && cd benchmark
git init
git remote add origin https://github.com/google/benchmark
git fetch --depth 1 origin 37177a84b7e8d33696ea1e1854513cb0de3b4dc3
git checkout FETCH_HEAD

# verify checked-out commit
git rev-parse HEAD
