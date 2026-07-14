cat <<EOL > crab3_2024NAMEIOV_STREAM_Ntuple.py
from WMCore.Configuration import Configuration
config = Configuration()

config.section_('General')
config.General.transferOutputs = True
config.General.requestName = 'RUN3MINI_2024NAME_IOV_STREAM'

config.section_('JobType')
config.JobType.psetName = '../../runMultiLepPAT_dataRun3_miniAOD.py'
config.JobType.pluginName = 'Analysis'
config.JobType.outputFiles = ['mymultilep.root']
config.JobType.allowUndistributedCMSSW = True

config.section_('Data')
config.Data.inputDataset = '/STREAM/Run2024NAME-IOV/MINIAOD'
config.Data.inputDBS = 'global'
config.Data.unitsPerJob = 50
config.Data.splitting = 'LumiBased'
config.Data.lumiMask = 'https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions24/Cert_Collisions2024_378981_386951_Golden.json'
config.Data.outLFNDirBase = '/store/user/hwen/miniAOD_hwen/MINI2024/2024NAME_IOV/STREAM'
config.Data.outputDatasetTag = 'RUN3MINI_2024NAME_IOV_STREAM'

config.section_('User')
config.section_('Site')
config.Site.storageSite = 'T3_CH_CERNBOX'
EOL

# IOV tag per era, per stream (Muon1 G and H differ from Muon0)
declare -A IOV_Muon0
IOV_Muon0[A]="PromptReco-v1"
IOV_Muon0[B]="PromptReco-v1"
IOV_Muon0[C]="MINIv6NANOv15-v1"
IOV_Muon0[D]="MINIv6NANOv15-v1"
IOV_Muon0[E]="MINIv6NANOv15-v1"
IOV_Muon0[F]="MINIv6NANOv15-v1"
IOV_Muon0[G]="MINIv6NANOv15-v1"
IOV_Muon0[H]="MINIv6NANOv15-v1"
IOV_Muon0[I]="MINIv6NANOv15-v1"
IOV_Muon0[J]="PromptReco-v1"

declare -A IOV_Muon1
IOV_Muon1[A]="PromptReco-v1"
IOV_Muon1[B]="PromptReco-v1"
IOV_Muon1[C]="MINIv6NANOv15-v1"
IOV_Muon1[D]="MINIv6NANOv15-v1"
IOV_Muon1[E]="MINIv6NANOv15-v1"
IOV_Muon1[F]="MINIv6NANOv15-v1"
IOV_Muon1[G]="MINIv6NANOv15-v2"
IOV_Muon1[H]="MINIv6NANOv15-v2"
IOV_Muon1[I]="MINIv6NANOv15-v1"
IOV_Muon1[J]="PromptReco-v1"

# 顶层汇总脚本初始化
rm -f submit_all.sh status_all.sh clean_all.sh check_all.sh

for NAME in A B C D E F G H I J; do
    DIR=2024${NAME}
    mkdir -p $DIR
    cd $DIR
    rm -f submit.sh status.sh clean.sh check.sh

    for STREAM in Muon0 Muon1; do
        # Resolve IOV for this stream/era combination
        VAR="IOV_${STREAM}[$NAME]"
        IOV="${!VAR}"

	CFG=crab3_2024${NAME}${IOV}_${STREAM}_Ntuple.py
	cp ../crab3_2024NAMEIOV_STREAM_Ntuple.py $CFG
	sed -i "s/NAME/$NAME/g"    $CFG
	sed -i "s/IOV/$IOV/g"      $CFG
	sed -i "s/STREAM/$STREAM/g" $CFG

        echo "crab submit $CFG" >> submit.sh
        echo "crab status -d crab_RUN3MINI_2024${NAME}_${IOV}_${STREAM} &> log_2024${NAME}_${IOV}_${STREAM}" >> status.sh
        echo "rm -r ./crab_RUN3MINI_2024${NAME}_${IOV}_${STREAM}" >> clean.sh
    done

cat <<EOL > check.sh
read -p "Do you want to re-fetch the status?(y/n): " choice
if [ "\$choice" == "y" ]; then
    source status.sh
else
    echo "Status not re-fetched."
