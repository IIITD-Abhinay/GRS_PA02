# Roll No: MT25010
# Part D – Assignment-Compliant Plotting Script
# AI Usage Declaration (as per PA02 guidelines):
#
# AI Tool Used:
# ChatGPT
#
# Purpose of AI usage:
# AI was used to generate a basic matplotlib plotting template.
#
# Specific usage:
# - Generating example code for plotting graphs using matplotlib.
# - Understanding how to add labels, legends, and titles.
#
# Example prompts used:
# - "Generate a matplotlib script to plot throughput vs message size."
# - "How to label axes and legends in matplotlib?"
#
# Author’s contribution:
# All plot values were manually hardcoded by the author
# as required by the assignment.
# The plotting script was modified and verified by the author
# to match the plots shown in the report.

import matplotlib.pyplot as plt

# ==================================================
# HARD-CODED DATA (PASTE FROM HELPER SCRIPT)
# ==================================================

message_sizes = [64, 128, 256, 512, 1024, 2048, 4096]
thread_counts = [1, 2, 4, 8]

# --- OneCopy ---
message_sizes = [64, 128, 256, 512, 1024, 2048, 4096]
thread_counts = [1, 2, 4, 8]

# --- OneCopy ---
throughput_onecopy = [0.0133, 0.026187, 0.053113, 0.105907, 0.211652, 0.427001, 0.849956]
latency_onecopy = [152.27296, 152.912147, 154.746707, 154.740143]
llc_onecopy = [0, 0, 2, 0, 2, 0, 0]
cpu_cycles_per_byte_onecopy = [0.03125, 0.015625, 0.0078125, 0.00390625, 0.001953125, 0.00048828125, 0.00048828125]

# --- TwoCopy ---
throughput_twocopy = [0.013302, 0.026478, 0.053313, 0.106318, 0.206233, 0.423295, 0.844686]
latency_twocopy = [153.837606, 158.471969, 158.759858, 159.852857]
llc_twocopy = [0, 0, 17, 0, 0, 0, 0]
cpu_cycles_per_byte_twocopy = [0.03125, 0.015625, 0.0078125, 0.00390625, 0.001953125, 0.0009765625, 0.00048828125]

# --- ZeroCopy ---
throughput_zerocopy = [0.013264, 0.02634, 0.053086, 0.10609, 0.212351, 0.425119, 0.844198]
latency_zerocopy = [154.461082, 154.566015, 154.249065, 154.820806]
llc_zerocopy = [0, 1, 0, 0, 0, 0, 0]
cpu_cycles_per_byte_zerocopy = [0.03125, 0.015625, 0.0078125, 0.00390625, 0.001953125, 0.0009765625, 0.00048828125]

# ==================================================
# 1. Throughput vs Message Size
# ==================================================
plt.figure()
plt.plot(message_sizes, throughput_onecopy, marker='o', label="OneCopy")
plt.plot(message_sizes, throughput_twocopy, marker='o', label="TwoCopy")
plt.plot(message_sizes, throughput_zerocopy, marker='o', label="ZeroCopy")
plt.xlabel("Message Size (bytes)")
plt.ylabel("Throughput (Gbps)")
plt.title("Throughput vs Message Size (Threads = 4)")
plt.legend()
plt.grid(True)
#plt.savefig("MT25010_PartD_Throughput_vs_MessageSize.png")
plt.show()
plt.close()

# ==================================================
# 2. Latency vs Thread Count
# ==================================================
plt.figure()
plt.plot(thread_counts, latency_onecopy, marker='o', label="OneCopy")
plt.plot(thread_counts, latency_twocopy, marker='o', label="TwoCopy")
plt.plot(thread_counts, latency_zerocopy, marker='o', label="ZeroCopy")
plt.xlabel("Thread Count")
plt.ylabel("Latency (µs)")
plt.title("Latency vs Thread Count (Message Size = 1024 bytes)")
plt.legend()
plt.grid(True)
#plt.savefig("MT25010_PartD_Latency_vs_ThreadCount.png")
plt.show()
plt.close()

# ==================================================
# 3. LLC Cache Misses vs Message Size
# ==================================================
plt.figure()
plt.plot(message_sizes, llc_onecopy, marker='o', label="OneCopy")
plt.plot(message_sizes, llc_twocopy, marker='o', label="TwoCopy")
plt.plot(message_sizes, llc_zerocopy, marker='o', label="ZeroCopy")
plt.xlabel("Message Size (bytes)")
plt.ylabel("LLC Cache Misses")
plt.title("LLC Cache Misses vs Message Size (Threads = 4)")
plt.legend()
plt.grid(True)
#plt.savefig("MT25010_PartD_LLCMisses_vs_MessageSize.png")
plt.show()
plt.close()

# ==================================================
# 4. CPU Cycles per Byte vs Message Size
# ==================================================
plt.figure()
plt.plot(message_sizes, cpu_cycles_per_byte_onecopy, marker='o', label="OneCopy")
plt.plot(message_sizes, cpu_cycles_per_byte_twocopy, marker='o', label="TwoCopy")
plt.plot(message_sizes, cpu_cycles_per_byte_zerocopy, marker='o', label="ZeroCopy")
plt.xlabel("Message Size (bytes)")
plt.ylabel("CPU Cycles per Byte")
plt.title("CPU Cycles per Byte vs Message Size (Threads = 4)")
plt.legend()
plt.grid(True)
# plt.savefig("MT25010_PartD_CPUCyclesPerByte_vs_MessageSize.png")
plt.show()
plt.close()

print("All plots generated and saved successfully.")
