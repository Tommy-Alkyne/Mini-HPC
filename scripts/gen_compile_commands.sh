#!/usr/bin/env bash
# 生成 compile_commands.json：include 路径取自 `mpicxx --showme:compile`，
# 与 tasks.json 的构建参数保持一致；新增 .cpp 后重跑本脚本即可刷新。
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

MPI_FLAGS="$(mpicxx --showme:compile)"

python3 - "$ROOT" "$MPI_FLAGS" <<'PY'
import json
import os
import sys

root, mpi_flags = sys.argv[1], sys.argv[2]
objdir = "/tmp/mini-hpc-obj"
os.makedirs(objdir, exist_ok=True)

src_dir = os.path.join(root, "src")
sources = sorted(f for f in os.listdir(src_dir) if f.endswith(".cpp"))

db = []
for name in sources:
    src = os.path.join("src", name)
    obj = os.path.join(objdir, name[:-4] + ".o")
    db.append({
        "directory": root,
        "file": src,
        "command": f"mpicxx -std=c++17 -g -O0 -Wall -c {src} -o {obj} {mpi_flags}",
    })

with open(os.path.join(root, "compile_commands.json"), "w", encoding="utf-8") as fh:
    json.dump(db, fh, indent=2, ensure_ascii=False)
    fh.write("\n")

print(f"wrote compile_commands.json ({len(db)} entries)")
PY
