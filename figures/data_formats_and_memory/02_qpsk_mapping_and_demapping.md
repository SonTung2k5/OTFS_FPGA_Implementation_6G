# QPSK Mapping & Demapping (TX & RX Context)
*Vị trí và cách hoạt động của QPSK trong TX & RX*

```mermaid
flowchart LR
    subgraph TX_CTX["DE2-115 TX"]
        PRBS["prbs32\n(bitpair)"] --> MAP{"qpsk_mapper\n(±0.5 -> iq24)"}
        MAP -->|"10"| TL["(-0.5, +0.5)"]
        MAP -->|"00"| TR["(+0.5, +0.5)"]
        MAP -->|"11"| BL["(-0.5, -0.5)"]
        MAP -->|"01"| BR["(+0.5, -0.5)"]
        TL & TR & BL & BR --> GRID["grid_ram\n(to OTFS TX -> PC)"]
    end

    subgraph RX_CTX["DE2-115 RX"]
        EQ["FFT / cg_solver\n(iq24)"] --> DEMAP["qpsk_demapper\n(I<0, Q<0 -> bitpair)"] --> BER["ber_counter\n(vs ref_bit_ram)"]
    end

    GRID -.->|"TX -> UART -> PC -> UART -> RX"| EQ
```
