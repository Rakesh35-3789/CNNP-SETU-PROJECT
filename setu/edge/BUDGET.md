# SETU-EDGE Latency & Jitter Budget (`BUDGET.md` v0)

## Target SLA (Under 200 Mbit/s Bulk Contention, 60s Window)
| Metric | Target Bound | Measurement Tool |
| :--- | :--- | :--- |
| Median Delay ($p_{50}$) | $\le 8\text{ ms}$ | `tshark` / PTP timestamps |
| Tail Delay ($p_{99}$) | $\le 20\text{ ms}$ | `tshark` / PTP timestamps |
| Jitter ($p_{99} - p_{50}$) | $\le 12\text{ ms}$ | Distribution analyzer |
| Packet Loss | $\le 0.1\%$ | `iperf3` / packet capture |

## Initial Path Delay Breakdown (v0 Estimate)
1. **Serialization Delay:** `< 0.2 ms` (1500B MTU @ 1 Gbps)
2. **Propagation Delay:** `< 0.5 ms` (intra-campus fiber/copper)
3. **Switching & Routing Processing:** `~1.0 ms` (OVS + FRRouting)
4. **Queueing Delay Budget (Under Contention):** `<= 6.3 ms` ($p_{50}$) / `<= 18.3 ms` ($p_{99}$) via `htb` + `fq_codel`
