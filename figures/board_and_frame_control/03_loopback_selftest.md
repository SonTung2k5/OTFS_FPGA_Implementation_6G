# G3 `loopback_selftest` (`SELFTEST = 1`, No PC/UART Needed)
*Chế độ tự kiểm tra G3 `loopback_selftest` (không cần PC/UART)*

```mermaid
flowchart LR
    K1["KEY[1] press"] --> ST["loopback_selftest\n(replaces frame_ctrl + UART)\nFRAMES = 4,000 (>= 1M bits)"]

    subgraph LOOP["Repeated for j = 0 .. 3,999"]
        TX["1. tx_start\n(seed = SEED0 + j)"] --> COPY["2. Copy tx_ram -> rx_ram\n(+ 32 zero-pad samples)"]
        COPY --> RX["3. rx_start\n(mode=0 bypass, timing=0)"]
        RX --> ACC["4. Accumulate\nbits_total & errors_total"]
    end

    ST --> LOOP
    LOOP -->|"frames_done == 4,000\n& errors_total == 0"| PASS["LEDG[5] = 1 (PASS)"]
```
