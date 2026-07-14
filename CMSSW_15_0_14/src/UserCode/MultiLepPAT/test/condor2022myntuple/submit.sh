#!/bin/bash
# 进入每个作业目录并运行 SplitAndRun.sh 提交 Condor 作业
# Era 数组和 NMUON 需与 generateFolder.sh 保持一致

Era=("2023B_v1" "2023C_v1" "2023C_v2" "2023C_v3" "2023C_v4" "2023D_v1" "2023D_v2")
NMUON=2

for ((i=0; i<${#Era[@]}; i++)); do
    for ((j=0; j<NMUON; j++)); do
        eraShort="${Era[$i]//_v/v}"
        jobDir="${eraShort}Mu${j}"
        if [ ! -d "${jobDir}" ]; then
            echo "[警告] 目录不存在，跳过: ${jobDir}"
            continue
        fi
        cd "${jobDir}" || { echo "[错误] 无法进入目录: ${jobDir}"; exit 1; }
        echo "正在提交: ${jobDir}"
        ./SplitAndRun.sh >& "../log_${jobDir}"
        cd ..
    done
done
