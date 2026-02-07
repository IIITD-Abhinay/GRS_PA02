
# 📘 MT25010 – Programming Assignment 02 (PA02)
Roll Number: MT25010
AI Usage Declaration (as per PA02 guidelines):

ChatGPT was used to assist in generating initial code templates
for socket programming, experiment automation, and plotting.
AI was also used to clarify system-level concepts related to
network I/O and performance analysis.

Example prompts used include:
- "Generate a multithreaded TCP client-server program in C."
- "Explain zero-copy socket communication in Linux."
- "How to automate experiments using bash scripts?"

All AI-generated content was reviewed, modified, and validated
by the author. The author understands and takes responsibility
for all submitted code and analysis.


## Analysis of Network I/O Primitives using `perf`

**Name:** Abhinay Prakash
**Roll Number:** MT25010
**Course:** Graduate Systems (CSE638)
**Semester:** Winter 2026

---

## 📌 Overview

This assignment experimentally studies the **cost of data movement in network I/O** by implementing and comparing three socket communication techniques:

1. **Two-Copy (Baseline)** – traditional `send()` / `recv()` sockets
2. **One-Copy** – optimized communication using `sendmsg()`
3. **Zero-Copy** – optimized communication using `sendmsg()` with `MSG_ZEROCOPY`

The implementations are evaluated using:

* Application-level metrics (throughput and latency)
* Micro-architectural metrics (CPU cycles, cache misses, context switches)

Profiling is performed using the Linux `perf` tool.

---

## 🎯 Objectives

* Understand the overhead of memory copies in socket communication
* Compare performance across Two-Copy, One-Copy, and Zero-Copy designs
* Analyze cache behavior and CPU efficiency
* Automate experiments and generate reproducible results
* Visualize results using matplotlib (as per assignment rules)

---

## 🧪 Experimental Setup

### Parameters

* **Message Sizes (bytes):**
  `64, 128, 256, 512, 1024, 2048, 4096`
* **Thread Counts:**
  `1, 2, 4, 8`
* **Experiment Duration:** 5 seconds per run

Each experiment runs a fresh server and client instance to ensure clean measurements.

---

## 📂 Directory Structure (No Subfolders)

```
MT25010_PA02/
│
├── MT25010_PartA1_Server.c
├── MT25010_PartA1_Client.c
├── MT25010_PartA2_Server.c
├── MT25010_PartA2_Client.c
├── MT25010_PartA3_Server.c
├── MT25010_PartA3_Client.c
│
├── MT25010_PartC_ExperimentScript_Final.sh
├── MT25010_PartD_Plot_All.py
├── MT25010_Helper_Extract_For_Plots.py   (helper only, not for submission)
│
├── MT25010_PartC_AllResults.csv
├── MT25010_PartC_OneCopy_Results.csv
├── MT25010_PartC_TwoCopy_Results.csv
├── MT25010_PartC_ZeroCopy_Results.csv
│
├── Makefile
├── README.md
└── MT25010_PA02_Report.pdf
```

> ⚠️ As required, **no subdirectories** and **no binary files** are included in the submission.

---

## ⚙️ Build Instructions

Compile all implementations using:

```bash
make
```

Or manually:

```bash
gcc MT25010_PartA1_Server.c -o server_A1 -lpthread
gcc MT25010_PartA1_Client.c -o client_A1 -lpthread

gcc MT25010_PartA2_Server.c -o server_A2 -lpthread
gcc MT25010_PartA2_Client.c -o client_A2 -lpthread

gcc MT25010_PartA3_Server.c -o server_A3 -lpthread
gcc MT25010_PartA3_Client.c -o client_A3 -lpthread
```

Make executables runnable:

```bash
chmod +x server_A* client_A*
```

---

## ▶️ Running Experiments (Part C)

The entire experiment is automated using a single script.

### Run:

```bash
chmod +x MT25010_PartC_ExperimentScript_Final.sh
./MT25010_PartC_ExperimentScript_Final.sh
```

### Output:

* `MT25010_PartC_AllResults.csv` (combined results)
* Separate CSVs for OneCopy, TwoCopy, and ZeroCopy

Each CSV uses the format:

```csv
Implementation,MessageSize,ThreadCount,Throughput_Gbps,Latency_us,CPUCycles,L1Misses,LLCMisses,ContextSwitches
```

---

## 📊 Plotting (Part D)

### Important Assignment Constraint

Plots **must not** read CSV files.
All values must be **hardcoded** in the plotting script.

### Workflow

1. Use `MT25010_Helper_Extract_For_Plots.py`
   → Extract arrays from CSV (helper only)
2. Copy extracted arrays into:

   ```
   MT25010_PartD_Plot_All.py
   ```
3. Run plotting script:

   ```bash
   python3 MT25010_PartD_Plot_All.py
   ```

### Generated Plots

* Throughput vs Message Size
* Latency vs Thread Count
* LLC Cache Misses vs Message Size
* CPU Cycles per Byte vs Message Size

Plots are saved as PNG files and included **only in the report**, not in the ZIP.

---

## 📈 Performance Metrics Collected

| Metric            | Tool              |
| ----------------- | ----------------- |
| Throughput (Gbps) | Application-level |
| Latency (µs)      | Application-level |
| CPU Cycles        | `perf stat`       |
| L1 Cache Misses   | `perf stat`       |
| LLC Cache Misses  | `perf stat`       |
| Context Switches  | `perf stat`       |

---

## 🔐 Notes on `perf`

If hardware counters show zero or `<not counted>`, enable access:

```bash
sudo sysctl -w kernel.perf_event_paranoid=1
```

---

## 🧠 Key Observations (Summary)

* Throughput scales with message size for all implementations
* Zero-Copy reduces cache misses but does not always give best throughput
* One-Copy provides the best balance of simplicity and performance
* CPU cycles per byte decrease significantly with larger messages
* Higher thread counts increase latency due to contention

Detailed analysis is provided in the report.

---

## 🤖 AI Usage Declaration

AI tools were used for:

* Debugging shell scripts
* Structuring automation logic
* Assisting with plotting workflow
* Refining explanations in the report

All generated code and text were reviewed, understood, and modified by the author.
Prompts and usage details are documented in the report as required.

---

## ✅ Compliance Checklist

* ✔ No subfolders
* ✔ No binary files in ZIP
* ✔ Matplotlib only for plots
* ✔ Hardcoded plotting values
* ✔ Automated experiment script
* ✔ CSV outputs included
* ✔ README and Makefile include roll number
* ✔ GitHub repository is public

---

## 📎 Repository

The complete codebase and report are available in the public GitHub repository linked in the report.

