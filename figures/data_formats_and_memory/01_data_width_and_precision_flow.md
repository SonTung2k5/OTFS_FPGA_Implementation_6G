# Data Width & Precision Flow (Across Full System)
*Luồng kích thước và độ chính xác dữ liệu trong toàn hệ thống*

```mermaid
flowchart LR
    subgraph TX["DE2-115 TX (otfs_core)"]
        PRBS["prbs32\n(bitpair, 2b)"] -->|"qpsk_mapper"| TXGRID["grid_ram & FFT\n(iq24, 48b)"]
        TXGRID -->|"iq_quant\n(round + clip)"| TXRAM["tx_ram\n(iq16, 32b)"]
    end

    subgraph HOST["PC (UART 115200 + Local Channel)"]
        PC["bridge.py + channel.py\n(iq16, 4 bytes/sample)"]
    end

    subgraph RX["DE2-115 RX (otfs_core)"]
        RXRAM["rx_ram\n(iq16, 32b)"] -->|"cp_remove\n(widen)"| RXGRID["grid_ram & FFT\n(iq24, 48b)"]
        RXGRID -->|"qpsk_demapper"| BER["ber_counter\n(bitpair, 2b)"]
    end

    TXRAM -->|"UART TX"| PC
    PC -->|"UART RX"| RXRAM
```
