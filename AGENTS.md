# Project instructions

Read this file first when working in this repository. Use [the specification](docs/design/OTFS_FPGA_SPEC_v0.3.md) for block ports, data formats, and block behavior; it wins over the plan on interfaces. Use [the DE2-115 plan](docs/design/PLAN_OTFS_DE2_115.md) for the wire protocol tables, channel fixtures, milestone tasks, and acceptance criteria. Use [the survey report](docs/reports/BAO_CAO_SURVEY_CHON_DE_TAI_OTFS.md) for demo requirements and course deliverables.

## System and block flow

One DE2-115 runs both OTFS TX and RX. One PC programs the FPGA over USB-Blaster/JTAG and uses a single COM port through a USB–RS-232 adapter (UART 115200 8N1) for commands, I/Q samples, and results. The PC runs the channel model locally and returns the RX I/Q samples with the same frame ID.

```text
PC -- USB-Blaster / JTAG: .sof --> DE2-115
DE2-115 TX -- UART / RS-232: TX I/Q --> PC (local channel model)
DE2-115 RX <-- UART / RS-232: RX I/Q -- PC
DE2-115    -- UART / RS-232: status and BER counters --> PC
TX: PRBS -> QPSK mapping -> delay-Doppler grid -> OTFS transform -> serialize -> add CP -> optional training -> TX RAM
RX: RX RAM -> sync -> remove CP and reshape -> OTFS transform -> optional channel estimation and detection -> QPSK decisions -> BER counter
```

Use the full ISFFT and OFDM IFFT chain in the reference model and verify the reduced TX IFFT and RX FFT along the Doppler axis before implementing the reduced RTL path. Keep block diagrams explicit about device, interface, direction, and data. See Figure 1 of [the FPGA reference paper](docs/references/2310.09671v1.pdf) for the diagram style.

## Directory layout

| Path | Responsibility |
|---|---|
| `rtl/board/`, `fpga/de2_115/` | Board top level and reset, Quartus project, pin assignments and clock constraints |
| `rtl/transport/` | UART TX/RX, byte FIFO, COBS framing, CRC32, and packet validation |
| `rtl/common/` | `otfs_core` integration, shared FFT/IFFT, RAM, address logic, I/Q quantization, and complex arithmetic |
| `rtl/tx/` | PRBS, QPSK constellation mapping, OTFS TX, CP insertion, and training generation |
| `rtl/rx/` | Frame sync, CP removal, OTFS RX, channel estimator, detector, and BER counter |
| `configs/`, `model/` | Profiles and channel cases, Python channel and float/fixed references, and vector generation |
| `host/` | PC serial bridge that runs the local channel model, and demo/reporting tools |
| `tb/`, `tests/`, `runs/` | RTL testbenches and vectors, Python tests and shared fixtures, and run outputs |
| `docs/design/` | Specification and implementation plan |
| `docs/reports/`, `docs/references/` | Survey report and course deliverables, reference papers |

Module and file names follow specification section 8. Plan section 5 lists the milestone that creates each file.

## Implementation and verification

- State assumptions that affect interfaces, fixed-point scaling, or hardware acceptance. For multi-step work, pair each step with a check.
- Implement the smallest change that completes the current milestone. Reuse existing modules, keep changes in the appropriate directory, and preserve unrelated work.
- Keep Python, RTL, and test vectors aligned on axis order, sample layout, scaling, rounding, and packet formats. When changing one of these contracts, update every affected producer, consumer, and fixture together. Change a block's ports in specification section 8 before changing the RTL.
- Verify P0 first. Follow the plan's gates from G0/G1 through TX/RX loopback, then G4 through one PC over the same COM port. At G4, require 10 consecutive P0 identity frames, 2,560 bits checked, zero observed bit errors, and no missing or duplicate frames. Test invalid CRC, frame ID, chunk handling, and partial or timed-out UART packets.
- Compare the FPGA detector with the software reference in G5 using host-provided CSI. In G6, validate FPGA-estimated CSI without uploading the true taps. Treat P2 as a G7 extension pending Quartus fit, timing, and board logs.
- Report the exact checks run and their results. Distinguish software simulation, RTL simulation, Quartus reports, and hardware measurements. Log BER with the error and bit counts, and record UART time and PC channel-model time separately from FPGA cycles.
