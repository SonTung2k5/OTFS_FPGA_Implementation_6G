# `otfs_core` RX Pipeline (`R0` / `R1` / `R2`)
*Đường dữ liệu thu RX bên trong `otfs_core` (`R0` / `R1` / `R2`)*

```mermaid
flowchart LR
    PC_IN["PC -> UART RX\n(WRITE_RX, optional SET_CSI)"] --> RXRAM["rx_ram\n(iq16)"]
    PC_IN -.->|"R1: SET_CSI"| TAP["tap_ram\n(<= 4 taps, 80b/tap)"]

    subgraph RX_CORE["otfs_core — RX Datapath (50 MHz)"]
        RXRAM -->|"R2: training\n(4,096 samples)"| SYNC["frame_sync -> channel_estimator\n(sync_offset, delay, Doppler, gain)"]
        SYNC -->|"R2: estimated taps"| TAP

        RXRAM -->|"data_start"| RMCP["cp_remove\n(iq16 -> iq24)"]
        RMCP --> GRID["grid_ram\n(M x N, iq24)"]
        GRID <-->|"row FFT\nsel=1, inv=0"| ORX["otfs_rx <-> fft_row_core"]

        GRID -->|"R0: Bypass"| DEMAP["qpsk_demapper\n(I<0, Q<0 -> bitpair)"]
        GRID -->|"R1/R2: Y_dd"| CG["cg_solver\n(LMMSE-CG, 1..16 iters)"]
        TAP --> CG
        CG -->|"clean x_hat"| DEMAP

        REF["ref_bit_ram\n(from TX)"] --> BER["ber_counter\n(bits_checked, bit_errors)"]
        DEMAP --> BER
    end

    BER -->|"READ_RESULT -> UART TX"| PC_OUT["PC (BER, cycles, flags)"]
```
