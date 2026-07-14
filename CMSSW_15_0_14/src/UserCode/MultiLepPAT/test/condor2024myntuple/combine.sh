#!/bin/bash
# 合并各作业目录的 Condor 输出文本文件
# 作业目录列表由 generateFolder.sh 写入 jobdirs.txt

set -euo pipefail

JOBDIRS_FILE="jobdirs.txt"
OUTDIR="$(pwd)/filecombined"

if [ ! -f "${JOBDIRS_FILE}" ]; then
    echo "[错误] 找不到 ${JOBDIRS_FILE}，请先运行 bash generateFolder.sh"
    exit 1
fi

mkdir -p "${OUTDIR}"

while IFS= read -r jobDir; do
    [ -z "${jobDir}" ] && continue
    if [ ! -d "${jobDir}" ]; then
        echo "[警告] 目录不存在，跳过: ${jobDir}"
        continue
    fi
    cd "${jobDir}" || { echo "[错误] 无法进入目录: ${jobDir}"; exit 1; }
    echo "开始合并: ${jobDir}"
    cat output_*signal1.txt >> "${OUTDIR}/signal1_${jobDir}.txt" 2>/dev/null || true
    cat output_*signal2.txt >> "${OUTDIR}/signal2_${jobDir}.txt" 2>/dev/null || true
    echo "完成合并: ${jobDir}"
    cd ..
done < "${JOBDIRS_FILE}"

echo "合并所有 signal1 → ${OUTDIR}/signal1_ALL.txt"
cat "${OUTDIR}"/signal1_*.txt > "${OUTDIR}/signal1_ALL.txt" 2>/dev/null || echo "[警告] 无 signal1 文件"

echo "合并所有 signal2 → ${OUTDIR}/signal2_ALL.txt"
cat "${OUTDIR}"/signal2_*.txt > "${OUTDIR}/signal2_ALL.txt" 2>/dev/null || echo "[警告] 无 signal2 文件"

echo "全部完成。"
