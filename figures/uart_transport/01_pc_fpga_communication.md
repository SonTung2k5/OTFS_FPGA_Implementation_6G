# PC <-> DE2-115 Connections & Communication
*Kết nối vật lý và luồng giao tiếp giữa PC và DE2-115*

```mermaid
flowchart LR
    subgraph PC["PC (Host)"]
        QP["Quartus Programmer"]
        HOST["host/bridge.py\n(1 COM port, 115200 8N1\nCOBS + CRC32)"]
    end

    subgraph FPGA["DE2-115 (EP4CE115, 50 MHz)"]
        JTAG["USB-Blaster Port\n(SW19 = RUN)"]
        RX["UART_RXD (PIN_G12)\nuart_rx -> packet_endpoint"]
        TX["UART_TXD (PIN_G9)\nuart_tx <- packet_endpoint"]
        CORE["frame_ctrl <-> otfs_core"]
        RX --> CORE --> TX
    end

    QP -.->|"USB-Blaster / JTAG\n.sof bitstream only"| JTAG
    HOST -->|"USB-RS-232 (DB9) -> FPGA\nCommands, RX I/Q (<=512B), CSI"| RX
    TX -->|"FPGA -> USB-RS-232 (DB9)\nTX I/Q (<=512B), Status, BER, Taps"| HOST
```

- **Physical note:** Both UART arrows travel inside the **same** USB–RS-232 DB9 cable (`Pin 2 RXD`, `Pin 3 TXD`, `Pin 5 GND`, no flow control).
