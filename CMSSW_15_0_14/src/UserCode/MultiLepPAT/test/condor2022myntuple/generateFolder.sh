#!/bin/bash
# 根据 Era 数组（2023 各 era+version）和 Muon 流编号，
# 从 RAWcondor 模板批量生成作业目录。
#
# 新目录结构（每个 (ERA, j) 对应的输入路径）：
#   BASE/ERADIR/MuonN/MuonN/RUN3MINI_<ERAMINI>MuonN/<timestamp>/0000/
#   其中 ERADIR = 2023B_v1  ERAMINI = 2023Bver1（_v → ver）
#
# SplitAndRun.sh 中有四个占位符需要替换：
#   ERADIR   → era 目录名，如 2023B_v1
#   ERAMINI  → RUN3MINI 前缀，如 2023Bver1（_v → ver）
#   MUONNUM  → Muon 流编号纯数字，如 0
#   MUON     → Muon 流名称，如 Muon0
#
# 警告：MUONNUM 替换必须在 MUON 替换之前执行！
#   因为 "MUONNUM" 包含子串 "MUON"，若先替换 MUON，MUONNUM 会变成 Muon<j>NUM
#   导致第二步 sed 找不到 MUONNUM 而替换失败。
# 同理：ERAMINI 替换必须在 ERADIR 替换之前执行（ERAMINI 不含 ERADIR，但保持
#   长字符串优先的习惯）。

Era=("2023B_v1" "2023C_v1" "2023C_v2" "2023C_v3" "2023C_v4" "2023D_v1" "2023D_v2")
NMUON=2

for ((i=0; i<${#Era[@]}; i++)); do
    for ((j=0; j<NMUON; j++)); do
        # 作业目录名：2023B_v1 → 2023Bv1Mu0
        eraShort="${Era[$i]//_v/v}"
        jobDir="${eraShort}Mu${j}"

        # RUN3MINI 里的 era 前缀：2023B_v1 → 2023Bver1
        eraRun3="${Era[$i]//_v/ver}"

        cp -r RAWcondor "${jobDir}"

        # 替换顺序：MUONNUM 必须先于 MUON；ERAMINI 先于 ERADIR
        sed -i "s/ERAMINI/${eraRun3}/g"    "${jobDir}/SplitAndRun.sh"
        sed -i "s/ERADIR/${Era[$i]}/g"     "${jobDir}/SplitAndRun.sh"
        sed -i "s/MUONNUM/${j}/g"          "${jobDir}/SplitAndRun.sh"
        sed -i "s/MUON/Muon${j}/g"         "${jobDir}/SplitAndRun.sh"

        echo "已创建: ${jobDir}"
    done
done

# 将对应的清理命令写入 cleanup.sh（追加模式，避免覆盖已有条目）
for era in "${Era[@]}"; do
    eraShort="${era//_v/v}"
    echo "rm -rf ${eraShort}Mu*" >> cleanup.sh
done

echo "作业目录生成完毕。使用 bash submit.sh 提交作业，bash cleanup.sh 清除目录。"