fi
printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" "Name_Stream" "finished" "failed" "transf" "running" "alljobs" "status"
for STREAM in Muon0 Muon1; do
VAR="IOV_\${STREAM}[$NAME]"
IOV="\${!VAR}"
LOG="log_2024${NAME}_\${IOV}_\${STREAM}"
failed=\$(grep "failed" \$LOG |grep -v task| awk -F'[/(]' '{print \$2}')
running=\$(grep "running" \$LOG |grep -v task| awk -F'[/(]' '{print \$2}')
transferring=\$(grep "transferring" \$LOG |grep -v task| awk -F'[/(]' '{print \$2}')
finished=\$(grep "finished" \$LOG |grep -v task| awk -F'[/(]' '{print \$2}')
all=\$(grep "finished" \$LOG |grep -v task| awk -F'[/()]' '{print \$3}')
failed=\${failed:-0}
running=\${running:-0}
transferring=\${transferring:-0}
finished=\${finished:-0}
if [ "\$finished" == "\$all" ]; then
        status="DONE"
        sed -i "/\$LOG/d" status.sh
    else
        status=""
fi
printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" "2024${NAME}_\${IOV}_\${STREAM}" "\$finished" "\$failed" "\$transferring" "\$running" "\$all" "\$status"
if [ "\$choice" == "y" ] && [ "\$failed" -gt 0 ]; then
    echo "crab resubmit crab_RUN3MINI_2024${NAME}_\${IOV}_\${STREAM} &> resubmit_2024${NAME}_\${IOV}_\${STREAM}.log &" >> resubmit.sh
fi
done
if [ -f "resubmit.sh" ]; then
    source resubmit.sh
    rm -f resubmit.sh
fi
EOL
    cd ..

    # 顶层汇总：submit_all.sh
    echo "echo '=== Submitting $DIR ==='"  >> submit_all.sh
    echo "(cd $DIR && source submit.sh)"   >> submit_all.sh
    echo ""                                >> submit_all.sh

    # 顶层汇总：status_all.sh（并行）
    echo "echo '=== Fetching status of $DIR (in background) ==='" >> status_all.sh
    echo "(cd $DIR && source status.sh) &"                        >> status_all.sh

    # 顶层汇总：clean_all.sh
    echo "echo '=== Cleaning $DIR ==='"   >> clean_all.sh
    echo "(cd $DIR && source clean.sh)"   >> clean_all.sh
    echo ""                               >> clean_all.sh
done

# status_all.sh 最后等待所有后台完成
echo ""                                                    >> status_all.sh
echo "echo 'Waiting for all status fetches to finish...'" >> status_all.sh
echo "wait"                                                >> status_all.sh
echo "echo 'All status fetched.'"                          >> status_all.sh

# 顶层 check_all.sh
cat <<'EOL' > check_all.sh
#!/bin/bash
read -p "Do you want to re-fetch the status of ALL tasks? (y/n): " choice

if [ "$choice" == "y" ]; then
    echo "Fetching status for all 20 tasks in parallel (typically 1-2 min)..."
    source status_all.sh
fi

printf "\n"
printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" "Name_Stream" "finished" "failed" "transf" "running" "alljobs" "status"
printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" "----------------------------------------" "--------" "--------" "--------" "--------" "--------" "--------"

TOTAL_FINISHED=0
TOTAL_FAILED=0
TOTAL_RUNNING=0
TOTAL_TRANSFER=0
TOTAL_ALL=0
TOTAL_DONE=0
TOTAL_TASKS=0

declare -A IOV_Muon0
IOV_Muon0[A]="PromptReco-v1"
IOV_Muon0[B]="PromptReco-v1"
IOV_Muon0[C]="MINIv6NANOv15-v1"
IOV_Muon0[D]="MINIv6NANOv15-v1"
IOV_Muon0[E]="MINIv6NANOv15-v1"
IOV_Muon0[F]="MINIv6NANOv15-v1"
IOV_Muon0[G]="MINIv6NANOv15-v1"
IOV_Muon0[H]="MINIv6NANOv15-v1"
IOV_Muon0[I]="MINIv6NANOv15-v1"
IOV_Muon0[J]="PromptReco-v1"

declare -A IOV_Muon1
IOV_Muon1[A]="PromptReco-v1"
IOV_Muon1[B]="PromptReco-v1"
IOV_Muon1[C]="MINIv6NANOv15-v1"
IOV_Muon1[D]="MINIv6NANOv15-v1"
IOV_Muon1[E]="MINIv6NANOv15-v1"
IOV_Muon1[F]="MINIv6NANOv15-v1"
IOV_Muon1[G]="MINIv6NANOv15-v2"
IOV_Muon1[H]="MINIv6NANOv15-v2"
IOV_Muon1[I]="MINIv6NANOv15-v1"
IOV_Muon1[J]="PromptReco-v1"

