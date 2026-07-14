#!/bin/bash
# 根据 Era 数组（2022 各 era+版本），从 RAWcondor2022 模板批量生成作业目录。
#
# 2022 路径结构（单 Muon 流，无编号）：
#   BASE/ERADIR/Muon/RUN3MINI_ERADIR/<timestamp>/<block>/
#   例：BASE/2022C_22Sep2023-v1/Muon/RUN3MINI_2022C_22Sep2023-v1/260618_025602/0000/
#
# SplitAndRun.sh 中只有一个占位符需要替换：
#   ERADIR   → era 目录名，如 2022C_22Sep2023-v1
#
# 作业目录命名规则：去除 era 名中的下划线和连字符
#   2022C_22Sep2023-v1 → 2022C22Sep2023v1

Era=(
    "2022C_22Sep2023-v1"
    "2022D_22Sep2023-v1"
    "2022E_22Sep2023-v1"
    "2022F_19Dec2023-v1"
    "2022G_19Dec2023-v2"
)

for era in "${Era[@]}"; do
    # 去掉所有下划线和连字符，得到简短目录名
    eraShort="${era//_/}"
    eraShort="${eraShort//-/}"
    jobDir="${eraShort}"

    cp -r RAWcondor2022 "${jobDir}"

    sed -i "s/ERADIR/${era}/g" "${jobDir}/SplitAndRun.sh"

    echo "已创建: ${jobDir}  (era: ${era})"
done

# 将对应的清理命令写入 cleanup.sh（追加模式，避免覆盖已有条目）
for era in "${Era[@]}"; do
    eraShort="${era//_/}"
    eraShort="${eraShort//-/}"
    echo "rm -rf ${eraShort}" >> cleanup.sh
done

echo "作业目录生成完毕。使用 bash submit_2022.sh 提交作业，bash cleanup.sh 清除目录。"
