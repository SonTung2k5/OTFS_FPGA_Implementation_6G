# Diagram 2: Transmitted Burst Structure (Training + CP + Data)
*Sơ đồ 2: Cấu trúc một khung phát (Chuỗi Training + CP + Dữ liệu)*

```mermaid
flowchart LR
    subgraph BURST["TX Burst (LBURST samples)"]
        TR["Optional Training Preamble (4,096 samples: 16 spikes of 0.5 every 256)"]
        subgraph S0["Subsymbol 0"]
            CP0["CP (LCP)"] --> D0["Data (M)"]
        end
        subgraph S1["Subsymbol 1"]
            CP1["CP (LCP)"] --> D1["Data (M)"]
        end
        DOTS["..."]
        subgraph SN["Subsymbol N-1"]
            CPN["CP (LCP)"] --> DN["Data (M)"]
        end
        TR --> S0 --> S1 --> DOTS --> SN
    end
```

- **P0:** `M = 16`, `N = 8`, `LCP = 2` -> `144` data samples (`+ 4,096` if training is ON).
- **P2:** `M = 128`, `N = 32`, `LCP = 16` -> `4,608` data samples (`+ 4,096` if training is ON).
