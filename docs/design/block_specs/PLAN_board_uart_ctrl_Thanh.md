# Board + UART + Điều khiển (phần của Thanh) — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Viết và kiểm chứng toàn bộ RTL giữa chân DE2-115 và port `otfs_core`: UART, FIFO, COBS, CRC, `packet_endpoint`, `frame_ctrl` (G0 → G4 → G5/G6), `loopback_selftest` (G3) và `de2_115_top`.

**Architecture:** Một miền clock 50 MHz, reset đồng bộ. Đường byte `uart_rx → byte_fifo → packet_endpoint → frame_ctrl` và chiều ngược lại. `frame_ctrl` (hoặc `loopback_selftest` khi `SELFTEST=1`) điều khiển một instance `otfs_core` của Khôi qua đúng port ở SPEC 8.5. Mỗi khối có testbench Verilog tự kiểm, chạy được bằng Icarus tại máy và Questa tại lab.

**Tech Stack:** Verilog-2001 (Icarus `iverilog -g2001`, Questa `vlog/vsim`), Python 3 chỉ dùng thư viện chuẩn (`zlib`, `struct`) để sinh vector.

**Spec:** [`docs/design/block_specs/SPEC_board_uart_ctrl_Thanh_v0.1.md`](SPEC_board_uart_ctrl_Thanh_v0.1.md). Nguồn gốc: [`OTFS_FPGA_SPEC_v0.3.md`](../OTFS_FPGA_SPEC_v0.3.md) mục 7–8 (thắng khi lệch) và [`PLAN_OTFS_DE2_115.md`](../PLAN_OTFS_DE2_115.md) mục 6.1, 7.2.

## Global Constraints

- Một clock `clk` 50 MHz; `rst` đồng bộ mức 1 từ `reset_sync`; sau reset mọi `m_valid=0`, bộ đếm 0, FSM nghỉ.
- Stream: truyền khi `valid && ready`; khi `valid && !ready` giữ nguyên `valid`, `data`, `last`; `m_valid` không phụ thuộc tổ hợp vào `m_ready`.
- RAM/bộ đệm đọc trễ đúng 1 chu kỳ (`pl_rdata`, `txr_rdata`).
- Bộ đếm 32 bit không dấu, bão hòa ở `0xFFFFFFFF`.
- UART `115200 8N1`, `DIV = CLK_HZ / BAUD = 434`, nửa bit 217; không RTS/CTS.
- Gói: `COBS(header12 || payload || crc32_le) || 0x00`; header `<BBHIHH` = `version, opcode, seq, frame_id, payload_len, reserved`; `MAX_PAYLOAD=520`; chunk I/Q ≤ 512 byte; `TIMEOUT_CYC=500_000`.
- CRC-32/ISO-HDLC: đa thức đảo `0xEDB88320`, init/xorout `0xFFFFFFFF`, LSB trước; `crc("123456789") = 0xCBF43926`.
- Status: `0 OK, 1 BAD_STATE, 2 BAD_ARG, 3 BAD_FRAME_ID, 4 BAD_OFFSET, 5 BUSY, 6 INTERNAL`. State trên dây: `IDLE=0, MAKE_TX=1, TX_READY=2, LOAD_RX=3, RX_READY=4, RUN_RX=5, DONE=7`.
- Profile: `PROFILE_ID=0` → `M=16, N=8, LCP=2`; `PROFILE_ID=2` → `M=128, N=32, LCP=16`; `Fs = 2_000_000`.
- Tên file/module theo SPEC 8. Không đổi port `otfs_core`; muốn đổi thì sửa SPEC 8.5 trước.
- Testbench theo đúng quy ước của Khôi (nhánh `khoi/code`): `timescale 1ns/1ps`, clock `always #10`, `task fail(...)` in `FAIL: ...` rồi `$stop`; cuối in `PASS <tên_tb> ...` rồi `$finish`; dòng đầu file ghi lệnh chạy Icarus.
- Mọi lệnh chạy từ thư mục gốc repo `OTFS_FPGA_Implementation_6G`.

## Review Focus

1. **Hai gói liền nhau trong một lần ghi của PC** (vd. host gửi lại `HELLO` khi timeout): gói thứ hai chờ trong FIFO RX trong lúc `req_valid=1` và vẫn được trả lời đúng sau `req_ack`. Test: Task 9, `two_back_to_back`.
2. **Rác trên dây lúc cắm cáp / bật nguồn** (`rxd` giữ mức 0 lâu, byte vô nghĩa): sinh `frame_err`/gói lỗi, rồi `HELLO` kế tiếp vẫn chạy. Test: Task 11, `line_garbage_then_hello`.
3. **Payload nhiều byte `0x00`** (đệm 32 mẫu 0 của identity, mẫu I/Q bằng 0): COBS mã hóa/giải mã đúng ở chunk 512 byte toàn 0. Test: Task 17, `write_rx_all_zero_chunk`; Task 16, `read_tx_zero_bytes`.
4. **Biên độ dài gói**: L = 536 nhận được, L = 537 bị bỏ (`err_code=2`), khung > 1024 byte bị bỏ (`err_code=6`). Test: Task 9, `len_boundaries`.
5. **Nhấn `KEY[0]` giữa lúc đang nhận gói hoặc đang phát response**: sau reset không còn byte cũ trong FIFO, `HELLO` kế tiếp đúng. Test: Task 11, `reset_mid_packet`.

---

## Cấu trúc file

| File | Trách nhiệm | Task |
|---|---|---|
| `rtl/board/reset_sync.v` | reset bất đồng bộ vào, nhả đồng bộ sau 2 cạnh | 1 |
| `rtl/transport/uart_tx.v` | phát 8N1 | 2 |
| `rtl/transport/uart_rx.v` | đồng bộ 2 FF, lấy mẫu giữa bit, `frame_err` | 3 |
| `rtl/transport/byte_fifo.v` | FIFO FWFT 1024 byte, `overflow`, `level` | 4 |
| `rtl/transport/crc32.v` | CRC-32 một byte/chu kỳ | 5 |
| `rtl/transport/cobs_codec.v` | `cobs_dec`, `cobs_enc` | 6 |
| `rtl/transport/packet_endpoint.v` | giải mã + kiểm gói (Task 8–9), đóng gói response (Task 10) | 8–10 |
| `rtl/board/frame_ctrl.v` | FSM frame, kiểm request, tạo response | 11, 14–17, 19–20 |
| `rtl/board/loopback_selftest.v` | G3 self-test | 12 |
| `rtl/board/de2_115_top.v` | top chip, LED, chọn `SELFTEST` | 11, 13, 18 |
| `tb/tb_*.v` | một testbench tự kiểm cho mỗi khối | theo khối |
| `tb/uart_bfm.vh` | task `uart_send_byte`, `uart_recv_byte` dùng chung | 3 |
| `tb/gen_vectors.py` | sinh vector gói (COBS + CRC) vào `tb/vectors/` | 7 |
| `tb/vectors/g0/*.hex`, `tb/vectors/g4/*.hex` | vector đã sinh, commit vào repo | 7, 18 |
| `tb/stubs/otfs_core_tapstub.v` | stub `otfs_core` chỉ cho test G5/G6 (bảng tap) | 19 |
| `tb/run_icarus.py` | chạy danh sách TB của một mốc bằng Icarus, exit ≠ 0 khi lỗi | 1 |
| `tb/g0.do`, `tb/g3_board.do`, `tb/g4.do` | script Questa, `quit -code 1` khi lỗi | 1, 12, 18 |

`frame_ctrl.v` lớn dần qua nhiều task nhưng vẫn là một file, đúng SPEC 8.2.

### Định dạng vector `.hex`

Mỗi dòng một byte hex. Dòng 0–1 là độ dài `n` (little-endian), từ dòng 2 là `n` byte. TB đọc bằng `$readmemh(file, mem)` với `reg [7:0] mem [0:2047]`.

### Quy ước chạy

- Icarus: `python tb/run_icarus.py g0` (hoặc `g3`, `g4`, `g5`). Script chứa một dict `{mốc: [(tb_module, [file...]), ...]}`, với mỗi TB chạy `iverilog -g2001 -I tb -o build/<tb>.vvp <files>` rồi `vvp -N build/<tb>.vvp`, coi là đạt khi stdout có dòng bắt đầu bằng `PASS <tb>`. In tổng kết và `sys.exit(1)` nếu có TB không đạt. `build/` thêm vào `.gitignore`.
- Questa: `vsim -c -do tb/g0.do`. Mỗi `.do` bắt đầu bằng `onbreak {echo "TB FAILED"; quit -f -code 1}` và `onfinish stop`, rồi `vlib work`, `vlog` các file, và với từng TB: `vsim -c work.<tb>; run -all; quit -sim`. Cuối file `quit -code 0`. `$stop` trong TB kích `onbreak` nên lệnh trả mã khác 0.

