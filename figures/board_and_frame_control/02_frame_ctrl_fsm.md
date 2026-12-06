# `frame_ctrl` State Machine (`IDLE -> DONE`)
*Máy trạng thái `frame_ctrl` điều phối từng frame*

```mermaid
stateDiagram-v2
    [*] --> IDLE : rst = 1
    IDLE : IDLE (0)
    MAKE_TX : MAKE_TX (1) [otfs_core TX busy]
    TX_READY : TX_READY (2) [READ_TX]
    LOAD_RX : LOAD_RX (3) [WRITE_RX chunks]
    RX_READY : RX_READY (4) [optional SET_CSI]
    RUN_RX : RUN_RX (5) [otfs_core RX busy]
    DONE : DONE (7) [READ_RESULT, READ_TAPS]

    IDLE --> MAKE_TX : START_TX
    MAKE_TX --> TX_READY : tx_done
    TX_READY --> LOAD_RX : BEGIN_RX
    LOAD_RX --> RX_READY : COMMIT_RX (full burst)
    RX_READY --> RUN_RX : START_RX
    RUN_RX --> DONE : rx_done
    DONE --> IDLE : RELEASE

    MAKE_TX --> IDLE : ABORT
    TX_READY --> IDLE : ABORT
    LOAD_RX --> IDLE : ABORT
    RX_READY --> IDLE : ABORT
    RUN_RX --> IDLE : ABORT
    DONE --> IDLE : ABORT
```

- *Note:* `HELLO` and `GET_STATUS` are allowed in **any** state; state code `6` is reserved; invalid packets/IDs/offsets never change state.
