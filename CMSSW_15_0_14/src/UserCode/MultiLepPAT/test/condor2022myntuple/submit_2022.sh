#!/bin/bash
# 进入每个作业目录并运行 SplitAndRun.sh 提交 Condor 作业
# Era 数组需与 generateFolder_2022.sh 保持一致

Era=(
    "2022C_22Sep2023-v1"
    "2022D_22Sep2023-v1"
    "2022E_22Sep2023-v1"
    "2022F_19Dec2023-v1"
    "2022G_19Dec2023-v2"
)

for era in "${Era[@]}"; do
    eraShort="${era//_/}"
    eraShort="${eraShort//-/}"
    jobDir="${eraShort}"

    if [ ! -d "${jobDir}" ]; then
        echo "[警告] 目录不存在，跳过: ${jobDir}"
        continue
    fi
    cd "${jobDir}" || { echo "[错误] 无法进入目录: ${jobDir}"; exit 1; }
    echo "正在提交: ${jobDir}  (era: ${era})"
    ./SplitAndRun.sh >& "../log_${jobDir}"
    cd ..
done
