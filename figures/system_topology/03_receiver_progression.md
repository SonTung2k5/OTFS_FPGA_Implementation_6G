# Diagram 3: Receiver Progression (R0 -> R1 -> R2)
*Sơ đồ 3: Ba chế độ bộ thu (R0 -> R1 -> R2)*

```mermaid
flowchart TD
    RXRAM["RX RAM (RX I/Q)"] --> SYNC["frame_sync + channel_estimator (R2 only)"]
    RXRAM --> RMCP["cp_remove -> FFT (otfs_rx)"]

    PC_CSI["PC SET_CSI (True Taps, R1 only)"] --> TAP["tap_ram (<= 4 taps)"]
    SYNC -->|"Estimated Taps (R2)"| TAP

    RMCP -->|"R0 Bypass (Identity / AWGN)"| DEMAP["qpsk_demapper -> ber_counter"]
    RMCP -->|"R1 / R2 (Multipath + Doppler)"| CG["LMMSE-CG Detector (cg_solver)"]
    TAP --> CG
    CG --> DEMAP
```

- **R0 (Bypass):** `RX RAM -> cp_remove -> FFT -> QPSK Demap -> BER`
- **R1 (Host CSI):** Adds `LMMSE-CG` using taps sent from the **PC**.
- **R2 (FPGA CSI):** Adds `frame_sync + channel_estimator` so the **FPGA** finds the taps itself from the training preamble.