### Nhánh git

Làm trên nhánh `thanh/board-uart` tạo từ `main`. Mỗi task một commit. Không push `main` trực tiếp.

---

## Phase G0 — UART, gói tin, `HELLO`/`GET_STATUS`

### Task 1: Hạ tầng test + `reset_sync`

**Files:**
- Create: `rtl/board/reset_sync.v`, `tb/tb_reset_sync.v`, `tb/run_icarus.py`, `tb/g0.do`
- Modify: `.gitignore` (thêm `build/`, `work/`, `transcript`, `*.wlf`)

**Interfaces:**
- Produces: `module reset_sync (input clk, input rst_n_async, output rst)`; `tb/run_icarus.py <milestone>`; khung `tb/g0.do`.

- [ ] **Step 1: Tạo nhánh**

```bash
git switch -c thanh/board-uart
```

- [ ] **Step 2: Viết `tb/tb_reset_sync.v`**

Các kiểm tra:
- `rst_n_async=0` giữa hai cạnh clock → `rst=1` trước cạnh clock kế tiếp (kiểm sau `#1`).
- Nhả `rst_n_async=1` ngay sau một cạnh lên: `rst` vẫn 1 sau cạnh thứ nhất, về 0 sau cạnh thứ hai.
- In `PASS tb_reset_sync`.

- [ ] **Step 3: Viết `tb/run_icarus.py`** với mục `"g0": [("tb_reset_sync", ["tb/tb_reset_sync.v", "rtl/board/reset_sync.v"])]` và viết `tb/g0.do` theo "Quy ước chạy" với cùng một TB.

- [ ] **Step 4: Chạy, thấy lỗi**

Run: `python tb/run_icarus.py g0`
Expected: FAIL (thiếu `rtl/board/reset_sync.v`), exit code 1.

- [ ] **Step 5: Viết `reset_sync`**: 2 flip-flop có reset bất đồng bộ bởi `rst_n_async=0`, nạp `1'b0` dịch qua; `rst = ~q2`.

- [ ] **Step 6: Chạy lại**

Run: `python tb/run_icarus.py g0`
Expected: `PASS tb_reset_sync`, exit code 0.

- [ ] **Step 7: Commit**

```bash
git add .gitignore rtl/board/reset_sync.v tb/tb_reset_sync.v tb/run_icarus.py tb/g0.do
git commit -m "G0: add reset_sync and test runners"
```

### Task 2: `uart_tx`

**Files:** Create `rtl/transport/uart_tx.v`, `tb/tb_uart_tx.v`. Modify `tb/run_icarus.py`, `tb/g0.do` (thêm TB).

**Interfaces:**
- Produces: `module uart_tx #(parameter CLK_HZ=50_000_000, BAUD=115200) (input clk, rst, input s_valid, output s_ready, input [7:0] s_data, output reg txd)`

- [ ] **Step 1: Viết `tb/tb_uart_tx.v`** (DIV = 434). Kiểm tra:
  - `tx_one_byte`: gửi `8'hA5`; đo trên `txd`: start 0 dài 434 chu kỳ, 8 bit LSB trước (`1,0,1,0,0,1,0,1`), stop 1, mỗi bit 434 chu kỳ (±1).
  - `tx_back_to_back`: giữ `s_valid=1` với 2 byte `00`, `FF`; cạnh xuống start bit thứ hai cách start bit thứ nhất đúng `10*434` chu kỳ (±1).
  - `idle_high`: sau reset `txd=1`, `s_ready=1`.
  - `hold_when_busy`: trong lúc phát, `s_ready=0`.
- [ ] **Step 2: Chạy `python tb/run_icarus.py g0`**. Expected: `tb_uart_tx` FAIL.
- [ ] **Step 3: Viết `uart_tx`**: bộ đếm chia `DIV = CLK_HZ/BAUD`, thanh ghi dịch 10 bit `{1, data, 0}`; `s_ready` lên ở chu kỳ cuối của stop bit để byte kế bắt đầu ngay.
- [ ] **Step 4: Chạy lại.** Expected: `PASS tb_uart_tx`.
- [ ] **Step 5: Commit** `git commit -m "G0: add uart_tx"` (thêm 4 file đã sửa).

### Task 3: `uart_rx` + BFM UART

**Files:** Create `rtl/transport/uart_rx.v`, `tb/tb_uart_rx.v`, `tb/uart_bfm.vh`. Modify runner, `g0.do`.

