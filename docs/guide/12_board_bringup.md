# Board bring-up guide: run the OTFS design on the DE2-115

For Tùng, for the board session on 16/12/2026. Khôi wrote this from the repository on 15/12/2026. **Nothing in this guide has been run on a board yet.** Every "expected" value comes from simulation, from the Python model, or from arithmetic on the protocol, and each one is marked as such. If the board disagrees with this guide, trust the board and tell Khôi.

The older Vietnamese guide [11_host_pc_quartus.md](11_host_pc_quartus.md) has the same commands in short form. This guide adds the checks, the expected numbers, the oscilloscope work and the troubleshooting.

## 1. What "done" looks like

| # | Result | Pass condition | Source of the condition |
|---|---|---|---|
| 1 | Self-test build runs on the board | LEDG[5] lights after KEY[1]: 4,000 frames, 1,024,000 bits, 0 errors | guide 11 |
| 2 | Serial link works | `--probe` prints `caps=0x7`, `state=0`, `link_errors=0` | guide 11 |
| 3 | G4: 10 identity frames | IDs 1 to 10 in order, 0 bit errors in 2,560 bits, no link error, no flag | plan, CLAUDE.md |
| 4 | Modes R1 and R2 | flags 0; R1 returns exactly the paths sent; R2 within the tolerances of section 6 | guide 11 |
| 5 | Board against model | the board's RX file gives the same bits as the fixed-point model | Huy's `model.sweep.compare_runs` |
| 6 | Large configuration | same as 3 and 4 for the large build | guide 11 |
| 7 | Evidence | logs, photos, scope screenshots, bitstream hashes (section 9) | for the report |

Work in this order. **Stop at the first failed step and fix it before going on.**

## 2. What to bring

| Item | Why |
|---|---|
| DE2-115 board, 12 V power supply | the device |
| USB cable, type A to type B, for the on-board USB-Blaster | programs the FPGA |
| USB to RS-232 adapter and a DB9 cable, plus a **null-modem adapter or crossover** | the serial link (section 7.3 explains why) |
| Laptop with Windows, Quartus Prime Lite 24.1, Python 3.10 or newer, Git | build, program, run |
| Oscilloscope, two 10x probes, ground clip | section 8 |
| Phone or camera | photos of LEDs and of the scope |
| Notebook or a text file | record everything (section 9) |

## 3. Tonight: prepare the laptop

Run everything from the repository root in PowerShell.

```powershell
git pull origin main
python -m pip install -r host/requirements.txt
python -m pytest -q
```

`pytest` checks the host software and the Python model. It does not need the board. Fix any failure now.

Make a clean integration copy. This also creates the `p2` and `selftest` Quartus revisions, which do not exist in the Git repository.

```powershell
$lab = & ./fpga/de2_115/prepare.ps1
Push-Location $lab
```

Compile the three builds. Start with `p2`, which takes longest. Each command must return exit code 0.

```powershell
Push-Location fpga/de2_115
foreach ($rev in 'p2','de2_115','selftest') {
    quartus_sh --flow compile $rev
    if ($LASTEXITCODE -ne 0) { throw "Build failed: $rev" }
    Get-Content "output_files/$rev.sta.summary"
}
Pop-Location
```

Check the slack in each summary. **A negative setup or hold slack means do not use that file.** Quartus still writes the `.sof`. The numbers from 14/12 (built before the last merge) were:

| Build | Setup slack | Note |
|---|---:|---|
| `de2_115` (small) | +1.335 ns | |
| `p2` (large) | +0.273 ns | very small margin, so re-check on this build |
| `selftest` | +0.998 ns | |

Then record the hash of every file you will program, and keep the three `.sof` files together:

```powershell
Get-FileHash fpga/de2_115/output_files/*.sof -Algorithm SHA256
```

Write down `git rev-parse HEAD` as well. Every result must be traceable to one commit and one `.sof`.

