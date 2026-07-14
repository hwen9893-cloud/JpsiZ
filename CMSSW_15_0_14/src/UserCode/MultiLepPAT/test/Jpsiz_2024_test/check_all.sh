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
