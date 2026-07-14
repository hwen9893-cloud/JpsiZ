#!/bin/bash
# 将各作业目录中的分批输出文件合并为两个总文件
# Era 数组和 NMUON 需与 generateFolder.sh 保持一致

Era=("2023B_v1" "2023C_v1" "2023C_v2" "2023C_v3" "2023C_v4" "2023D_v1" "2023D_v2")
NMUON=2
OUTDIR="$(pwd)/filecombined"

mkdir -p "${OUTDIR}"

# 第一步：按 (Era, Muon) 分别合并各批次输出
for ((i=0; i<${#Era[@]}; i++)); do
    for ((j=0; j<NMUON; j++)); do
        eraShort="${Era[$i]//_v/v}"
        jobDir="${eraShort}Mu${j}"
        if [ ! -d "${jobDir}" ]; then
            echo "[警告] 目录不存在，跳过: ${jobDir}"
            continue
        fi
        cd "${jobDir}" || { echo "[错误] 无法进入目录: ${jobDir}"; exit 1; }
        echo "开始合并: ${jobDir}"
        cat output_*signal1.txt >> "${OUTDIR}/signal1_${jobDir}.txt"
        cat output_*signal2.txt >> "${OUTDIR}/signal2_${jobDir}.txt"
        echo "完成合并: ${jobDir}"
        cd ..
    done
done

# 第二步：将所有分文件合并为两个总文件
echo "合并所有 signal1 → ${OUTDIR}/signal1_ALL.txt"
cat "${OUTDIR}"/signal1_*.txt > "${OUTDIR}/signal1_ALL.txt"

echo "合并所有 signal2 → ${OUTDIR}/signal2_ALL.txt"
cat "${OUTDIR}"/signal2_*.txt > "${OUTDIR}/signal2_ALL.txt"

echo "全部完成。"
