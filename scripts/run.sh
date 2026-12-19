#!/usr/bin/env bash
# 编译并运行单个 MPI C++ 源文件（传入文件名）。
# 用法: scripts/run.sh <文件名.cpp> [进程数，默认 4] [输出名，默认取源文件名去掉 .cpp]
# 例:   ./scripts/run.sh src/ghost_cell.cpp
#       ./scripts/run.sh ghost_cell.cpp 8
#       ./scripts/run.sh src/ghost_cell.cpp 4 ghostcell

set -euo pipefail

usage() {
    echo "用法: $(basename "$0") <文件名.cpp> [进程数，默认 4] [输出名]" >&2
    echo "例:   $(basename "$0") src/ghost_cell.cpp 4" >&2
}

if (($# < 1 || $# > 3)); then
    usage
    exit 2
fi

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
input="$1"
np="${2:-4}"

if [[ ! "$np" =~ ^[1-9][0-9]*$ ]]; then
    echo "进程数必须是正整数: $np" >&2
    exit 2
fi

# 支持绝对路径、当前目录下的相对路径，以及直接写 src/ 下的文件名。
if [[ "$input" = /* ]]; then
    src="$input"
elif [[ -f "$input" ]]; then
    src="$(cd "$(dirname "$input")" && pwd)/$(basename "$input")"
elif [[ -f "$ROOT/src/$input" ]]; then
    src="$ROOT/src/$input"
else
    src="$input"
fi

if [[ ! -f "$src" ]]; then
    echo "找不到源文件: $input" >&2
    exit 1
fi
if [[ "$src" != *.cpp ]]; then
    echo "只接受 .cpp 源文件: $input" >&2
    exit 1
fi

base="$(basename "$src" .cpp)"
out="${3:-$base}"
if [[ -z "$out" || "$out" == */* ]]; then
    echo "输出名不能为空，也不能包含路径分隔符: $out" >&2
    exit 2
fi
cd "$ROOT"

echo "+ mpicxx -std=c++17 -g -O0 -Wall $src -o $out"
mpicxx -std=c++17 -g -O0 -Wall "$src" -o "$out"

echo "+ mpirun -np $np ./$out | tee $out.out"
mpirun -np "$np" "./$out" | tee "$out.out"
