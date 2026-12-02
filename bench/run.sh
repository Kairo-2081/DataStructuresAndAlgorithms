#!/usr/bin/env bash
# Builds and runs the AVL tree benchmark: nanoseconds per insert, find and erase at 10k, 100k
# and 1M keys, next to std::set. Median of 3 runs (pass a number for more: ./bench/run.sh 5).
set -euo pipefail
cd "$(dirname "$0")"
g++ -O2 -std=c++17 avl_bench.cpp -o /tmp/avl_bench
echo "g++ $(g++ -dumpfullversion), -O2"
echo "CPU: $(sed -n 's/^model name\s*: //p' /proc/cpuinfo 2>/dev/null | head -1)"
/tmp/avl_bench "${1:-3}"