rm -f resubmit_all.sh

for NAME in A B C D E F G H I J; do
    DIR=2024${NAME}
    for STREAM in Muon0 Muon1; do
        VAR="IOV_${STREAM}[$NAME]"
        IOV="${!VAR}"
        LOG=${DIR}/log_2024${NAME}_${IOV}_${STREAM}
        TOTAL_TASKS=$((TOTAL_TASKS+1))

        if [ ! -f "$LOG" ]; then
            printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" \
                "2024${NAME}_${IOV}_${STREAM}" "-" "-" "-" "-" "-" "NO_LOG"
            continue
        fi

        failed=$(grep "failed"             $LOG | grep -v task | awk -F'[/(]' '{print $2}')
        running=$(grep "running"           $LOG | grep -v task | awk -F'[/(]' '{print $2}')
        transferring=$(grep "transferring" $LOG | grep -v task | awk -F'[/(]' '{print $2}')
        finished=$(grep "finished"         $LOG | grep -v task | awk -F'[/(]' '{print $2}')
        all=$(grep "finished"              $LOG | grep -v task | awk -F'[/()]' '{print $3}')
        failed=${failed:-0}
        running=${running:-0}
        transferring=${transferring:-0}
        finished=${finished:-0}
        all=${all:-0}

        if [ "$finished" == "$all" ] && [ "$all" != "0" ]; then
            status="DONE"
            TOTAL_DONE=$((TOTAL_DONE+1))
        else
            status=""
        fi

        TOTAL_FINISHED=$((TOTAL_FINISHED + finished))
        TOTAL_FAILED=$((TOTAL_FAILED + failed))
        TOTAL_RUNNING=$((TOTAL_RUNNING + running))
        TOTAL_TRANSFER=$((TOTAL_TRANSFER + transferring))
        TOTAL_ALL=$((TOTAL_ALL + all))

        printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" \
            "2024${NAME}_${IOV}_${STREAM}" "$finished" "$failed" "$transferring" "$running" "$all" "$status"

        if [ "$choice" == "y" ] && [ "$failed" -gt 0 ]; then
            echo "(cd $DIR && crab resubmit crab_RUN3MINI_2024${NAME}_${IOV}_${STREAM} &> resubmit_2024${NAME}_${IOV}_${STREAM}.log) &" >> resubmit_all.sh
        fi
    done
done

printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" "----------------------------------------" "--------" "--------" "--------" "--------" "--------" "--------"
printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" \
    "TOTAL ($TOTAL_DONE/$TOTAL_TASKS done)" \
    "$TOTAL_FINISHED" "$TOTAL_FAILED" "$TOTAL_TRANSFER" "$TOTAL_RUNNING" "$TOTAL_ALL" ""

if [ "$TOTAL_ALL" != "0" ]; then
    PERCENT=$(awk "BEGIN {printf \"%.1f\", $TOTAL_FINISHED * 100 / $TOTAL_ALL}")
    echo ""
    echo "Overall progress: ${PERCENT}% ($TOTAL_FINISHED / $TOTAL_ALL jobs finished)"
fi

if [ -f "resubmit_all.sh" ]; then
    echo ""
    echo "Found failed jobs. Resubmitting in parallel..."
    source resubmit_all.sh
    wait
    rm -f resubmit_all.sh
    echo "All resubmissions launched."
fi
EOL
chmod +x check_all.sh

echo ""
echo "=========================================="
echo "Generation complete!"
echo "  - 10 task directories created (20 CRAB tasks total)"
echo "  - Top-level scripts: submit_all.sh / status_all.sh / clean_all.sh / check_all.sh"
echo ""
echo "IMPORTANT: Verify the lumi mask URL before submitting:"
echo "  https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions24/Cert_Collisions2024_378981_386951_Golden.json"
echo ""
echo "Next steps:"
echo "  1. Verify datasets exist in DAS"
echo "  2. Confirm lumi mask URL is correct"
echo "  3. source submit_all.sh   # submit all 20 tasks"
echo "  4. ./check_all.sh         # daily monitoring"
echo "=========================================="
