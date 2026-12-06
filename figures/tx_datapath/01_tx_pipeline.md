# `otfs_core` TX Pipeline (Inside DE2-115)
*Đường dữ liệu phát TX bên trong `otfs_core`*

```mermaid
flowchart LR
    CTRL["frame_ctrl\n(tx_start, seed, train)"] --> PRBS

    subgraph TX_CORE["otfs_core — TX Datapath (50 MHz)"]
        PRBS["prbs32\n(bitpair)"] --> REF["ref_bit_ram\n(held for RX BER)"]
        PRBS --> MAP["qpsk_mapper\n(iq24)"]
        MAP --> GRID["grid_ram\n(M x N, iq24)"]
        GRID <-->|"row m = 0..M-1\nin-place"| OTX["otfs_tx"]
        OTX <-->|"sel = 0\ninverse = 1"| FFT["fft_arbiter -> fft_row_core\n(shared with RX)"]
        GRID -->|"col n = 0..N-1\n[LCP] + [M]"| CP["cp_insert\n(iq24)"]
        CP --> QUANT["iq_quant\n(round + clip -> iq16)"]
        TR["training_gen\n(optional 4,096 iq16)"] --> TXRAM["tx_ram\n(iq16)"]
        QUANT --> TXRAM
    end

    TXRAM -->|"READ_TX (<=512B chunks)"| UART["packet_endpoint -> UART TX -> PC"]
```
