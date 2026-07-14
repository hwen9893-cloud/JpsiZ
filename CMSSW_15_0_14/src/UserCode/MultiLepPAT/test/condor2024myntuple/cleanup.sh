#!/bin/bash
# 一键清除由 generateFolder.sh 生成的所有作业目录
# 用法:
#   bash cleanup.sh          -- 交互确认后删除
#   bash cleanup.sh --dry-run -- 仅列出将被删除的目录，不实际删除
#   bash cleanup.sh --force  -- 不询问直接删除

set -euo pipefail

JOBDIRS_FILE="jobdirs.txt"

DRY_RUN=false
FORCE=false
for arg in "$@"; do
    case "$arg" in
        --dry-run) DRY_RUN=true ;;
        --force)   FORCE=true ;;
        *)
            echo "未知参数: $arg"
            echo "用法: bash $0 [--dry-run | --force]"
            exit 1
            ;;
    esac
done

if [ ! -f "${JOBDIRS_FILE}" ]; then
    echo "未找到 ${JOBDIRS_FILE}，无需清除作业目录。"
    exit 0
fi

targets=()
while IFS= read -r jobDir; do
    [ -z "${jobDir}" ] && continue
    if [ -e "${jobDir}" ]; then
        targets+=("${jobDir}")
    fi
done < "${JOBDIRS_FILE}"

if [ ${#targets[@]} -eq 0 ]; then
    echo "未找到任何作业目录，无需清除。"
    exit 0
fi

echo "========================================"
echo "  以下目录将被删除 (共 ${#targets[@]} 个):"
echo "========================================"
for dir in "${targets[@]}"; do
    echo "  ${dir}"
done
echo "========================================"

if $DRY_RUN; then
    echo "[dry-run 模式] 未执行任何删除操作。"
    exit 0
fi

if ! $FORCE; then
    read -r -p "确认删除以上所有目录？[y/N] " answer
    case "$answer" in
        [yY][eE][sS]|[yY]) ;;
        *)
            echo "已取消。"
            exit 0
            ;;
    esac
fi

for dir in "${targets[@]}"; do
    rm -rf "${dir}"
    echo "已删除: ${dir}"
done

echo "========================================"
echo "  清除完成，共删除 ${#targets[@]} 个目录。"
echo "  (filelists/ 与 jobdirs.txt 保留，可重新 generateFolder.sh 覆盖)"
echo "========================================"
