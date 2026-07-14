#!/bin/bash
cat <<EOL > crab3_2022NAME_IOV_Ntuple.py
from WMCore.Configuration import Configuration
config = Configuration()

config.section_('General')
config.General.transferOutputs = True
config.General.requestName = 'RUN3MINI_2022NAME_IOV'

config.section_('JobType')
config.JobType.psetName = '../../runMultiLepPAT_dataRun3_miniAOD.py'
config.JobType.pluginName = 'Analysis'
config.JobType.outputFiles = ['mymultilep.root']
config.JobType.allowUndistributedCMSSW = True

config.section_('Data')
config.Data.inputDataset = '/Muon/Run2022NAME-IOV/MINIAOD'
config.Data.inputDBS = 'global'
config.Data.unitsPerJob = 50
config.Data.splitting = 'LumiBased'
config.Data.lumiMask = 'https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions22/Cert_Collisions2022_355100_362760_Golden.json'
config.Data.outLFNDirBase = '/store/user/hwen/miniAOD_hwen/MINI2022/2022NAME_IOV'
config.Data.outputDatasetTag = 'RUN3MINI_2022NAME_IOV'

config.section_('User')
config.section_('Site')
config.Site.storageSite = 'T3_CH_CERNBOX'
EOL

# IOV tag per era (single Muon stream)
declare -A IOV_Muon
IOV_Muon[C]="22Sep2023-v1"
IOV_Muon[D]="22Sep2023-v1"
IOV_Muon[E]="22Sep2023-v1"
IOV_Muon[F]="19Dec2023-v1"
IOV_Muon[G]="19Dec2023-v2"

# 顶层汇总脚本初始化
rm -f submit_all.sh status_all.sh clean_all.sh check_all.sh

for NAME in C D E F G; do
    DIR=2022${NAME}
    mkdir -p $DIR
    cd $DIR
    rm -f submit.sh status.sh clean.sh check.sh

    IOV="${IOV_Muon[$NAME]}"
    CFG=crab3_2022${NAME}_${IOV}_Ntuple.py
    cp ../crab3_2022NAME_IOV_Ntuple.py $CFG
    sed -i "s/NAME/$NAME/g" $CFG
    sed -i "s/IOV/$IOV/g"   $CFG

    echo "crab submit $CFG" >> submit.sh
    echo "crab status -d crab_RUN3MINI_2022${NAME}_${IOV} &> log_2022${NAME}_${IOV}" >> status.sh
    echo "rm -r ./crab_RUN3MINI_2022${NAME}_${IOV}" >> clean.sh

cat <<EOL > check.sh
IOV="${IOV_Muon[$NAME]}"
LOG="log_2022${NAME}_\${IOV}"
read -p "Do you want to re-fetch the status?(y/n): " choice
if [ "\$choice" == "y" ]; then
    source status.sh
else
    echo "Status not re-fetched."
fi
printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" "Name" "finished" "failed" "transf" "running" "alljobs" "status"
failed=\$(grep "failed" \$LOG |grep -v task| awk -F'[/(]' '{print \$2}')
running=\$(grep "running" \$LOG |grep -v task| awk -F'[/(]' '{print \$2}')
transferring=\$(grep "transferring" \$LOG |grep -v task| awk -F'[/(]' '{print \$2}')
finished=\$(grep "finished" \$LOG |grep -v task| awk -F'[/(]' '{print \$2}')
all=\$(grep "finished" \$LOG |grep -v task| awk -F'[/()]' '{print \$3}')
failed=\${failed:-0}
running=\${running:-0}
transferring=\${transferring:-0}
finished=\${finished:-0}
all=\${all:-0}
if [ "\$finished" == "\$all" ] && [ "\$all" != "0" ]; then
    status="DONE"
    sed -i "/\$LOG/d" status.sh
else
    status=""
fi
printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" "2022${NAME}_\${IOV}" "\$finished" "\$failed" "\$transferring" "\$running" "\$all" "\$status"
if [ "\$choice" == "y" ] && [ "\$failed" -gt 0 ]; then
    echo "crab resubmit crab_RUN3MINI_2022${NAME}_\${IOV} &> resubmit_2022${NAME}_\${IOV}.log &" >> resubmit.sh
fi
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
    echo "Fetching status for all 5 tasks in parallel (typically 1-2 min)..."
    source status_all.sh
fi

printf "\n"
printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" "Name" "finished" "failed" "transf" "running" "alljobs" "status"
printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" "----------------------------------------" "--------" "--------" "--------" "--------" "--------" "--------"

TOTAL_FINISHED=0
TOTAL_FAILED=0
TOTAL_RUNNING=0
TOTAL_TRANSFER=0
TOTAL_ALL=0
TOTAL_DONE=0
TOTAL_TASKS=0

declare -A IOV_Muon
IOV_Muon[C]="22Sep2023-v1"
IOV_Muon[D]="22Sep2023-v1"
IOV_Muon[E]="22Sep2023-v1"
IOV_Muon[F]="19Dec2023-v1"
IOV_Muon[G]="19Dec2023-v2"

rm -f resubmit_all.sh

for NAME in C D E F G; do
    DIR=2022${NAME}
    IOV="${IOV_Muon[$NAME]}"
    LOG=${DIR}/log_2022${NAME}_${IOV}
    TOTAL_TASKS=$((TOTAL_TASKS+1))

    if [ ! -f "$LOG" ]; then
        printf "%-40s %-8s %-8s %-8s %-8s %-8s %-8s\n" \
            "2022${NAME}_${IOV}" "-" "-" "-" "-" "-" "NO_LOG"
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
        "2022${NAME}_${IOV}" "$finished" "$failed" "$transferring" "$running" "$all" "$status"

    if [ "$choice" == "y" ] && [ "$failed" -gt 0 ]; then
        echo "(cd $DIR && crab resubmit crab_RUN3MINI_2022${NAME}_${IOV} &> resubmit_2022${NAME}_${IOV}.log) &" >> resubmit_all.sh
    fi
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
echo "  - 5 task directories created (5 CRAB tasks total)"
echo "  - Top-level scripts: submit_all.sh / status_all.sh / clean_all.sh / check_all.sh"
echo ""
echo "IMPORTANT: Verify the lumi mask URL before submitting:"
echo "  https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions22/Cert_Collisions2022_355100_362760_Golden.json"
echo ""
echo "Next steps:"
echo "  1. Verify datasets exist in DAS"
echo "  2. Confirm lumi mask URL is correct"
echo "  3. source submit_all.sh   # submit all 5 tasks"
echo "  4. ./check_all.sh         # daily monitoring"
echo "=========================================="
