#// MT25010
# AI Usage Declaration (as per PA02 guidelines):
#
# AI Tool Used:
# ChatGPT
#
# Purpose of AI usage:
# AI was used to generate an initial draft of a bash script
# for automating experiment runs.
#
# Specific usage:
# - Generating sample loops over message sizes
#   and thread counts.
# - Suggesting methods for redirecting output to CSV files.
#
# Example prompts used:
# - "Write a bash script to run a program with different parameters."
# - "How to automate experiments and store results in CSV using bash?"
#
# Author’s contribution:
# The script was modified, organized, and validated by the author.
# Experiment parameters, execution order, and cleanup logic
# were decided and tested by the author.



#!/bin/bash

SERVER_IP="127.0.0.1"
BASE_PORT=5000
DURATION=5

MSG_SIZES=(64 128 256 512 1024 2048 4096)
THREADS=(1 2 4 8)

declare -A SERVER_BIN
declare -A CLIENT_BIN
declare -A CSV_FILE

SERVER_BIN[OneCopy]="./server_A1"
CLIENT_BIN[OneCopy]="./client_A1"
CSV_FILE[OneCopy]="MT25010_PartC_OneCopy_Results.csv"

SERVER_BIN[TwoCopy]="./server_A2"
CLIENT_BIN[TwoCopy]="./client_A2"
CSV_FILE[TwoCopy]="MT25010_PartC_TwoCopy_Results.csv"

SERVER_BIN[ZeroCopy]="./server_A3"
CLIENT_BIN[ZeroCopy]="./client_A3"
CSV_FILE[ZeroCopy]="MT25010_PartC_ZeroCopy_Results.csv"

ALL_CSV="MT25010_PartC_AllResults.csv"

IMPLEMENTATIONS=("OneCopy" "TwoCopy" "ZeroCopy")

CSV_HEADER="Implementation,MessageSize,ThreadCount,Throughput_Gbps,Latency_us,CPUCycles,L1Misses,LLCMisses,ContextSwitches"

# Initialize CSVs
for impl in "${IMPLEMENTATIONS[@]}"; do
    echo "$CSV_HEADER" > "${CSV_FILE[$impl]}"
done
echo "$CSV_HEADER" > "$ALL_CSV"

extract_number() {
    grep -o '[0-9]\+' | head -n 1
}

for impl in "${IMPLEMENTATIONS[@]}"; do
    for msg_size in "${MSG_SIZES[@]}"; do
        for threads in "${THREADS[@]}"; do

            port=$((BASE_PORT + RANDOM % 1000))

            echo "Running $impl | MsgSize=$msg_size | Threads=$threads"

            # Start server
            ${SERVER_BIN[$impl]} $port $msg_size &
            SERVER_PID=$!
            sleep 1

            # Run client with perf (stdout+stderr captured directly)
            PERF_OUT=$(perf stat -e cycles,L1-dcache-load-misses,LLC-load-misses,context-switches \
                timeout 25s ${CLIENT_BIN[$impl]} \
                $SERVER_IP $port $msg_size $threads $DURATION 2>&1)

            kill -9 $SERVER_PID 2>/dev/null
            wait $SERVER_PID 2>/dev/null

            throughput=$(echo "$PERF_OUT" | grep "Throughput" | awk '{print $2}')
            latency=$(echo "$PERF_OUT" | grep "Average Latency" | awk '{print $3}')

            cpu_cycles=$(echo "$PERF_OUT" | grep "cycles" | extract_number)
            l1_miss=$(echo "$PERF_OUT" | grep "L1-dcache-load-misses" | extract_number)
            llc_miss=$(echo "$PERF_OUT" | grep "LLC-load-misses" | extract_number)
            ctx_switch=$(echo "$PERF_OUT" | grep "context-switches" | extract_number)

            throughput=${throughput:-0}
            latency=${latency:-0}
            cpu_cycles=${cpu_cycles:-0}
            l1_miss=${l1_miss:-0}
            llc_miss=${llc_miss:-0}
            ctx_switch=${ctx_switch:-0}

            ROW="$impl,$msg_size,$threads,$throughput,$latency,$cpu_cycles,$l1_miss,$llc_miss,$ctx_switch"

            echo "$ROW" >> "${CSV_FILE[$impl]}"
            echo "$ROW" >> "$ALL_CSV"

        done
    done
done

echo "=========================================="
echo "ALL EXPERIMENTS COMPLETED"
echo "Generated CSV files:"
echo " - $ALL_CSV"
echo " - ${CSV_FILE[OneCopy]}"
echo " - ${CSV_FILE[TwoCopy]}"
echo " - ${CSV_FILE[ZeroCopy]}"
echo "=========================================="
