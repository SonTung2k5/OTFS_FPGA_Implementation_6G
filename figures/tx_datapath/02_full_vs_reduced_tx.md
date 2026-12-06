# Why RTL Uses Only One Row-IFFT (Full vs. Reduced TX)
*Vì sao RTL chỉ cần một phép IFFT theo hàng (Đầy đủ so với Rút gọn)*

```mermaid
flowchart LR
    subgraph FULL["Full OTFS TX (Python Reference Model)"]
        F1["DD Grid\n(M x N)"] --> F2["Row IFFT\n(Doppler)"] --> F3["Col FFT\n(Delay)"] --> F4["Col IFFT\n(OFDM)"] --> F5["Add CP\n-> TX Burst"]
    end

    subgraph RED["Reduced OTFS TX (FPGA RTL — Rectangular Pulse)"]
        R1["DD Grid\n(M x N)"] --> R2["Row IFFT Only\n(otfs_tx -> fft_row_core)"] --> R3["Add CP\n(cp_insert -> tx_ram)"]
    end

    F3 -.->|"Col FFT + Col IFFT\ncancel out!"| F4
```
