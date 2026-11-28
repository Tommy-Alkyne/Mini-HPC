#!/usr/bin/env bash
# 删除 src/*.cpp 对应的仓库根目录可执行文件（不删 .cpp 源码）。
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

shopt -s nullglob
count=0
for f in src/*.cpp; do
    base="$(basename "$f" .cpp)"
    if [[ -e "$base" ]]; then
        rm -f "$base"
        echo "removed $base"
        count=$((count + 1))
    fi
done
echo "cleaned ($count file(s))"
