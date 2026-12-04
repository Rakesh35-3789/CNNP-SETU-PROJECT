# SETU: Shannon Capacity and Nyquist Rate Calculator Across a Full Linux & C Network Architecture

**Student:** M. Rakesh (Roll No: 2520030035, Cluster 1)  
**Faculty Guide:** Dr. Spandana. S  
**Repository:** `setu/`

## Project Overview
This repository implements the **Shannon Capacity and Nyquist Rate Calculator** as the unified mathematical engine and telemetry web dashboard integrated across a three-part Linux and C networking system:

1. **`SETU-LINK` (45% — Campus Infrastructure & Fault Bank):** Multi-building campus topology (`BLD-A`, `BLD-B`, `BLD-C`, `DC`) with VLSM/IPv6 addressing (`10.20.0.0/16` & `2001:db8:5e70::/48`), OSPF dynamic routing (< 5s failover), VLANs/STP/LACP, DHCP/DNS/NTP/PTP, and a 10-fault L1–L7 Fault Bank.
2. **`SETU-STACK` (35% — C Userspace Network Stack, CP0–CP8):** Custom C transport/network stack (`ByteStream`, TCP reassembler/receiver/sender with Jacobson/Karels RTO & AIMD congestion control, ARP, LPM router, DNS resolver, TLS termination, and HTTP/1.1 server hosting the Shannon/Nyquist Calculator UI).
3. **`SETU-EDGE` (20% — Real-Time Traffic & Latency Budget):** QoS queue disciplines (`tc netem`, `htb`, `fq_codel`), DiffServ marking, PTP synchronization, and a verified tail-latency budget (`p50 <= 8 ms`, `p99 <= 20 ms`, jitter `<= 12 ms`, loss `<= 0.1%` under 200 Mbit/s bulk contention).

## Core Mathematical Models
- **Nyquist Bit Rate (Noiseless):** $C_{Nyquist} = 2 \times B \times \log_2(L)$
- **Shannon Capacity (Noisy):** $C_{Shannon} = B \times \log_2(1 + SNR)$, where $SNR = 10^{(SNR_{dB}/10)}$
- **System & Transport Bounds:** L2–L7 header overhead subtraction, Bandwidth-Delay Product ($BDP = Bandwidth \times RTT$), and Mathis TCP throughput bound ($BW \le \frac{MSS}{RTT \times \sqrt{p}}$).

## Build & Run (Checkpoint CP0)
```bash
cd stack
make
./setu_calc
```
