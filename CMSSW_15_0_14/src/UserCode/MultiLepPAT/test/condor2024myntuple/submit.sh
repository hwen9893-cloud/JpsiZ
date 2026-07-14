#!/bin/bash
# 进入每个作业目录并运行 SplitAndRun.sh 提交 Condor 作业
# 作业目录列表由 generateFolder.sh 写入 jobdirs.txt

set -euo pipefail

JOBDIRS_FILE="jobdirs.txt"

if [ ! -f "${JOBDIRS_FILE}" ]; then
    echo "[错误] 找不到 ${JOBDIRS_FILE}，请先运行 bash generateFolder.sh"
    exit 1
fi

while IFS= read -r jobDir; do
    [ -z "${jobDir}" ] && continue
    if [ ! -d "${jobDir}" ]; then
        echo "[警告] 目录不存在，跳过: ${jobDir}"
        continue
    fi
    cd "${jobDir}" || { echo "[错误] 无法进入目录: ${jobDir}"; exit 1; }
    echo "正在提交: ${jobDir}"
    ./SplitAndRun.sh >& "../log_${jobDir}"
    cd ..
done < "${JOBDIRS_FILE}"
