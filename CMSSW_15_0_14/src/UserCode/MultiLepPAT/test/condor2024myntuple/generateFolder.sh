#!/bin/bash
# 从 filelist.txt 自动识别 (era, Muon) 类别，生成 Condor 作业目录。
#
# 输入路径格式（每行一个 ROOT 文件）：
#   /eos/user/h/hwen/miniAOD_hwen/MINI2024/<ERA>/<Muon>/<Muon>/RUN3MINI_.../.../mymultilep_*.root
#
# 对每个类别：
#   - 在 filelists/ 下写出过滤后的子列表
#   - 创建作业目录 <ERA>_<Muon>/（如 2024B_PromptReco-v1_Muon0）
#   - 将 SplitAndRun.sh 中的 FILELISTPATH 替换为子列表路径

set -euo pipefail

MAIN_FILELIST="filelist.txt"
FILELISTS_DIR="filelists"
JOBDIRS_FILE="jobdirs.txt"

if [ ! -f "${MAIN_FILELIST}" ]; then
    echo "[错误] 找不到 ${MAIN_FILELIST}，请将其放在项目根目录。"
    exit 1
fi

mkdir -p "${FILELISTS_DIR}"
: > "${JOBDIRS_FILE}"

categories=()
while IFS= read -r line; do
    categories+=("${line}")
done < <(awk -F'/' '{print $8"/"$9}' "${MAIN_FILELIST}" | sort -u)

if [ ${#categories[@]} -eq 0 ]; then
    echo "[错误] ${MAIN_FILELIST} 中未识别到任何 (ERA/Muon) 类别。"
    exit 1
fi

echo "从 ${MAIN_FILELIST} 识别到 ${#categories[@]} 个作业类别..."

for cat in "${categories[@]}"; do
    era="${cat%%/*}"
    muon="${cat##*/}"
    jobDir="${era}_${muon}"
    listFile="${FILELISTS_DIR}/${jobDir}.txt"

    awk -F'/' -v era="${era}" -v muon="${muon}" \
        '$8==era && $9==muon {print}' "${MAIN_FILELIST}" | sort > "${listFile}"

    nfiles=$(wc -l < "${listFile}" | tr -d ' ')
    if [ "${nfiles}" -eq 0 ]; then
        echo "[警告] 空列表，跳过: ${jobDir}"
        continue
    fi

    rm -rf "${jobDir}"
    cp -r RAWcondor "${jobDir}"
    sed "s|FILELISTPATH|../${listFile}|g" "${jobDir}/SplitAndRun.sh" \
        > "${jobDir}/SplitAndRun.sh.tmp"
    mv "${jobDir}/SplitAndRun.sh.tmp" "${jobDir}/SplitAndRun.sh"
    chmod +x "${jobDir}/SplitAndRun.sh"

    echo "${jobDir}" >> "${JOBDIRS_FILE}"
    echo "已创建: ${jobDir}  (${nfiles} 个文件 → ${listFile})"
done

echo ""
echo "作业目录生成完毕（共 $(wc -l < "${JOBDIRS_FILE}" | tr -d ' ') 个）。"
echo "  类别列表: ${JOBDIRS_FILE}"
echo "  下一步:   bash submit.sh"
