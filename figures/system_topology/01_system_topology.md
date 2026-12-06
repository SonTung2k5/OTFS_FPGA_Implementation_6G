# Diagram 1: System Topology (1 DE2-115 + 1 PC)
*Sơ đồ 1: Kiến trúc hệ thống (1 bo DE2-115 + 1 PC)*

```mermaid
flowchart LR
    subgraph PC["PC (Host & Local Channel)"]
        PROG["Quartus Programmer (.sof)"]
        BRIDGE["host/bridge.py (Controller & Logger)"]
        CHAN["model/channel.py (Fs = 2 MS/s, Taps + AWGN)"]
        BRIDGE -->|"TX I/Q"| CHAN
        CHAN -->|"RX I/Q (same frame_id)"| BRIDGE
    end

    subgraph FPGA["DE2-115 FPGA (EP4CE115, 50 MHz)"]
        TX["OTFS TX (PRBS -> QPSK -> IFFT -> CP -> TX RAM)"]
        RX["OTFS RX (RX RAM -> Sync/CP -> FFT -> Est/CG -> Demap -> BER)"]
    end

    PROG -.->|"USB-Blaster / JTAG (.sof only)"| FPGA
    TX -->|"DB9 RS-232 / UART 115200 (TX I/Q, Status, BER)"| BRIDGE
    BRIDGE -->|"DB9 RS-232 / UART 115200 (Commands, RX I/Q, CSI)"| RX
```
