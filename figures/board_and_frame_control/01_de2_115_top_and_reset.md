# `de2_115_top` — Pins, Reset & Control Modes
*`de2_115_top` — Chân vật lý, Reset và hai chế độ điều khiển*

```mermaid
flowchart LR
    subgraph PINS["DE2-115 Physical Pins"]
        CLK["CLOCK_50 (PIN_Y2)\n50 MHz"]
        K0["KEY[0] (PIN_M23)\nReset (active-low)"]
        K1["KEY[1]\nStart G3 Self-Test"]
        URX["UART_RXD (PIN_G12)"]
        UTX["UART_TXD (PIN_G9)"]
        LEDS["LEDG[8:0] & LEDR[17:0]\nHeartbeat / State / Errors"]
    end

    subgraph TOP["de2_115_top (Single 50 MHz Domain)"]
        RST["reset_sync\n(sync release after 2 clk)"]
        UART["uart_rx/tx + FIFOs\n+ packet_endpoint"]
        CTRL["SELFTEST=0: frame_ctrl\nSELFTEST=1: loopback_selftest"]
        CORE["otfs_core\n(TX + RX + RAMs + BER)"]
    end

    CLK --> RST & UART & CTRL & CORE
    K0 --> RST
    RST -->|"rst"| UART & CTRL & CORE
    URX --> UART
    UART --> UTX
    UART <-->|"req / rsp"| CTRL
    K1 -->|"go (G3)"| CTRL
    CTRL <-->|"start / done / RAM / BER"| CORE
    CTRL & CORE --> LEDS
```