## 4. Set up the board

Check these **before** you power on.

| Check | Setting |
|---|---|
| Jumper JP7 | 3.3 V. The constraints file assumes the keys at 3.3 V and the LEDs at 2.5 V. Compare with the [Terasic user manual](https://www.terasic.com.tw/attachment/archive/502/DE2_115_User_manual.pdf) before programming |
| Switch SW19 | RUN (not PROG) |
| FPGA part | the chip must read EP4CE115F29C7 (the constraints file uses this part) |
| Cables | USB-Blaster cable to the laptop; RS-232 cable to the DB9 connector; leave the RS-232 side to the adapter for now |

Power on the board and run:

```powershell
jtagconfig
```

You should see the USB-Blaster and the Cyclone IV E device. If nothing is listed, check the cable and the driver first.

## 5. Program the FPGA and read the LEDs

Open the Quartus Programmer, choose hardware USB-Blaster, mode JTAG, load the right `.sof`, tick Program/Configure and press Start. On the command line the FPGA is normally device 1 of the JTAG chain (the DE2-115 chain also holds a second chip), so confirm with `jtagconfig` before relying on the command line.

Press and release **KEY[0]** after each programming. It is the reset.

| LED | Meaning in the UART build | Meaning in the self-test build |
|---|---|---|
| LEDG[0] | heartbeat: 0.5 s on, 0.5 s off (1 Hz) | same |
| LEDG[3:1] | frame state, a binary number | always 0 |
| LEDG[4] | the OTFS core is busy | same |
| LEDG[5] | always off | **self-test passed** |
| LEDR[0] | link error (packet failed a check), stays on until reset | |
| LEDR[1] | the last frame had bit errors | |
| LEDR[2] | the last frame had clipped samples | |

Frame state on LEDG[3:1]: 0 idle, 1 transmitting, 2 transmitted samples ready, 3 receiving samples from the PC, 4 receive ready, 5 receiver running, 7 result ready. During a frame you should see 0, 1, 2, 3, 4, 5, 7 and then 0 again.

**If LEDG[0] does not blink after programming and reset, stop.** Check that you programmed the right file, that KEY[0] is not held, and that the board is at 3.3 V (JP7).

## 6. Test sequence

All commands run from `$lab` (the integration copy). Replace `COM5` with the real port. Find it with `python -m serial.tools.list_ports -v`. The link is 115,200 baud, 8 data bits, no parity, 1 stop bit, no flow control. The host program sets this by itself.

### T1: self-test build (no PC needed)

Program `selftest.sof`, press KEY[0], then press KEY[1] once.

| Expected | |
|---|---|
| LEDG[5] on | pass (4,000 frames, 1,024,000 bits, 0 errors) |
| Time | well under a second (4,000 frames of about 3,700 cycles at 50 MHz is about 0.3 s; this is my estimate, not measured) |
| LEDR[1] | off |

If LEDG[5] stays off, note which LEDs are on, photograph them, and stop.

### T2: serial link (small build)

Program `de2_115.sof`, press KEY[0], connect the adapter, and run:

```powershell
python -m host.bridge --serial COM5 --profile p0 --probe
```

Expected output, a single line:

```text
HELLO p0 16x8 CP=2 Fs=2000000 caps=0x7 state=0 active=0 link_errors=0
```

`caps=0x7` means training, mode R1 and mode R2 are all built in. If the line does not appear, see the troubleshooting table in section 10 and the scope in section 8.

### T3: ten identity frames (the G4 check)

```powershell
python -m host.bridge --serial COM5 --profile p0 --case identity --frames 10 --bitstream de2_115.sof
```

Pass: frame IDs 1 to 10 in order, **0 errors in 2,560 bits**, 0 link errors, the exit code is 0 (`$LASTEXITCODE`). Each frame sends about 1.3 KB over the line, so a frame takes a fraction of a second. Keep the run folder it prints.

### T4: noisy channel

```powershell
python -m host.bridge --serial COM5 --profile p0 --case awgn_20 --first-id 11 --bitstream de2_115.sof
```

Some bit errors are normal here (the noise is 20 dB below the signal). What must hold is: no flags, no link error, and `sync_offset` equal to the offset you asked for (0). Ask Huy to compare the board's RX file with the model through `model.sweep.compare_runs`. The two must agree bit for bit.

### T5: mode R1 (the PC supplies the channel)

```powershell
python -m host.bridge --serial COM5 --case static_two_tap --mode 1 --iters 4 --first-id 12 --bitstream de2_115.sof
```

Pass: no flags, `sync_offset` 0, no link error. The bit-for-bit check of the paths that the board returns is done by T7, which compares them with the paths that were sent.

### T6: mode R2 (the FPGA estimates the channel)

```powershell
python -m host.bridge --serial COM5 --case doppler_three_tap --mode 2 --train --offset 8 --iters 4 --first-id 13 --bitstream de2_115.sof
```

Pass: no flags (`SYNC_FAIL`, `CSI_FAIL`, `TAP_TRUNCATED` all clear) and `sync_offset` is 8. T7 then checks that the three estimated paths are within these tolerances of the true ones: delay exactly equal, Doppler step (`phase_inc`) within 2,000, and the I and Q gain values within 60. These are the same tolerances as in the `tb_otfs_core` testbench.

A frame with a training signal moves about 17 KB each way, so it takes about 3 s on the serial line alone (computed from the packet sizes, see section 8.4).

### T7: all modes side by side

```powershell
python -m host.compare --serial COM5 --profile p0 --bitstream de2_115.sof --out runs/compare_p0
```

It runs R0 and R1 on `static_two_tap`, then R0, R1 and R2 on `doppler_three_tap` at offsets 0, 8 and 16, and writes `runs/compare_p0/comparison.csv`. Read `comparison.csv` for bit errors, flags and cycle counts per mode.

Cycle counts from the simulation of the small configuration, for comparison (the board runs the same circuit at the same clock, so a frame in the same mode should match; if it does not, note both numbers):

| Quantity | Cycles (simulation) |
|---|---:|
| Transmit | 1,764 |
| Receive, R0 | 1,860 |
| Receive, R1 | 13,417 |
| Receive, R2 | 15,052 |

These come from my earlier simulation of the core with three paths and at most eight iterations. Frames with fewer iterations or other channels give different counts.

### T8: large configuration

Program `p2.sof`, press KEY[0]. The checks are the same, with `--profile p2` and the four-path case. A frame is slow: about 3.3 s without training and about 6.3 s with training, counting both directions.

```powershell
python -m host.bridge --serial COM5 --profile p2 --probe
python -m host.bridge --serial COM5 --profile p2 --case identity --frames 3 --bitstream p2.sof
python -m host.bridge --serial COM5 --profile p2 --case doppler_four_tap_p2 --mode 1 --iters 8 --first-id 4 --bitstream p2.sof
python -m host.compare --serial COM5 --profile p2 --bitstream p2.sof --out runs/compare_p2
```

Expected `--probe` line: `HELLO p2 128x32 CP=16 Fs=2000000 caps=0x7 ...`. The large build has only +0.273 ns of timing slack, so a failure that appears only here deserves a note even if it looks random.

## 7. Wiring

### 7.1 What is connected to what

```text
Laptop --USB cable--> USB-Blaster (on the board)  : programs the FPGA only
Laptop --USB--> USB-RS232 adapter --DB9 cable--> RS-232 connector on the board : all commands, samples, results
FPGA pin G12 (UART_RXD, input)  <-- level shifter <-- RS-232 line from the PC
FPGA pin G9  (UART_TXD, output) --> level shifter --> RS-232 line to the PC
```

Pins from the Quartus settings file: clock Y2, KEY[0] M23 (reset), KEY[1] M21 (self-test start), LEDG[0] E21. Compare them with the Terasic manual once, because nobody has done this yet.

### 7.2 RS-232 levels

On an RS-232 line a **logic 1 (idle) is a negative voltage** and a **logic 0 is a positive voltage**, typically between 5 V and 10 V in size. The FPGA pins work at 3.3 V and the board has a level shifter between the DB9 connector and the FPGA. **Never connect the DB9 pins, or a scope probe tip held at the DB9, to any FPGA pin or header.**

### 7.3 Straight or crossed cable

Whether the board's DB9 connector needs a straight cable or a null-modem (crossover) cable is not stated anywhere in the repository. Do not guess. First try a straight cable. If `--probe` times out, use the oscilloscope as in section 8.2: it tells you in a minute which line carries what.

## 8. Oscilloscope

You do not need the scope if T2 passes at once. Use it **when T2 fails**, and in any case for the readings in 8.3 and 8.4, which are good evidence for the report.

### 8.1 Connect

| Probe | Connect to |
|---|---|
| Ground clip | DB9 pin 5 (signal ground), or the metal shell of the connector |
| Channel 1 (10x) | DB9 pin 2 |
| Channel 2 (10x) | DB9 pin 3 |

Settings: DC coupling, 5 V per division, 20 µs per division, trigger on channel 1, rising edge, level 0 V, single or normal mode. Use a trigger holdoff of a few hundred µs if the scope has one.

You may need a breakout or a small DB9 gender changer to reach the pins. If the adapter blocks access, probe the pins at the PC end of the cable instead. The same signals are present there.

### 8.2 Which line is which (use this to settle the cable question)

Run the `--probe` command and watch both channels.

| What you see | Meaning |
|---|---|
| One pin shows **bursts** at the moment you run the command, and idles at a steady negative voltage otherwise | this pin carries data **from the PC**. It must reach the board's receive input |
| The other pin stays at a steady negative voltage with **no** burst | the board did not answer (or is not listening) |
| The first pin bursts, then the second pin bursts after it | everything is right: the second pin is the board's transmit line |
| **Neither** pin bursts | the host program is not sending. Check the COM port number and the adapter driver |
| A pin idles at about 0 V or at a positive voltage | the level shifter or the adapter is not powered. Check the board power and the adapter |

If the PC burst appears on a pin that the board does not read, swap to the other cable type and try again.

### 8.3 Read one byte and one packet

At 115,200 baud one bit lasts **8.68 µs**. A byte (start bit, 8 data bits, stop bit) lasts **86.8 µs**. Data bits go out least significant bit first, and logic levels are inverted on the line.

The first packet after a fresh start of the host program is a HELLO request with sequence number 0. It is these 18 bytes (computed with the host's own `host/protocol.py`):

```text
03 01 01 01 01 01 01 01 01 01 01 01 05 C0 55 FE 21 00
```

| Reading | Expected | What it proves |
|---|---|---|
| Width of one bit | 8.68 µs (within about 2 %) | the baud rate is right and the FPGA clock divider matches the PC |
| Length of one byte | 86.8 µs | framing is 8N1 |
| Last byte `00` of every packet | the line stays **positive** for 9 bit times, about **78 µs**, then returns negative | this is the COBS end marker. Easy to see on the scope |
| HELLO request, total | 18 bytes, **1.56 ms** | packet format is what section 2.3 of the report describes |
| HELLO reply from the board | 31 bytes, **2.69 ms** (computed from a 13-byte answer) | the board answers with the expected length |
| Delay from the end of the request to the start of the reply | note the value (not predicted) | the board's response time |

Turn on the scope's RS-232 or serial decoder if it has one: 115,200 baud, 8 data bits, no parity, 1 stop bit, **LSB first**, **inverted polarity** (negative idle) and threshold 0 V. The decoded bytes must read exactly as above.

Take **a screenshot of the request, the reply and the delay between them** at 500 µs per division.

### 8.4 Read a whole frame

On a slow time base (500 ms or 1 s per division) one frame shows up as a series of bursts on both lines. These are the expected durations. They are computed from the packet sizes (532 bytes on the wire for every 512-byte packet, 46.2 ms each), not measured.

| Packet | Bytes on the wire | Time |
|---|---:|---:|
| 512 bytes of samples | 532 | 46.2 ms |
| Frame, small configuration, no training: read 576 bytes, write 704 bytes | about 1,350 | about 0.12 s |
| Frame, small configuration, with training: read 16,960, write 17,088 | about 35,400 | about 3.1 s |
| Frame, large configuration, no training | about 38,500 | about 3.3 s |
| Frame, large configuration, with training | about 72,500 | about 6.3 s |

How to use it: put the frame on the screen once and compare with the host's own timing, which the program writes to `frames.csv` as `t_uart_tx_s`, `t_channel_s` and `t_uart_rx_s`. The burst from the board (the read of the transmitted samples) should last about `t_uart_tx_s`, the quiet gap about `t_channel_s`, and the burst to the board about `t_uart_rx_s`, each within a few percent. A longer burst than predicted means retries or slow packets, and the `uart.hex` file in the run folder shows which.

During the quiet gap the LEDs show the state number rising (section 5).

### 8.5 Optional readings

| Reading | How | Why |
|---|---|---|
| Heartbeat | stopwatch on LEDG[0]: 0.5 s on, 0.5 s off | proves the 50 MHz clock and the reset |
| Reset | press KEY[0]: the heartbeat restarts and any frame state returns to 0 | |
| RS-232 voltage levels | record the high and low voltage on pin 2 and pin 3 | for the report, and to rule out a dead level shifter |

Do not try to scope the FPGA's internal clock or signals. The design has no test points, and adding some means editing the top module and recompiling, which is not part of this session.

## 9. Record everything

Create one folder, for example `runs/20261216_board/`, and put in it:

| Item | Content |
|---|---|
| `notes.txt` | date, `git rev-parse HEAD`, Quartus version, laptop and Python version, COM port, board revision, JP7 and SW19 settings |
| `sha256.txt` | hashes of the three `.sof` files |
| Quartus summaries | `*.fit.summary` and `*.sta.summary` of every build you used |
| Host runs | the whole run folder of each command (`summary.json`, `frames.csv`, `uart.hex`, `*_tx.iq`, `*_rx.iq`). Do not edit them |
| `comparison.csv` | from T7 and T8 |
| Photos | the LEDs after T1 (LEDG[5] on), and during one frame |
| Scope | the screenshots of 8.3 and 8.4, with the time base visible |
| Failures | for every failure: the exact command, the exact error text, the LED photo |

### Images that chapter 4 of the report needs

Save each file under exactly this name. The report picks the files up by name and shows them in place of the red placeholders, so a wrong name means a missing image.

| File name | What to capture | When |
|---|---|---|
| `board_setup.jpg` | Photo of the whole setup: board with power, USB-Blaster cable, RS-232 adapter, laptop | before T1 |
| `quartus_programmer.png` | Screenshot of the Quartus Programmer after "Successful" for the small build | section 5 |
| `leds_selftest.jpg` | Close photo of the LEDs after T1, with LEDG[5] lit and LEDR[1] off | T1 |
| `terminal_probe.png` | Screenshot of the `--probe` command and its `HELLO ...` line | T2 |
| `terminal_identity.png` | Screenshot of the ten-frame identity run, with the final `BER=0 (0/2560)` line | T3 |
| `scope_hello.png` | Scope capture of the HELLO request and reply, decoded, at 500 µs per division (section 8.3) | section 8 |
| `scope_frame.png` | Scope capture of one whole frame at 500 ms or 1 s per division (section 8.4) | section 8 |
| `board_vs_model.png` | Made by `python -m model.sweep ... --board-runs <your run folder>` with the options Huy uses; it plots the board's bit errors against the model for the same frames | after T3 to T7, with Huy |

Use PNG for screenshots and JPEG for photos. A scope screenshot must show the time base and the voltage scale.

**How to hand the images over to Khôi**

1. In your clone of the repository, create the folder `docs/reports/latex/figures/board/` if it does not exist.
2. Copy the images into it, with the exact names above.
3. Check each one: it opens, it is readable at the size of a page, and it shows no personal information (your user name in a path, an e-mail address, a password). Crop the screenshot if it does.
4. Keep each file below about 2 MB. Reduce the size of a large photo before you add it.
5. Add only those files, commit them, and push to `main`. Do not create another branch.

```powershell
git pull origin main
git add docs/reports/latex/figures/board
git commit -m "Add board images for the report"
git push origin main
```

6. Tell Khôi which images are done and which are missing. Khôi pulls, rebuilds the report and checks the pictures in place.

Take a picture even when a test fails. A failed run with its error message is useful evidence, and the report can describe it. Name such a file with the same name plus `_fail`, for example `terminal_identity_fail.png`, and say what it shows.

Send Khôi, by the end of the day: pass or fail for each row of section 1, the cycle counts from T7, and the worst setup slack. Khôi needs these for chapter 4 of the report. Add the power report from Quartus (PowerPlay, Power Analyzer) only if you have spare time. It is not required.

## 10. Troubleshooting

| Symptom | Likely cause | What to do |
|---|---|---|
| `jtagconfig` shows nothing | USB-Blaster cable, driver, board power, SW19 | try another USB port, re-install the driver, check SW19 = RUN |
| LEDG[0] never blinks | wrong file, KEY[0] held, JP7 wrong | program again, press KEY[0] once, check JP7 |
| `--probe` times out (`UART timeout`) | wrong COM port, wrong cable type, adapter not powered | list ports; scope section 8.2; try the null-modem adapter |
| `HELLO mismatch: P2 128x32 ...` | the large `.sof` is loaded but you asked for p0 | pass `--profile p2`, or program the small `.sof` |
| `caps=0x0` | the self-test build is loaded | program `de2_115.sof` instead |
| `Board not idle` | a frame is still active from an earlier run | press KEY[0] and run again |
| LEDR[0] on | a packet failed a check (CRC, length, framing) | check the cable, shorten it, look at `uart.hex` for the bad packet, scope the line |
| `UART timeout` in the middle of a frame | line noise, a lost byte, the PC was too slow | rerun with a new frame ID; do not replay the same ID |
| Identity frame has bit errors | a bug, or a different `.sof` than the model assumed | keep the run folder, tell Khôi at once |
| `SYNC_FAIL` or `sync_offset` differs from `--offset` | training signal not received correctly | check that the build is the one with training (`caps=0x7`), run R1 first |
| `CSI_FAIL` in R2 only | estimation failed (weak path, strong noise) | rerun with SNR of 30 dB or more |
| LEDR[2] on | samples were clipped (level too high) | note it; ask Huy |
| Large build fails but small passes | timing, since the slack is 0.273 ns | rebuild with another seed; keep the failing `.sof` |

## 11. What this guide does not cover

The following were not verified and may need your correction.

| Open point | Note |
|---|---|
| Straight or crossed RS-232 cable | not documented in the repository. Section 8.2 is the way to find out |
| Pin numbers | taken from the Quartus settings file, not from the Terasic manual |
| Programming command on the command line | the position of the FPGA in the JTAG chain was not checked; use the GUI |
| Time of the self-test, response time of the board | estimates or not predicted; please measure and report them |
| Cycle counts on the board | the numbers in T7 are from simulation of one channel case |
| Power consumption | no number exists. The requirement was dropped from the report |

If anything here is wrong, fix the guide in the repository so that the next person does not repeat it.
