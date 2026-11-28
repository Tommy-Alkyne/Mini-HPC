#!/usr/bin/env bash
# 用 mpicxx 构建 src/*.cpp，可执行文件输出到仓库根目录（与现有 hello/communication 布局一致）。
# 单个文件失败不中断其余文件，最后以非零退出码汇报失败数量。
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

shopt -s nullglob
files=(src/*.cpp)
if ((${#files[@]} == 0)); then
    echo "src/ 下没有 .cpp 文件" >&2
    exit 1
fi

failed=()
for f in "${files[@]}"; do
    base="$(basename "$f" .cpp)"
    if mpicxx -std=c++17 -g -O0 -Wall "$f" -o "$base"; then
        echo "built  $base"
    else
        echo "FAILED $base" >&2
        failed+=("$base")
    fi
done

if ((${#failed[@]})); then
    echo "构建失败: ${failed[*]}" >&2
    exit 1
fi
