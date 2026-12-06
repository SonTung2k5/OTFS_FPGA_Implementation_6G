# 2D Grid in `grid_ram` — Row IFFT & Column CP (Inside `otfs_core`)
*Lưới 2D trong `grid_ram` — IFFT theo hàng và CP theo cột bên trong `otfs_core`*

```mermaid
flowchart LR
    MAP["TX: qpsk_mapper\n(fills M x N row-by-row)"] --> GRID["grid_ram (M x N)\nRows = Delay, Cols = Doppler"]

    subgraph CORE["Inside otfs_core (TX Path)"]
        GRID -->|"otfs_tx:\nIFFT across each row (in-place)"| IFFT["Delay-Time Grid\n(same M x N layout)"]
        IFFT -->|"cp_insert:\nRead down each column\n[bottom LCP] + [M rows]"| OUT["iq_quant -> tx_ram\n(P0: 144 samples)"]
    end

    OUT -->|"UART -> PC Channel -> UART"| RX["RX: rx_ram -> cp_remove\n(skips LCP, refills grid_ram for otfs_rx)"]
```
