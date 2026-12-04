# SETU Engineering Journey (Weeks 1–12 Decision Log)

## Week 01 — Layering, Encapsulation & Repository Skeleton
- **What:** Initialized the `setu/` repository layout (`link/`, `stack/`, `edge/`), defined the campus topology skeleton, and implemented Checkpoint `CP0` (flow-controlled `ByteStream` + Shannon/Nyquist capacity & header overhead calculator engine in C).
- **Why:** Establishing strict byte-stream flow control and exact L2–L7 header accounting early ensures all subsequent TCP checkpoints (`CP1–CP8`) and link budgets share a single mathematical reference.
- **Cost / Trade-off:** Implemented ring-buffer `ByteStream` in pure C11 with zero external dependencies for portability across macOS (development) and Linux (deployment).

## Week 02 — Baseline Impairment & Initial Latency Budget (v0)
- **What:** Drafted `edge/BUDGET.md` (v0) establishing hop-by-hop delay targets (`p50 <= 8 ms`, `p99 <= 20 ms`) and prepared `tc netem` + `iperf3` baseline measurement scripts.
- **Why:** Quantifying baseline serialization, propagation, and queueing delays before introducing QoS shaping prevents over-tuning later in Week 12.
- **Cost / Trade-off:** Reserved explicit headroom for 200 Mbit/s background bulk contention in the initial budget.
