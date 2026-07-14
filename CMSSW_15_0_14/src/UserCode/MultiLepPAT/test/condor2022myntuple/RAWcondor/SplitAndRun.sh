#!/bin/bash
# 在给定的 (ERADIR, MUON) 作业目录内执行：
#   1. 用 find 递归收集所有 ROOT 文件（自动穿透时间戳目录和块子目录）
#   2. 按 number 个文件一批，生成 runJobs_N.C / Run_N.sh / runOnCondor_N
#   3. 依次提交所有批次到 HTCondor
#
# 占位符（由 generateFolder.sh 的 sed 替换）：
#   ERADIR   → era 目录名，如 2023B_v1
#   ERAMINI  → RUN3MINI 前缀，如 2023Bver1
#   MUON     → Muon 流名称，如 Muon0
#   MUONNUM  → Muon 流编号纯数字，如 0（由 generateFolder.sh 替换，此处不再出现）

BASE="/eos/user/h/hwen/miniAOD_hwen/MINI2023"

# 路径拼接：
#   ERADIR/MUON/MUON/RUN3MINI_ERAMINIMUON/<timestamp>/0000/
#   例：2023B_v1/Muon0/Muon0/RUN3MINI_2023Bver1Muon0/260505_132135/0000/
MASSDIR="${BASE}/ERADIR/MUON/MUON/RUN3MINI_ERAMINIMUON"

number=20   # 每批次包含的文件数
j=0
i=0

# Only transfer source files. The pre-compiled myntuple_C.so is NOT included:
# it was built on el8 and links against libssl.so.1.1 which does not exist on
# el9 worker nodes. runJobs.C now calls gROOT->ProcessLine(".L myntuple.C++")
# so ACLiC compiles a fresh, OS-compatible .so on the worker at run time.
command="../myntuple.h,../myntuple.C"

if [ ! -d "${MASSDIR}" ]; then
    echo "[错误] 数据目录不存在或不可访问: ${MASSDIR}"
    exit 1
fi

REAL_MASSDIR=$(readlink -f "${MASSDIR}")
if [ "${REAL_MASSDIR}" != "${MASSDIR}" ]; then
    echo "[信息] 软链接已解析: ${MASSDIR}"
    echo "       → 真实路径:   ${REAL_MASSDIR}"
fi

mapfile -t rootfiles < <(find "${REAL_MASSDIR}" -name 'mymultilep_*.root' -type f | sort)

if [ ${#rootfiles[@]} -eq 0 ]; then
    echo "[警告] 未找到任何 .root 文件: ${REAL_MASSDIR}"
    exit 0
fi

echo "共找到 ${#rootfiles[@]} 个 ROOT 文件，每批 ${number} 个..."

for filepath in "${rootfiles[@]}"; do
    k=$((j % number))
    if [ ${k} -eq 0 ]; then
        ((i++))
        jobNb=${i}
        jobCScript="runJobs_${jobNb}.C"
        scriptName="Run_${jobNb}.sh"
        condorScriptName="runOnCondor_${jobNb}"

        sed "12i\\    chain->Add(\"${filepath}\");" runJobs.C \
            | sed "s/NUMBER/${jobNb}/g" > "${jobCScript}"

        sed "s-FILENAME-${jobCScript}-" Run.sh > "${scriptName}"
        chmod +x "${scriptName}"
        sed -e "s/SCRIPT/${scriptName}/" \
            -e "s-COMMAND-${command}-"  \
            -e "s/JOBC/${jobCScript}/"  \
            -e "s/NUMBER/${jobNb}/g"    \
            runOnCondor > "${condorScriptName}"

        echo "已生成: ${condorScriptName}  (首个文件: $(basename "${filepath}"))"
    else
        sed -i "12i\\    chain->Add(\"${filepath}\");" "${jobCScript}"
    fi
    ((j++))
done

if [ ${i} -eq 0 ]; then
    echo "[警告] 未生成任何作业。"
    exit 0
fi

echo "共生成 ${i} 个批次，开始提交..."
for condorScriptName in $(ls runOnCondor_*); do
    echo "提交: ${condorScriptName}"
    condor_submit "${condorScriptName}"
done
