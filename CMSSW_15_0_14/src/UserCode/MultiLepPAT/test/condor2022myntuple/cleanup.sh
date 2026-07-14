#!/bin/bash
# 一键清除由 generateFolder.sh 生成的所有作业目录
# 用法:
#   bash cleanup.sh          -- 交互确认后删除
#   bash cleanup.sh --dry-run -- 仅列出将被删除的目录，不实际删除
#   bash cleanup.sh --force  -- 不询问直接删除

# =====================================================================
# 与 generateFolder.sh 保持一致：修改此处 Era 数组即可
# =====================================================================
Era=("2023B_v1" "2023C_v1" "2023C_v2" "2023C_v3" "2023C_v4" "2023D_v1" "2023D_v2")
NMUON=2   # Muon 流数量（Muon0 ~ Muon1），与 generateFolder.sh 中的 j<2 一致

# =====================================================================
# 解析参数
# =====================================================================
DRY_RUN=false
FORCE=false
for arg in "$@"; do
    case "$arg" in
        --dry-run) DRY_RUN=true ;;
        --force)   FORCE=true ;;
        *)
            echo "未知参数: $arg"
            echo "用法: bash $0 [--dry-run | --force]"
            exit 1
            ;;
    esac
done

# =====================================================================
# 收集所有待删除目录
# =====================================================================
targets=()
for era in "${Era[@]}"; do
    eraShort="${era//_v/v}"
    for ((j=0; j<NMUON; j++)); do
        dir="${eraShort}Mu${j}"
        if [ -e "$dir" ]; then
            targets+=("$dir")
        fi
    done
done

if [ ${#targets[@]} -eq 0 ]; then
    echo "未找到任何由 generateFolder.sh 生成的目录，无需清除。"
    exit 0
fi

# =====================================================================
# 显示待删除列表
# =====================================================================
echo "========================================"
echo "  以下目录将被删除 (共 ${#targets[@]} 个):"
echo "========================================"
for dir in "${targets[@]}"; do
    echo "  $dir"
done
echo "========================================"

if $DRY_RUN; then
    echo "[dry-run 模式] 未执行任何删除操作。"
    exit 0
fi

# =====================================================================
# 确认并删除
# =====================================================================
if ! $FORCE; then
    read -r -p "确认删除以上所有目录？[y/N] " answer
    case "$answer" in
        [yY][eE][sS]|[yY]) ;;
        *)
            echo "已取消。"
            exit 0
            ;;
    esac
fi

for dir in "${targets[@]}"; do
    rm -rf "$dir"
    echo "已删除: $dir"
done

echo "========================================"
echo "  清除完成，共删除 ${#targets[@]} 个目录。"
echo "========================================"
rm -rf 2023Bv1Mu*
rm -rf 2023Cv1Mu*
rm -rf 2023Cv2Mu*
rm -rf 2023Cv3Mu*
rm -rf 2023Cv4Mu*
rm -rf 2023Dv1Mu*
rm -rf 2023Dv2Mu*