**Interfaces:**
- Produces: `module uart_rx #(parameter CLK_HZ=50_000_000, BAUD=115200) (input clk, rst, input rxd, output reg m_valid, output reg [7:0] m_data, output reg frame_err)`
- Produces (`tb/uart_bfm.vh`, dùng bằng `` `include `` trong module TB có `reg uart_line`): `task uart_send_byte(input [7:0] b, input integer bit_cycles, input stop_val)` lái `uart_line`; `task uart_recv_byte(output [7:0] b)` chờ start bit trên một dây `uart_mon` rồi lấy mẫu giữa bit với `bit_cycles=434`.

- [ ] **Step 1: Viết `tb/uart_bfm.vh` và `tb/tb_uart_rx.v`.** Kiểm tra:
  - `nominal`: `00 FF 55 AA` với `bit_cycles=434` → 4 xung `m_valid` đúng thứ tự, không `frame_err`.
  - `baud_minus2`, `baud_plus2`: cùng chuỗi với `bit_cycles=425` và `443`.
  - `back_to_back`: 4 byte không khoảng nghỉ giữa stop và start kế.
  - `bad_stop`: byte `0x3C` với `stop_val=0` → đúng một xung `frame_err`, không có `m_valid` cho byte đó; byte hợp lệ kế tiếp nhận đúng.
  - `glitch`: xung 0 dài 100 chu kỳ trên `rxd` (ngắn hơn nửa bit) → không có `m_valid` hay `frame_err`.
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Viết `uart_rx`**: `rxd` qua 2 FF; phát hiện cạnh xuống; ở chu kỳ 217 kiểm lại start (vẫn 0 mới đi tiếp, không thì về nghỉ); lấy mẫu 8 bit và stop mỗi 434 chu kỳ; stop=1 → `m_valid` 1 chu kỳ, stop=0 → `frame_err` 1 chu kỳ.
- [ ] **Step 4: Chạy lại.** Expected: `PASS tb_uart_rx`.
- [ ] **Step 5: Commit** `"G0: add uart_rx and UART BFM"`.

### Task 4: `byte_fifo`

**Files:** Create `rtl/transport/byte_fifo.v`, `tb/tb_byte_fifo.v`. Modify runner, `g0.do`.

**Interfaces:**
- Produces: `module byte_fifo #(parameter DEPTH=1024) (input clk, rst, input s_valid, output s_ready, input [7:0] s_data, output m_valid, input m_ready, output [7:0] m_data, output reg overflow, output [$clog2(DEPTH):0] level)`. Với `DEPTH=1024`, `level` rộng 11 bit.

- [ ] **Step 1: Viết `tb/tb_byte_fifo.v`** (dùng `DEPTH=1024`, mô hình hàng đợi trong TB). Kiểm tra:
  - `fwft`: ghi 1 byte → chu kỳ kế `m_valid=1` và `m_data` là byte đó trước khi có `m_ready`.
  - `fill_full`: ghi 1024 byte không đọc → `level=1024`, `s_ready=0`.
  - `overflow`: ghi thêm 3 byte khi đầy → 3 xung `overflow`, `level` vẫn 1024; đọc ra 1024 byte đúng thứ tự, không có 3 byte thừa.
  - `random_stall`: 5.000 chu kỳ `s_valid`, `m_ready` ngẫu nhiên; dữ liệu ra khớp mô hình; `m_data` không đổi khi `m_valid && !m_ready`.
  - `reset_clears`: reset khi có 10 byte → `level=0`, `m_valid=0`.
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Viết `byte_fifo`**: mảng `reg [7:0] mem[0:DEPTH-1]` (Quartus suy ra M9K), con trỏ ghi/đọc rộng `$clog2(DEPTH)+1`, thanh ghi đầu ra FWFT.
- [ ] **Step 4: Chạy lại.** Expected: `PASS tb_byte_fifo`.
- [ ] **Step 5: Commit** `"G0: add byte_fifo"`.

### Task 5: `crc32`

**Files:** Create `rtl/transport/crc32.v`, `tb/tb_crc32.v`. Modify runner, `g0.do`.

**Interfaces:**
- Produces: `module crc32 (input clk, rst, input clear, input en, input [7:0] data, output [31:0] crc)`. `crc` là giá trị đã xorout, hợp lệ ở chu kỳ sau `en`.

- [ ] **Step 1: Viết `tb/tb_crc32.v`.** Kiểm tra:
  - `check_value`: `clear`, rồi `en` với ASCII `"123456789"` → `crc == 32'hCBF43926`.
  - `empty`: `clear` rồi không nạp gì → `crc == 32'h00000000`.
  - `residue`: nạp `"123456789"` rồi 4 byte `26 39 F4 CB` → `crc == 32'h2144DF1C` (Task 8 dùng tính chất này).
  - `en_gaps`: cùng chuỗi nhưng `en` ngắt quãng ngẫu nhiên → vẫn `0xCBF43926`.
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Viết `crc32`**: thanh ghi `state` init `32'hFFFFFFFF`, cập nhật 8 bước bit nối tiếp tổ hợp trong một chu kỳ với đa thức `32'hEDB88320`; `crc = ~state`.
- [ ] **Step 4: Chạy lại.** Expected: `PASS tb_crc32`.
- [ ] **Step 5: Commit** `"G0: add crc32"`.

### Task 6: `cobs_codec` (`cobs_dec`, `cobs_enc`)

**Files:** Create `rtl/transport/cobs_codec.v`, `tb/tb_cobs.v`. Modify runner, `g0.do`.

**Interfaces:**
- Produces: `module cobs_dec (input clk, rst, input s_valid, output s_ready, input [7:0] s_data, output m_valid, input m_ready, output [7:0] m_data, output reg end_valid, output reg end_err)`
- Produces: `module cobs_enc (input clk, rst, input s_valid, output s_ready, input [7:0] s_data, input s_last, output m_valid, input m_ready, output [7:0] m_data)`

Quy tắc mã hóa (chốt cho cả RTL và `tb/gen_vectors.py`): COBS chuẩn, khối dài tối đa 254 byte khác 0 (mã `0xFF`). Khi dữ liệu kết thúc đúng tại cuối một khối `0xFF` thì **không** thêm mã `0x01` thừa. `cobs_dec` phải chấp nhận cả dạng có `0x01` thừa đó.

| Thô | Mã hóa (chưa kể `0x00` cuối) |
|---|---|
| `[]` | `01` |
| `[00]` | `01 01` |
| `[11 22 00 33]` | `03 11 22 02 33` |
| `01..FE` (254 byte) | `FF 01 .. FE` |
| `01..FF` (255 byte) | `FF 01 .. FE 02 FF` |

`end_err=1` khi: một byte mã bằng `0x00` xuất hiện trước khi hết khối (delimiter đến sớm giữa khối), hoặc khung rỗng sau mã. Hai `0x00` liền nhau: khung rỗng, không có `end_valid`.

- [ ] **Step 1: Viết `tb/tb_cobs.v`** (vector nhúng trực tiếp như bảng trên, theo PLAN 7.2 G0). Kiểm tra:
  - `enc_vectors`: mỗi dòng của bảng qua `cobs_enc` ra đúng chuỗi mã + đúng một `0x00`; không có `0x00` nào khác.
  - `dec_vectors`: mỗi chuỗi mã + `0x00` qua `cobs_dec` ra đúng chuỗi thô, đúng một `end_valid`, `end_err=0`.
  - `dec_extra_01`: `FF 01..FE 01 00` → ra `01..FE`, `end_err=0`.
  - `dec_empty`: `00 00` → không `end_valid`.
  - `dec_truncated_block`: `05 11 22 00` → `end_valid=1`, `end_err=1`.
  - `roundtrip_random`: 200 gói độ dài ngẫu nhiên 0..536, byte ngẫu nhiên có 30% `0x00`, nối `enc → dec`, có stall ngẫu nhiên ở `m_ready` hai phía → ra đúng.
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Viết `cobs_dec`** (máy trạng thái đọc mã, đếm số byte còn lại của khối, chèn `0x00` giữa khối khi mã < `0xFF` và chưa phải khối cuối; trì hoãn 1 khối để biết khối nào là cuối) và **`cobs_enc`** (bộ đệm `reg [7:0] buf[0:253]`, đếm byte khác 0; gặp `0x00`, đủ 254 byte hoặc `s_last` thì phát mã rồi xả bộ đệm; sau `s_last` phát `0x00`).
- [ ] **Step 4: Chạy lại.** Expected: `PASS tb_cobs`.
- [ ] **Step 5: Commit** `"G0: add cobs_dec and cobs_enc"`.

### Task 7: Bộ sinh vector gói

**Files:** Create `tb/gen_vectors.py`, `tb/vectors/g0/*.hex` (sinh ra).

**Interfaces:**
- Produces trong `tb/gen_vectors.py`: `cobs_encode(raw: bytes) -> bytes` (theo bảng Task 6, không có `0x00` cuối), `packet(opcode, seq, frame_id, payload=b"", version=1, reserved=0, payload_len=None, bad_crc=False) -> bytes` (trả byte trên dây gồm `0x00` cuối; `payload_len=None` nghĩa là `len(payload)`), `write_hex(path, data: bytes)`.
- Produces CLI: `python tb/gen_vectors.py g0` ghi các file dưới (định dạng `.hex` ở đầu plan):

| File | Nội dung |
|---|---|
| `pkt_hello.hex` | `packet(0x01, 7, 0)` |
| `rsp_hello_p0.hex` | response `opcode 0x81, seq 7, frame_id 0`, payload `00 00 00 10 00 08 00 02 00 80 84 1E 00` |
| `pkt_get_status.hex`, `rsp_get_status_idle.hex` | `packet(0x03, 8, 0)`; payload response `00 00 00000000 00000000 00000000 00000000` (18 byte) |
| `pkt_bad_crc.hex` | `packet(0x01, 9, 0, bad_crc=True)` |
| `pkt_bad_len.hex` | `packet(0x01, 10, 0, payload=b"\x00", payload_len=0)` |
| `pkt_bad_ver.hex` | `packet(0x01, 11, 0, version=2)` |
| `pkt_bad_rsv.hex` | `packet(0x01, 12, 0, reserved=1)` |
| `pkt_trunc.hex` | 10 byte đầu của `pkt_hello` không có `0x00` |
| `pkt_len536.hex` | `packet(0x55, 13, 0, payload=bytes(520))` (L = 536) |
| `pkt_len537.hex` | như trên, 521 byte payload |
| `pkt_hello_id5.hex`, `rsp_bad_frame_id.hex` | `packet(0x01, 14, 5)`; response status `03`, `rsp_len=1` |
| `pkt_start_tx_g0.hex`, `rsp_bad_arg_g0.hex` | `packet(0x02, 15, 1, payload=78 56 34 12 00)`; response status `02` |
| `pkt_payload16.hex` | `packet(0x55, 16, 0, payload=bytes(range(16)))` |

- [ ] **Step 1: Viết self-check ở đầu `main()`** (assert, chạy mỗi lần sinh): `zlib.crc32(b"123456789") == 0xCBF43926`; `zlib.crc32(m + struct.pack("<I", zlib.crc32(m))) == 0x2144DF1C` với `m=b"123456789"`; 5 dòng bảng COBS ở Task 6; header `struct.calcsize("<BBHIHH") == 12`.
- [ ] **Step 2: Chạy** `python tb/gen_vectors.py g0`. Expected: không AssertionError, có 16 file trong `tb/vectors/g0/`.
- [ ] **Step 3: Đối chiếu với Tùng** khi `host/protocol.py` có: `protocol.encode(1, 7, 0, b"")` phải bằng nội dung `pkt_hello.hex`. Nếu lệch, dừng và chốt lại với Tùng trước khi đi tiếp (khác biệt thường gặp: quy tắc `0x01` thừa của COBS).
- [ ] **Step 4: Commit** `"G0: add packet vector generator and G0 vectors"`.

### Task 8: `packet_endpoint` — phía nhận

**Files:** Create `rtl/transport/packet_endpoint.v`, `tb/tb_packet_endpoint.v`. Modify runner, `g0.do`.

**Interfaces:**
- Consumes: `cobs_dec`, `crc32` (Task 5–6); vector `tb/vectors/g0/` (Task 7).
- Produces: `module packet_endpoint #(parameter MAX_PAYLOAD=520, TIMEOUT_CYC=500_000)` với đúng port SPEC 8.4: `s_valid, s_ready, s_data[7:0]`, `m_valid, m_ready, m_data[7:0]`, `req_valid, req_ack, req_opcode[7:0], req_seq[15:0], req_frame_id[31:0], req_len[15:0]`, `pl_raddr[9:0], pl_rdata[7:0]`, `rsp_start, rsp_opcode[7:0], rsp_seq[15:0], rsp_frame_id[31:0], rsp_len[15:0]`, `rb_valid, rb_ready, rb_data[7:0], rb_last`, `rsp_busy`, `err_pulse`, `err_code[2:0]`. Task này chỉ làm phía nhận; phía response nối tạm `m_valid=0`, `rb_ready=0`, `rsp_busy=0`.

Quyết định thiết kế:
- Bộ đệm `reg [7:0] rbuf[0:1023]`; byte giải mã thứ `k` ghi vào `rbuf[k]`. `pl_rdata <= rbuf[12 + pl_raddr]` (trễ 1).
- CRC chạy song song trên mọi byte giải mã; khi `end_valid`, CRC đúng khi `crc == 32'h2144DF1C` (không cần biết trước byte nào là CRC).
- Header đọc từ `rbuf[0..11]` (LE) và chốt vào thanh ghi `req_*` khi gói đạt.
- Ưu tiên lỗi khi vi phạm nhiều điều kiện: `1 COBS > 6 tràn > 2 độ dài > 3 CRC > 4 version/reserved`.
- `k == 1024` mà chưa có delimiter → bỏ các byte tiếp theo đến `0x00`, rồi báo `6`.
- Timeout: đang giữa khung (đã nhận ≥ 1 byte khác `0x00` từ delimiter trước) và `TIMEOUT_CYC` chu kỳ không có byte mới → báo `5`, xóa khung, byte kế tiếp coi là đầu khung mới.
- `req_valid=1` giữ đến `req_ack`; trong lúc đó `s_ready=0`.

- [ ] **Step 1: Viết `tb/tb_packet_endpoint.v`** (`TIMEOUT_CYC=1000`; đẩy byte vector vào `s_*` từ `$readmemh`, có khoảng nghỉ ngẫu nhiên 0–20 chu kỳ giữa các byte; một khối `always` TB đóng vai `frame_ctrl`: thấy `req_valid` thì đọc `req_*`, đọc payload qua `pl_raddr`, rồi phát `req_ack` sau 5 chu kỳ). Kiểm tra:
  - `hello_ok`: `pkt_hello` → `req_valid`, `req_opcode=1, req_seq=7, req_frame_id=0, req_len=0`; không `err_pulse`.
  - `bad_crc` → đúng một `err_pulse` với `err_code=3`, không `req_valid`; tiếp theo `pkt_hello` vẫn ra `req_valid`.
  - `bad_len` → `2`; `bad_ver` → `4`; `bad_rsv` → `4`; mỗi ca sau đó `HELLO` vẫn đạt.
  - `timeout`: `pkt_trunc` rồi im 1.200 chu kỳ → `err_code=5`; sau đó `HELLO` đạt.
  - `len_boundaries` (Review Focus 4): `pkt_len536` → `req_valid` với `req_len=520`, và đọc `pl_raddr=519` ra `8'h00`; `pkt_len537` → `err_code=2`; 1.100 byte `0x11` rồi `0x00` → `err_code=6`.
  - `payload_read`: `pkt_payload16` → `pl_rdata` tại `pl_raddr=i` (sau 1 chu kỳ) bằng `i`.
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Viết phía nhận của `packet_endpoint`** theo quyết định ở trên.
- [ ] **Step 4: Chạy lại.** Expected: `PASS tb_packet_endpoint`.
- [ ] **Step 5: Commit** `"G0: packet_endpoint receive path"`.

### Task 9: `packet_endpoint` — giữ gói khi đang bận

**Files:** Modify `rtl/transport/packet_endpoint.v`, `tb/tb_packet_endpoint.v`.

**Interfaces:** không đổi port.

- [ ] **Step 1: Thêm vào TB** (lúc này đặt `byte_fifo` thật trước `packet_endpoint` trong TB):
  - `two_back_to_back` (Review Focus 1): đẩy `pkt_hello` rồi ngay sau đó `pkt_get_status` vào FIFO, TB-`frame_ctrl` giữ `req_ack` 3.000 chu kỳ cho gói đầu → gói thứ hai không mất, `req_valid` thứ hai có `req_opcode=3`, `req_seq=8`.
  - `no_ack_no_accept`: trong lúc `req_valid=1`, `s_ready=0` liên tục.
- [ ] **Step 2: Chạy, xem đạt hay lỗi.** Nếu Task 8 đã giữ `s_ready=0` đúng thì đạt ngay; nếu lỗi thì sửa để chỉ nhận byte khi `!req_valid`.
- [ ] **Step 3: Chạy lại.** Expected: `PASS tb_packet_endpoint`.
- [ ] **Step 4: Commit** `"G0: packet_endpoint holds input while a request is pending"`.

### Task 10: `packet_endpoint` — phía response

**Files:** Modify `rtl/transport/packet_endpoint.v`, `tb/tb_packet_endpoint.v`.

**Interfaces:**
- Produces: `rsp_start` chỉ có hiệu lực khi `rsp_busy=0`; chốt `rsp_opcode, rsp_seq, rsp_frame_id, rsp_len`; sau đó lấy đúng `rsp_len` byte từ `rb_*` (`rb_last` ở byte cuối); phát ra `m_*` chuỗi `COBS(header || payload || crc_le) || 0x00`. `rsp_busy=1` từ chu kỳ sau `rsp_start` đến khi `0x00` cuối được nhận ở `m_*`.

Quyết định thiết kế: một bộ đếm byte chọn nguồn: 12 byte header từ thanh ghi (version 1, reserved 0, `payload_len=rsp_len`), rồi `rb_*`, rồi 4 byte `~state` của một instance `crc32` thứ hai; tất cả vào `cobs_enc`, `s_last` ở byte CRC cuối.

- [ ] **Step 1: Thêm vào TB**:
  - `rsp_hello`: `rsp_start` với `(0x81, 7, 0, 13)` và 13 byte payload `HELLO` → byte trên `m_*` khớp `rsp_hello_p0.hex` (có stall ngẫu nhiên ở `m_ready`).
  - `rsp_status_only`: `rsp_len=1`, byte `03` → khớp `rsp_bad_frame_id.hex` (sinh với `seq 14, frame_id 5`).
  - `rsp_busy_window`: `rsp_busy` lên chu kỳ sau `rsp_start`, xuống sau byte `0x00` cuối; `rsp_start` thứ hai lúc `rsp_busy=1` bị bỏ qua.
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Viết phía response.**
- [ ] **Step 4: Chạy lại.** Expected: `PASS tb_packet_endpoint`.
- [ ] **Step 5: Commit** `"G0: packet_endpoint response path"`.

### Task 11: `frame_ctrl` G0 + `de2_115_top` G0 + end-to-end

**Files:** Create `rtl/board/frame_ctrl.v`, `rtl/board/de2_115_top.v`, `tb/tb_frame_ctrl_g0.v`, `tb/tb_top_g0.v`. Modify runner, `g0.do`.

**Interfaces:**
- Consumes: mọi khối Task 1–10.
- Produces: `module frame_ctrl #(parameter PROFILE_ID=0, CAPS=8'h00, M=16, N=8, LCP=2)` với port: `clk, rst`, các `req_*`, `pl_raddr, pl_rdata`, các `rsp_*`, `rb_valid, rb_ready, rb_data, rb_last`, `rsp_busy`, `input link_err_in`, `output [2:0] state`, `output [31:0] link_errors`. Task 14 thêm port `otfs_core` vào module này.
- Produces: `module de2_115_top #(parameter PROFILE_ID=0, CAPS=8'h00, BAUD=115200, TIMEOUT_CYC=500_000, HEARTBEAT_HALF=25_000_000) (input CLOCK_50, input [3:0] KEY, input UART_RXD, output UART_TXD, output [8:0] LEDG, output [17:0] LEDR)`. Suy `M, N, LCP` từ `PROFILE_ID` (bảng Global Constraints).

Quyết định thiết kế cho `frame_ctrl` (giữ đến G6):
- Ba pha cho mỗi request: `EVAL` (tính `status` tổ hợp theo thứ tự 4 bước của SPEC 8.4, chỉ đọc thanh ghi), `ACCEPT` (một chu kỳ duy nhất ghi thanh ghi nếu `status==OK`), `RESPOND` (phát `rsp_start` với `rsp_opcode=req_opcode|8'h80`, echo `seq`, `frame_id`, rồi đẩy byte `rb_*`). Byte response thứ `i` lấy từ một mux theo opcode và `i`, mọi trường little-endian.
- `req_ack` phát khi đã đọc xong payload cần dùng và đã có `rsp_start`.
- G0: opcode khác `0x01`, `0x03` → `BAD_ARG`. Quy tắc `frame_id` vẫn áp dụng (`HELLO`/`GET_STATUS` cần 0).
- Độ dài payload: `HELLO`, `GET_STATUS` cần `req_len==0`, sai → `BAD_ARG` (spec mục 7.3, câu hỏi mở 2).
- `link_errors` cộng 1 mỗi chu kỳ có `link_err_in`, bão hòa.

Quyết định cho `de2_115_top` G0:
- `rst` từ `reset_sync(KEY[0])`. `link_err_in = pe.err_pulse | rxfifo.overflow | urx.frame_err`.
- `LEDG[0]` đảo mỗi `HEARTBEAT_HALF` chu kỳ; `LEDG[3:1]=state`; `LEDR[0]` dính khi có `link_err_in`, xóa khi reset; LED khác = 0. Chưa có `otfs_core` ở G0.

- [ ] **Step 1: Viết `tb/tb_frame_ctrl_g0.v`** (TB đóng vai `packet_endpoint`: lái `req_*`, trả `pl_rdata` trễ 1, thu `rb_*` với `rb_ready` ngẫu nhiên). Kiểm tra:
  - `hello`: `(op 1, seq 7, id 0, len 0)` → `rsp_opcode=0x81`, `rsp_len=13`, byte `00 00 00 10 00 08 00 02 00 80 84 1E 00`.
  - `hello_p2`: instance `PROFILE_ID=2, M=128, N=32, LCP=16` → `00 02 00 80 00 20 00 10 00 80 84 1E 00`.
  - `get_status_idle`: `rsp_len=18`, byte 1 = `0`, `link_errors` LE ở byte 14–17.
  - `link_errors_count`: 3 xung `link_err_in` → `GET_STATUS` trả `link_errors=3`.
  - `hello_bad_id`: `id 5` → `rsp_len=1`, status `03`; `state` vẫn 0.
  - `unknown_op_g0`: `op 0x02, id 1` → status `02`.
  - `hello_with_payload`: `len 1` → status `02`.
  - `seq_echo`: `seq 0xFFFF`, `frame_id` echo đúng.
- [ ] **Step 2: Viết `tb/tb_top_g0.v`** (`BAUD=3_125_000` để DIV=16 cho nhanh, `TIMEOUT_CYC=2000`, `HEARTBEAT_HALF=50`; gửi vector qua `uart_send_byte` với `bit_cycles=16`, nhận bằng `uart_recv_byte` trên `UART_TXD`). Kiểm tra:
  - `hello_e2e`: `pkt_hello` → byte nhận được khớp `rsp_hello_p0.hex` (PLAN 7.2 G0: payload `00 00 00 10 00 08 00 02 00 80 84 1E 00`).
  - `get_status_e2e`: khớp `rsp_get_status_idle.hex`.
  - `bad_crc_no_reply`: `pkt_bad_crc` → không có byte nào trên `UART_TXD` trong 2× thời gian một response; `LEDR[0]=1`; `HELLO` kế tiếp vẫn đúng.
  - `line_garbage_then_hello` (Review Focus 2): giữ `UART_RXD=0` 400 chu kỳ, gửi 20 byte ngẫu nhiên không có `0x00`, gửi một `0x00`, rồi `pkt_hello` → response khớp.
  - `reset_mid_packet` (Review Focus 5): gửi nửa `pkt_hello`, nhấn `KEY[0]=0` 10 chu kỳ, thả; gửi `pkt_hello` → khớp; lặp lại nhưng nhấn reset khi `UART_TXD` đang phát response → sau reset `HELLO` kế tiếp khớp, không có byte lạ trước nó.
  - `heartbeat`: `LEDG[0]` đảo mỗi 50 chu kỳ.
- [ ] **Step 3: Chạy, thấy FAIL.**
- [ ] **Step 4: Viết `frame_ctrl` G0 và `de2_115_top` G0.**
- [ ] **Step 5: Chạy toàn bộ G0**

Run: `python tb/run_icarus.py g0` rồi (ở lab) `vsim -c -do tb/g0.do`
Expected: 9 dòng `PASS` (`reset_sync, uart_tx, uart_rx, byte_fifo, crc32, cobs, packet_endpoint, frame_ctrl_g0, top_g0`), exit 0.

- [ ] **Step 6: Commit** `"G0: frame_ctrl HELLO/GET_STATUS and de2_115_top"`.
- [ ] **Step 7: Bàn giao Tùng build G0.** Gửi Tùng: tên top `de2_115_top`, port, tham số mặc định. Tùng nạp board và kiểm: `LEDG[0]` 1 Hz; `SerialLink("COMx",115200,2).transact(0x01,0,b"")` trả `(0, bytes.fromhex("000010000800020080841e00"))`; `GET_STATUS` trả state 0. Thêm: gửi 200 `HELLO` liên tiếp, đếm 0 lỗi và `link_errors=0`; gửi một gói 540 byte (`pkt_len536`) để kiểm timeout 10 ms không cắt gói thật (Spec mục 11, rủi ro adapter). Lưu log vào `runs/g0/`.

---

## Phase G3 — `loopback_selftest`

### Task 12: Đưa `otfs_core` của Khôi vào nhánh + `loopback_selftest`

**Files:** Create `rtl/board/loopback_selftest.v`, `tb/tb_loopback_selftest.v`, `tb/g3_board.do`. Modify runner (mục `"g3"`).

**Interfaces:**
- Consumes: `otfs_core #(M,N,LCP)` từ nhánh `khoi/code` (`rtl/common/otfs_core.v` và các file `rtl/common/*.v`, `rtl/tx/*.v`, `rtl/rx/*.v`). Port đúng SPEC 8.5; `txr_addr` rộng `$clog2(N*(M+LCP))`, `rxw_addr` rộng `$clog2(N*(M+LCP)+32)`; `tx_done`, `rx_done` là xung 1 chu kỳ; `tx_len = N*(M+LCP)`.
- Produces: `module loopback_selftest #(parameter M=16, N=8, LCP=2, FRAMES=4000, SEED0=32'h12345678)` với `clk, rst, go`, toàn bộ port điều khiển `otfs_core` (phía ngược chiều), `output busy, pass`, `output [31:0] frames_done, bits_total, errors_total`.

Quyết định thiết kế:
- FSM: `IDLE → TX (tx_start, chờ tx_done) → COPY (đọc txr_addr=a, ghi rxw a-1 ở chu kỳ sau, a = 0..tx_len−1, rồi ghi 32 mẫu 0 tại tx_len..tx_len+31) → RX (rx_start mode 0, timing 0, train 0; chờ rx_done) → ACC → TX kế hoặc DONE`.
- Seed frame `j` là `SEED0 + j`; nếu bằng 0 thì dùng `SEED0 + j + 1`.
- `pass = (frames_done == FRAMES) && (errors_total == 0) && (bits_total == FRAMES*2*M*N)` (Spec mục 7.4, câu hỏi mở 6).
- `go` (đã đồng bộ ở top) chỉ có hiệu lực khi `!busy`; `go` mới xóa ba bộ đếm.
- `inject_err`, `csi_*`, `tap_raddr`, `core_abort` buộc 0; `rx_max_iters=0`, `rx_lambda_q16=0`.

- [ ] **Step 1: Lấy RTL của Khôi.** Nếu `khoi/code` đã merge vào `main`: `git merge main`. Nếu chưa: `git fetch origin && git merge --allow-unrelated-histories origin/khoi/code` (nhánh của Khôi chỉ thêm file trong `rtl/common`, `rtl/tx`, `rtl/rx`, `tb/tb_*`, không đụng file của bạn). Báo Khôi rằng bạn đã merge.
- [ ] **Step 2: Chạy test của Khôi để chắc core chạy trên máy bạn**

Run: `iverilog -g2001 -o build/core.vvp tb/tb_otfs_core.v rtl/common/*.v rtl/tx/*.v rtl/rx/*.v && vvp -N build/core.vvp`
Expected: dòng `PASS tb_otfs_core`.

- [ ] **Step 3: Viết `tb/tb_loopback_selftest.v`** (dùng `otfs_core` thật, P0). Kiểm tra:
  - `three_frames` (PLAN 7.2 G3): `FRAMES=3`, xung `go` → chờ `busy=0` → `pass=1`, `frames_done=3`, `bits_total=768`, `errors_total=0`.
  - `go_while_busy`: xung `go` thứ hai giữa chừng → kết quả vẫn như trên (không chạy lại giữa chừng).
  - `inject_err_counts`: force `u_core.inject_err=1` (ghi đè trong TB) → `errors_total=3`, `pass=0`.
  - `rerun_clears`: `go` lần nữa sau khi xong → lại `frames_done=3`, không cộng dồn 6.
- [ ] **Step 4: Chạy** `python tb/run_icarus.py g3`. Expected: FAIL.
- [ ] **Step 5: Viết `loopback_selftest`.**
- [ ] **Step 6: Chạy lại.** Expected: `PASS tb_loopback_selftest`. Ghi lại số chu kỳ mỗi frame mà TB in ra (dùng để ước lượng 4.000 frame mất bao lâu trên board).
- [ ] **Step 7: Viết `tb/g3_board.do`** (chỉ các TB của bạn cho G3; `tb/g3.do` tổng là của Tùng) và commit `"G3: add loopback_selftest"`.

### Task 13: `de2_115_top` với `otfs_core` và `SELFTEST`

**Files:** Modify `rtl/board/de2_115_top.v`. Create `tb/tb_top_selftest.v`. Modify runner `"g3"`, `tb/g3_board.do`.

**Interfaces:**
- Produces: `de2_115_top` thêm tham số `SELFTEST=0` và `SELFTEST_FRAMES=4000`. Luôn có một instance `otfs_core #(.M(M),.N(N),.LCP(LCP)) u_core`. `SELFTEST=1`: `generate` dùng `loopback_selftest` điều khiển `u_core`, không có khối UART, `UART_TXD=1`. `SELFTEST=0`: như G0, các input của `u_core` buộc 0 (Task 18 nối `frame_ctrl`).
- `go` = cạnh xuống của `KEY[1]` sau 2 FF đồng bộ.
- `LEDG[4] = u_core.tx_busy | u_core.rx_busy`; `LEDG[5] = pass` (chỉ khi `SELFTEST=1`).

- [ ] **Step 1: Viết `tb/tb_top_selftest.v`** (`SELFTEST=1, SELFTEST_FRAMES=3, HEARTBEAT_HALF=50`). Kiểm tra:
  - `key1_starts`: `KEY[1]` xuống 1.000 chu kỳ rồi lên → chờ → `LEDG[5]=1`, `UART_TXD` luôn 1.
  - `key1_bounce`: `KEY[1]` dội 5 lần trong 200 chu kỳ → vẫn chỉ chạy một lượt, `LEDG[5]=1`.
  - `selftest0_elab`: một instance `SELFTEST=0` cùng file vẫn trả `HELLO` đúng qua UART (dùng lại `pkt_hello`).
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Sửa `de2_115_top`.**
- [ ] **Step 4: Chạy lại** `python tb/run_icarus.py g3` và `python tb/run_icarus.py g0` (top G0 không được hỏng). Expected: tất cả `PASS`.
- [ ] **Step 5: Commit** `"G3: SELFTEST build in de2_115_top"`.
- [ ] **Step 6: Bàn giao Tùng build `SELFTEST=1`.** Tùng nhấn `KEY[1]`, đọc `frames_done=4000`, `bits_total=1024000`, `errors_total=0` qua SignalTap hoặc In-System Sources & Probes (câu hỏi mở 7), `LEDG[5]=1`, ghi `tx_cycles`/`rx_cycles`.

---

## Phase G4 — `frame_ctrl` đủ opcode P0

Chung cho Task 14–17: TB `tb/tb_frame_ctrl.v` dùng `otfs_core` thật (P0) và đóng vai `packet_endpoint` như Task 11. TB có task `req(op, id, len)` với payload trong mảng `pl[]`, trả về `status` và mảng byte response `rb[]`, và task `expect_unchanged()` so `state`, `active_frame_id` (đọc nội bộ `dut.active_frame_id`) trước/sau.

### Task 14: Cổng `otfs_core`, `START_TX`, `GET_STATUS`, `BUSY`, `RELEASE`, `ABORT`

**Files:** Modify `rtl/board/frame_ctrl.v`, `rtl/board/de2_115_top.v` (khi `SELFTEST=0` nối đủ port `frame_ctrl` ↔ `u_core`), `tb/tb_frame_ctrl_g0.v` (buộc input core: `tx_busy=0, tx_done=0, rx_busy=0, rx_done=0`, kết quả 0). Create `tb/tb_frame_ctrl.v`. Modify runner (mục `"g4"`).

**Interfaces:**
- Produces: `frame_ctrl` thêm tham số `TRAIN_EN=0`, `TX_AW=$clog2(N*(M+LCP))`, `RX_AW=$clog2(N*(M+LCP)+32)` và mọi port điều khiển `otfs_core` theo SPEC 8.5 (chiều ngược), tên giống hệt (`core_abort, tx_start, tx_seed, tx_train, tx_busy, tx_done, tx_len, txr_addr, txr_rdata, rxw_we, rxw_addr, rxw_wdata, rx_start, rx_mode, rx_timing, rx_train, rx_max_iters, rx_lambda_q16, rx_busy, rx_done, csi_we, csi_idx, csi_wdata, csi_count, tap_raddr, tap_rdata, tap_count, bits_checked, bit_errors, tx_cycles, rx_cycles, clip_tx, clip_rx, flags, cg_iters, sync_offset, inject_err`).
- Thanh ghi nội bộ (TB đọc bằng tên): `active_frame_id[31:0], train, tx_bytes[31:0], rx_count[31:0], rx_written[31:0], timing[15:0], csi_loaded`.

- [ ] **Step 1: Viết các ca trong `tb/tb_frame_ctrl.v`**:
  - `start_tx_ok`: IDLE, `op 2, id 1, pl = 78 56 34 12 00` → status `00`; `state` qua `1` rồi `2` khi `tx_done`; `GET_STATUS` ở `TX_READY` trả `state=2, active_frame_id=1, tx_bytes=576`.
  - `get_status_make_tx`: `GET_STATUS` gửi ngay sau `START_TX` (core đang chạy) → OK, `state=1`, `tx_bytes=0`.
  - `busy_in_make_tx`: `op 4 READ_TX, id 1` trong `MAKE_TX` → `05`, `expect_unchanged`.
  - `start_tx_seed0` → `02`; `start_tx_flags2` (`flags=0x02`) → `02`; `start_tx_train_no_en` (`flags=0x01`, `TRAIN_EN=0`) → `02`; `start_tx_id0` → `03`; `start_tx_len4` (payload 4 byte) → `02`; mỗi ca `expect_unchanged`.
  - `start_tx_twice`: `START_TX id 2` khi đang `TX_READY` → `01`.
  - `release_wrong_state`: `RELEASE id 1` ở `TX_READY` → `01`.
  - `abort_from_tx_ready`: `ABORT id 0` → `00`, `state=0`, `active_frame_id=0`, `core_abort` xung 1 chu kỳ; `ABORT id 1` → `03`.
  - `abort_in_make_tx`: `ABORT` khi `tx_busy=1` → `00`, `state=0`, `u_core.tx_busy=0` trong ≤ 4 chu kỳ; `START_TX id 3` sau đó chạy tới `TX_READY`.
  - `unknown_op` `0x0E` → `02`; opcode `0x81` → `02`.
- [ ] **Step 2: Chạy** `python tb/run_icarus.py g4`. Expected: FAIL.
- [ ] **Step 3: Sửa `frame_ctrl`**: thêm FSM 7 trạng thái và các nhánh opcode trên; `START_TX` trả OK ngay ở `RESPOND`, `tx_start` phát ở `ACCEPT`; `tx_done` → `TX_READY`, `tx_bytes = 4*tx_len`. Các opcode G4 chưa làm (4–7, 9–A, D) tạm trả `BAD_ARG`.
- [ ] **Step 4: Chạy lại** `g4`, `g3` và `g0`. Expected: `PASS` (TB top G0 vẫn trả `HELLO` khi `frame_ctrl` đã nối `u_core`).
- [ ] **Step 5: Commit** `"G4: frame_ctrl state machine, START_TX, ABORT, RELEASE"`.

### Task 15: `READ_TX`

**Files:** Modify `rtl/board/frame_ctrl.v`, `tb/tb_frame_ctrl.v`.

**Interfaces:**
- Consumes: `txr_addr`/`txr_rdata` (trễ 1).
- Produces: response `READ_TX`: `rsp_len = 5 + length`, payload `status, offset:u32, rồi length byte`; mẫu `s = offset/4 + j` gửi `txr_rdata[7:0], [15:8], [23:16], [31:24]`.

- [ ] **Step 1: Thêm ca**:
  - `read_tx_two_chunks`: sau `START_TX(seed 0x12345678)`, `READ_TX(0,512)` và `READ_TX(512,64)` → ghép 576 byte; so từng mẫu với `u_core.u_tx_ram` đọc trực tiếp (hoặc với `tb/vectors/p0/tx_iq.hex` nếu Huy đã có). Có `rb_ready` ngẫu nhiên.
  - `read_tx_zero_bytes` (Review Focus 3): kiểm riêng các byte `0x00` trong 576 byte vẫn đúng vị trí (đếm số byte 0 trong dữ liệu đọc bằng số byte 0 trong RAM).
  - Sai tham số, mỗi ca `BAD_OFFSET (04)` + `expect_unchanged`: `offset=2`; `length=6`; `length=0`; `length=516`; `offset=512, length=128` (vượt 576).
  - `read_tx_wrong_state`: trước `START_TX` (IDLE, `id 1`) → `03`; trong `LOAD_RX` → `01`.
  - `read_tx_len_field`: payload 5 byte → `02`.
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Viết nhánh `READ_TX`**: prefetch một từ `txr_rdata` trước byte đầu của mỗi mẫu; chỉ tăng chỉ số byte khi `rb_valid && rb_ready`.
- [ ] **Step 4: Chạy lại.** Expected: `PASS tb_frame_ctrl`.
- [ ] **Step 5: Commit** `"G4: READ_TX"`.

### Task 16: `BEGIN_RX`, `WRITE_RX`, `COMMIT_RX`

**Files:** Modify `rtl/board/frame_ctrl.v`, `tb/tb_frame_ctrl.v`.

**Interfaces:**
- Produces: `WRITE_RX` ghi `rxw_wdata = {pl[4+4j+3], pl[4+4j+2], pl[4+4j+1], pl[4+4j]}` vào `rxw_addr = offset/4 + j`; response `rsp_len=5`, `next_offset:u32 = rx_written` mới; `req_ack` chỉ sau khi ghi xong.

- [ ] **Step 1: Thêm ca**:
  - `begin_rx_ok`: ở `TX_READY`, `BEGIN_RX(sample_count=176, timing=0)` → `00`, `state=3`, `rx_written=0`.
  - `begin_rx_bad`: `sample_count=175` → `02`; `timing=17` → `02`; `timing=0xFFFF` (train=0) → `02`; mỗi ca `expect_unchanged`.
  - `write_rx_two_chunks`: `WRITE_RX(0, 512 byte)` → `next_offset=512`; `WRITE_RX(512, 192 byte)` → `704`; nội dung `u_core` `rx_ram` khớp từng từ.
  - `write_rx_all_zero_chunk` (Review Focus 3): chunk 512 byte toàn 0 → ghi đúng, `next_offset` đúng.
  - Sai, mỗi ca `04` + `expect_unchanged` (kể cả `rx_written`): `offset=4` khi `rx_written=0` (sai thứ tự); `len=6`; `len=0` (`req_len=4`); `len=516`; `offset+len > 704`.
  - `commit_short`: `COMMIT_RX` khi `rx_written=512` → `01`; sau chunk cuối → `00`, `state=4`.
  - `write_rx_after_commit` → `01`.
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Viết ba nhánh.** `BEGIN_RX` kiểm `sample_count == tx_len + 32` và `timing ≤ 16` hoặc (`timing==16'hFFFF && train && CAPS[0]`).
- [ ] **Step 4: Chạy lại.** Expected: `PASS`.
- [ ] **Step 5: Commit** `"G4: BEGIN_RX, WRITE_RX, COMMIT_RX"`.

### Task 17: `START_RX`, `READ_RESULT`, `READ_TAPS`, chuỗi frame đầy đủ

**Files:** Modify `rtl/board/frame_ctrl.v`, `tb/tb_frame_ctrl.v`.

**Interfaces:**
- Produces: `READ_RESULT` `rsp_len=33`, thứ tự `bits_checked, bit_errors, tx_cycles, rx_cycles, clip_tx, clip_rx, flags` (u32 LE), `cg_iters:u8, tap_count:u8, sync_offset:u16`. `READ_TAPS` `rsp_len = 2 + 12*count`, `count = min(tap_count, 4)`, mỗi tap từ `tap_rdata` (đặt `tap_raddr=k`): `delay=[15:0]`, `reserved=0`, `phase_inc=[47:16]`, `I=[63:48]`, `Q=[79:64]`. `START_RX` đặt `rx_mode, rx_max_iters, rx_lambda_q16` từ payload, `rx_timing=timing`, `rx_train=train`.

- [ ] **Step 1: Thêm ca**:
  - `full_frame_identity`: `START_TX(1) → READ_TX×2 → BEGIN_RX(176,0) → WRITE_RX×2` (dữ liệu = 576 byte vừa đọc + 128 byte 0) `→ COMMIT_RX → START_RX(mode 0) → READ_RESULT` → `bits_checked=256, bit_errors=0, flags=0, sync_offset=0`, `tx_cycles>0`, `rx_cycles>0` (PLAN 7.2 G4).
  - `read_taps_mode0`: sau `DONE` → `rsp_len=2`, `count=0`.
  - `two_frames`: lặp chuỗi trên với `id 2`, seed khác, sau `RELEASE` → cũng `(256,0)`.
  - `abort_mid_load_rx`: dừng sau một `WRITE_RX`, `ABORT` → `state=0`; frame `id 3` chạy trọn → `(256,0)`.
  - `start_rx_bad`: `mode=1` (`CAPS=0`) → `02`; `mode=3` → `02`; ở `LOAD_RX` → `01`.
  - `read_result_wrong_state`: ở `RX_READY` → `01`.
  - `busy_in_run_rx`: lệnh `READ_RESULT` ngay sau `START_RX` khi `rx_busy=1` → `05`.
  - `set_csi_caps0`: `SET_CSI` ở `RX_READY` → `02` (PLAN 7.2 G4).
  - `errored_frame`: force `u_core.inject_err=1` → `bit_errors=1`.
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Viết các nhánh.** `SET_CSI` khi `CAPS[2]=0` trả `BAD_ARG`.
- [ ] **Step 4: Chạy lại** `g4`, `g3`, `g0`. Expected: tất cả `PASS`.
- [ ] **Step 5: Commit** `"G4: START_RX, READ_RESULT, READ_TAPS"`.

### Task 18: Ghép `frame_ctrl` G4 vào top + `tb/g4.do`

**Files:** Modify `rtl/board/de2_115_top.v`, `tb/gen_vectors.py`. Create `tb/tb_top_g4.v`, `tb/vectors/g4/*.hex`, `tb/g4.do`. Modify runner `"g4"`.

**Interfaces:**
- Produces: `LEDR[1]` = chốt `bit_errors≠0` tại `rx_done`; `LEDR[2]` = chốt `(clip_tx|clip_rx)≠0` tại `rx_done` (port đã nối ở Task 14).
- Produces: `python tb/gen_vectors.py g4` ghi vào `tb/vectors/g4/`: request `START_TX(id 1, seed 0x12345678)`, `READ_TX(0,512)`, `READ_TX(512,64)`, `BEGIN_RX(176,0)`, `WRITE_RX(0, …)`, `WRITE_RX(512, …)`, `COMMIT_RX`, `START_RX(0,0,0)`, `READ_RESULT`, `RELEASE`, `GET_STATUS`; gói lỗi `start_tx_bad_crc`, `read_tx_wrong_id` (`id 9`); và `tx_bytes.hex` (576 byte mong đợi của `READ_TX`).
- Nguồn 144 mẫu TX: `tb/vectors/p0/tx_iq.hex` của Huy. Payload `WRITE_RX` = 576 byte đó + 128 byte `0x00` (identity). Testbench không tự dựng gói bằng RTL của chính nó, để không dùng `crc32`/`cobs_enc` kiểm chính chúng.

> Nếu Huy chưa có `tx_iq.hex`: thêm vào `tb_frame_ctrl` (Task 15) một `$writememh("tb/vectors/g4/tx_dump.hex", …)` ghi 144 mẫu từ `otfs_core` thật, và để `gen_vectors.py g4` đọc file đó. Ghi nguồn trong commit message, đổi sang file của Huy khi có.

- [ ] **Step 1: Mở rộng `gen_vectors.py`** với mục `g4` như trên; chạy `python tb/gen_vectors.py g4`, Expected: các file trong `tb/vectors/g4/`.
- [ ] **Step 2: Viết `tb/tb_top_g4.v`** (`BAUD=3_125_000`, `TIMEOUT_CYC=2000`). Kiểm tra:
  - `frame_over_uart`: chuỗi một frame qua `UART_RXD/UART_TXD`, mỗi response giải bằng một hàm COBS trong TB (đọc tuần tự byte mã, đủ cho kiểm tra); `READ_TX` khớp `tx_bytes.hex`; `READ_RESULT` có `bits_checked=256`, `bit_errors=0`; `LEDR[1]=0`.
  - `bad_crc_mid_frame`: `start_tx_bad_crc` → không có response, `GET_STATUS` vẫn `state=0`; gửi `START_TX` hợp lệ → chạy tiếp được.
  - `wrong_id_mid_frame`: ở `TX_READY`, `read_tx_wrong_id` → status `03`, `state=2`.
  - `timeout_mid_packet`: nửa gói `WRITE_RX` rồi im 3.000 chu kỳ, gửi `0x00`, `GET_STATUS` → `rx_written` không đổi.
- [ ] **Step 3: Viết `tb/g4.do`** gồm toàn bộ TB của mục `g0`, `g3`, `g4` (regression bàn giao; nếu nhóm chốt Tùng giữ `tb/g4.do`, đổi tên thành `tb/g4_board.do`, câu hỏi mở 1).
- [ ] **Step 4: Chạy, thấy FAIL** rồi **sửa top**.
- [ ] **Step 5: Chạy** `python tb/run_icarus.py g4` và `vsim -c -do tb/g4.do`. Expected: mọi `PASS`, exit 0.
- [ ] **Step 6: Commit** `"G4: integrate frame_ctrl with otfs_core in de2_115_top"`.
- [ ] **Step 7: Bàn giao Tùng** bitstream G4 cho `host/bridge.py`: 10 frame identity, `sum(bits_checked)=2560`, `sum(bit_errors)=0`, đủ 10 ID; `GET_STATUS.link_errors` trước và sau phiên bằng nhau.

---

## Phase G5/G6 — CSI và mode 1/2 (P1, chỉ làm khi G4 đã đạt)

### Task 19: `SET_CSI`, `START_RX` mode 1, `READ_TAPS` có tap

**Files:** Modify `rtl/board/frame_ctrl.v`. Create `tb/stubs/otfs_core_tapstub.v`, `tb/tb_frame_ctrl_g5.v`. Modify runner (mục `"g5"`).

**Interfaces:**
- Produces: `tb/stubs/otfs_core_tapstub.v` định nghĩa `module otfs_core` cùng port với core thật, hành vi tối thiểu: `tx_done` sau 20 chu kỳ, `tx_len=N*(M+LCP)`; `rx_done` sau 20 chu kỳ; lưu 4 tap từ `csi_we/csi_idx/csi_wdata`; `tap_rdata = tap[tap_raddr]`; `tap_count = (rx_mode==1) ? csi_count : 0`, chốt tại `rx_start`; `bits_checked=2*M*N`, các kết quả khác 0. Chỉ dùng trong `tb_frame_ctrl_g5`; khi core G5 của Khôi có `tap_ram` thật thì chuyển TB sang core thật và xóa stub.
- `SET_CSI`: tap `k` ở `pl[1+12k ..]`: `delay:u16, reserved:u16, phase_inc:i32, I:i16, Q:i16` → `csi_idx=k`, `csi_wdata={Q, I, phase_inc, delay}`; `csi_count=count`; `csi_loaded=1`. `csi_loaded` xóa ở `START_TX`, `RELEASE`, `ABORT`.

- [ ] **Step 1: Viết `tb/tb_frame_ctrl_g5.v`** (`CAPS=8'h04`). Kiểm tra:
  - `set_csi_3_taps`: 3 tap ví dụ `static_two_tap`-like, `START_RX(mode 1, iters 8, λ=0x00000800)` → `00`; `READ_TAPS` → `count=3`, 36 byte khớp đúng 3 tap đã gửi.
  - `mode1_no_csi` → `02` (PLAN 7.2 G5).
  - `set_csi_bad`: `count=0`; `count=5`; `req_len=1+12*3+1`; ở `LOAD_RX` → `01`; mỗi ca `expect_unchanged` và `csi_loaded` không đổi.
  - `start_rx_mode1_bad`: `λ=0` → `02`; `iters=0` → `02`; `iters=17` → `02`.
  - `caps0_still_rejects`: instance `CAPS=0` → `SET_CSI` → `02`.
- [ ] **Step 2: Chạy, thấy FAIL** (`python tb/run_icarus.py g5`).
- [ ] **Step 3: Viết nhánh `SET_CSI`, kiểm mode 1** trong `START_RX`.
- [ ] **Step 4: Chạy lại** `g5`, `g4`, `g3`, `g0`. Expected: tất cả `PASS`.
- [ ] **Step 5: Commit** `"G5: SET_CSI, mode 1, READ_TAPS"`.

### Task 20: Mode 2, `timing = 0xFFFF`, `train`

**Files:** Modify `rtl/board/frame_ctrl.v`, `rtl/board/de2_115_top.v` (truyền `TRAIN_EN`), `tb/tb_frame_ctrl_g5.v`, `tb/stubs/otfs_core_tapstub.v`.

**Interfaces:**
- Consumes: port `otfs_core` G6 của Khôi. Khi bật training, `TX_AW`/`RX_AW` theo `LBURST`/`LRX` lớn nhất (`$clog2(TRAIN_EN*4096 + N*(M+LCP))`, `+32`); đổi cùng lúc với Khôi.
- Stub: `tap_count = 2` khi `rx_mode==2`, `tx_len = N*(M+LCP) + tx_train*4096`.

- [ ] **Step 1: Thêm ca** (`CAPS=8'h07, TRAIN_EN=1`):
  - `start_tx_train`: `flags=0x01` → `00`; `tx_bytes = 4*(144+4096)`.
  - `begin_rx_ffff`: `BEGIN_RX(4272, 0xFFFF)` → `00`.
  - `ffff_without_train`: frame `flags=0`, `BEGIN_RX(176, 0xFFFF)` → `02` (PLAN 7.2 G6).
  - `mode2_ok`: `START_RX(mode 2, 8, λ)` → `00`; `READ_TAPS` → `count=2`.
  - `mode2_no_train` → `02`.
- [ ] **Step 2: Chạy, thấy FAIL.**
- [ ] **Step 3: Sửa kiểm tham số** `START_TX`, `BEGIN_RX`, `START_RX` cho training và mode 2.
- [ ] **Step 4: Chạy lại** tất cả mốc. Expected: `PASS`.
- [ ] **Step 5: Commit** `"G6: training flag, self-sync timing and mode 2 in frame_ctrl"`.

---

## Bảng phủ spec

| Spec (SPEC_board_uart_ctrl_Thanh_v0.1) | Task |
|---|---|
| 6.3 `reset_sync`, `uart_tx`, `uart_rx`, `byte_fifo`, `crc32`, `cobs_*` | 1–6 |
| 7.1 kiểm gói, ưu tiên lỗi, timeout, `0x00` xóa khung | 8, 9, 18 |
| 7.2 bắt tay `req_ack` / `rsp_start` | 10, 11, 16 |
| 7.3 thứ tự kiểm, bảng opcode, độ dài payload cố định | 11, 14–17, 19, 20 |
| 7.4 `loopback_selftest`, `go` khi bận, điều kiện `pass` | 12, 13 |
| 7.5 LED | 11, 13, 18 |
| 8.2 latency | đo trong TB Task 8, 16 (in số chu kỳ; không assert vì đề xuất chưa chốt) |
| 8.4 P2 | `hello_p2` Task 11; AW theo tham số Task 14, 20 |
| 9.2–9.5 tiêu chí G0/G3/G4/G5-6 | 1–20 |
| 9.6 stub `otfs_core` | thu hẹp: chỉ dùng cho G5/G6 (Task 19), vì `otfs_core` thật của Khôi đã có TX+RX trên nhánh `khoi/code` |
| 11 rủi ro timeout adapter | Task 11 Step 7 |

## Việc phụ thuộc người khác

- Khôi: merge `khoi/code` vào `main` (hoặc đồng ý bạn merge vào nhánh mình) trước Task 12; `tap_ram` và đường CSI trước khi bỏ stub ở Task 19; port G6 khi bật training (Task 20).
- Tùng: `host/protocol.py` để đối chiếu vector (Task 7 Step 3); QSF/SDC, chân `KEY[1]`, nạp board (Task 11 Step 7, Task 13 Step 6, Task 18 Step 7); quyết định ai giữ `tb/g3.do`, `tb/g4.do`.
- Huy: `tb/vectors/p0/tx_iq.hex` cho Task 18 (có phương án dự phòng).
