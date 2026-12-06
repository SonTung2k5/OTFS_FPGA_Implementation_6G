# Command/Response Sequence for One Frame (`PC <-> FPGA`)
*Trình tự hỏi–đáp UART cho một frame (`PC <-> FPGA`)*

```mermaid
sequenceDiagram
    participant PC as PC (bridge.py + channel.py)
    participant FPGA as DE2-115 (packet_endpoint + frame_ctrl)

    PC->>FPGA: 01 HELLO (frame_id=0)
    FPGA-->>PC: 81 OK (profile, caps, M, N, LCP, Fs)

    PC->>FPGA: 02 START_TX (frame_id, seed, flags)
    FPGA-->>PC: 82 OK (IDLE -> MAKE_TX -> TX_READY)

    loop <= 512 B chunks
        PC->>FPGA: 04 READ_TX (offset, length)
        FPGA-->>PC: 84 OK (offset, TX iq_bytes)
    end

    Note over PC: Run local model/channel.py (taps, Doppler, AWGN)

    PC->>FPGA: 05 BEGIN_RX (sample_count, timing)
    FPGA-->>PC: 85 OK (TX_READY -> LOAD_RX)

    loop <= 512 B chunks
        PC->>FPGA: 06 WRITE_RX (offset, RX iq_bytes)
        FPGA-->>PC: 86 OK (next_offset)
    end

    PC->>FPGA: 07 COMMIT_RX (optional 08 SET_CSI for R1)
    FPGA-->>PC: 87 OK (LOAD_RX -> RX_READY)

    PC->>FPGA: 09 START_RX (mode, max_iters, lambda)
    FPGA-->>PC: 89 OK (RX_READY -> RUN_RX -> DONE)

    PC->>FPGA: 0A READ_RESULT (and 0D READ_TAPS)
    FPGA-->>PC: 8A OK (bits_checked, bit_errors, cycles, flags)

    PC->>FPGA: 0B RELEASE
    FPGA-->>PC: 8B OK (DONE -> IDLE)
```
