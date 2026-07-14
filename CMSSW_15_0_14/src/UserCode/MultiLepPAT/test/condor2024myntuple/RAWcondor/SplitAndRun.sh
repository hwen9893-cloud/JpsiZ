#!/bin/bash
# 在给定的作业目录内执行：
#   1. 从 FILELIST 读取 ROOT 文件路径（由 generateFolder.sh 从 filelist.txt 拆分）
#   2. 按 number 个文件一批，生成 runJobs_N.C / Run_N.sh / runOnCondor_N
#   3. 依次提交所有批次到 HTCondor
#
# 占位符（由 generateFolder.sh 的 sed 替换）：
#   FILELISTPATH → 该作业类别对应的文件列表，如 ../filelists/2024B_PromptReco-v1_Muon0.txt

FILELIST="FILELISTPATH"

number=20   # 每批次包含的文件数
i=0

transfer_files="../myntuple.h,../myntuple.C"

write_runjobs() {
    local jobNb=$1
    shift
    local -a batch_files=("$@")
    local out="runJobs_${jobNb}.C"

    {
        sed -n '1,11p' runJobs.C
        for fp in "${batch_files[@]}"; do
            printf '    chain->Add("%s");\n' "${fp}"
        done
        sed -n '13,$p' runJobs.C
    } | sed "s/NUMBER/${jobNb}/g" > "${out}"
}

if [ ! -f "${FILELIST}" ]; then
    echo "[错误] 文件列表不存在: ${FILELIST}"
    exit 1
fi

rootfiles=()
while IFS= read -r line; do
    [ -z "${line}" ] && continue
    rootfiles+=("${line}")
done < <(grep -v '^[[:space:]]*$' "${FILELIST}" | sort)

if [ ${#rootfiles[@]} -eq 0 ]; then
    echo "[警告] 文件列表为空: ${FILELIST}"
    exit 0
fi

echo "共 ${#rootfiles[@]} 个 ROOT 文件（来源: ${FILELIST}），每批 ${number} 个..."

batch=()
for filepath in "${rootfiles[@]}"; do
    batch+=("${filepath}")
    if [ ${#batch[@]} -eq ${number} ]; then
        ((i++))
        jobNb=${i}
        write_runjobs "${jobNb}" "${batch[@]}"

        scriptName="Run_${jobNb}.sh"
        condorScriptName="runOnCondor_${jobNb}"
        jobCScript="runJobs_${jobNb}.C"

        sed "s-FILENAME-${jobCScript}-" Run.sh > "${scriptName}"
        chmod +x "${scriptName}"
        sed -e "s/SCRIPT/${scriptName}/" \
            -e "s-COMMAND-${transfer_files}-"  \
            -e "s/JOBC/${jobCScript}/"  \
            -e "s/NUMBER/${jobNb}/g"    \
            runOnCondor > "${condorScriptName}"

        echo "已生成: ${condorScriptName}  (首个文件: $(basename "${batch[0]}"), ${#batch[@]} 个文件)"
        batch=()
    fi
done

if [ ${#batch[@]} -gt 0 ]; then
    ((i++))
    jobNb=${i}
    write_runjobs "${jobNb}" "${batch[@]}"

    scriptName="Run_${jobNb}.sh"
    condorScriptName="runOnCondor_${jobNb}"
    jobCScript="runJobs_${jobNb}.C"

    sed "s-FILENAME-${jobCScript}-" Run.sh > "${scriptName}"
    chmod +x "${scriptName}"
    sed -e "s/SCRIPT/${scriptName}/" \
        -e "s-COMMAND-${transfer_files}-"  \
        -e "s/JOBC/${jobCScript}/"  \
        -e "s/NUMBER/${jobNb}/g"    \
        runOnCondor > "${condorScriptName}"

    echo "已生成: ${condorScriptName}  (首个文件: $(basename "${batch[0]}"), ${#batch[@]} 个文件)"
fi

if [ ${i} -eq 0 ]; then
    echo "[警告] 未生成任何作业。"
    exit 0
fi

echo "共生成 ${i} 个批次，开始提交..."
for condorScriptName in runOnCondor_*; do
    echo "提交: ${condorScriptName}"
    condor_submit "${condorScriptName}"
done
