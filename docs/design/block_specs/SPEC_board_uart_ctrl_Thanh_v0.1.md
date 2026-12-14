# Spec khối "Board, UART & Điều khiển" — phần việc của Thanh (ghi trong phân công là "Thành")

Phiên bản: v0.1 (bản nháp chờ duyệt) · Ngày: 11/12/2026 · Người phụ trách: Lương Xuân Thanh (phân công ghi "Thành")
Phạm vi mốc: G0 → G3 → G4 → G5/G6 (phần `frame_ctrl`) → G7 (hỗ trợ)

## 0. Cách đọc spec này

- Spec này **không thay** [Đặc tả v0.3](../OTFS_FPGA_SPEC_v0.3.md) và [PLAN](../PLAN_OTFS_DE2_115.md). Nó gom mọi thứ liên quan đến phần việc của Thanh vào một chỗ, thêm phần còn thiếu (latency, RAM, test plan, rủi ro, câu hỏi mở) để có thể bắt đầu viết RTL.
- Khi spec này lệch với Đặc tả v0.3 thì **theo Đặc tả v0.3** (CLAUDE.md: spec thắng plan về giao diện). Muốn đổi port thì sửa Đặc tả mục 8 trước.
- Mỗi mục có nhãn nguồn:
  - **[DOC …]**: lấy trực tiếp từ tài liệu, có chỉ mục. `SPEC` = OTFS_FPGA_SPEC_v0.3.md, `PLAN` = PLAN_OTFS_DE2_115.md, `G10` = docs/guide/10_phan_chia_cong_viec.md, `G9` = docs/guide/09_phan_chia_du_an.md.
  - **[DOC (đề xuất)]**: tài liệu có ghi nhưng chính tài liệu gắn nhãn "(đề xuất)", chưa được nhóm chốt.
  - **[SUY LUẬN]**: do người viết spec này suy ra hoặc đề xuất thêm, cần Thanh/nhóm xác nhận.
- Hiện trạng repo (11/12/2026): `rtl/`, `tb/`, `host/`, `model/`, `fpga/` chỉ có `.gitkeep`. Các thay đổi chưa commit trên đĩa chỉ là đổi line ending (CRLF), nội dung giống commit `b1bedb6`.

## 1. Khối được giao là gì

Nguồn: [DOC G10 "Tổng hợp công việc theo từng thành viên", mục 1] và [DOC G9 mục 1–2].

"Khối của Thành" là **toàn bộ phân hệ Board + Transport UART + Điều khiển frame**, tức mọi RTL nằm giữa chân vật lý của DE2-115 và port của `otfs_core`. Ranh giới với cặp Khôi + Huy là **port của `otfs_core`** (SPEC 8.5) [DOC G10 "Hai cặp làm việc"].

| Mốc | File / việc | Nguồn |
|---|---|---|
| G0 | `rtl/board/de2_115_top.v`, `reset_sync.v`, `frame_ctrl.v` (tối thiểu: `HELLO`, `GET_STATUS`); `rtl/transport/uart_rx.v`, `uart_tx.v`, `byte_fifo.v`, `cobs_codec.v` (`cobs_dec`, `cobs_enc`), `crc32.v`, `packet_endpoint.v`; `tb/g0.do` | DOC G10 G0 mục 3 |
| G3 | `rtl/board/loopback_selftest.v`; ca self-test trong testbench G3; tham số `SELFTEST` trong `de2_115_top.v` | DOC G10 G3 mục 3 |
| G4 | Hoàn thiện `frame_ctrl.v` (đủ opcode P0) + `packet_endpoint.v`; chạy pass `tb/g4.do` | DOC G10 G4 mục 3 |
| G5 | `frame_ctrl.v`: `SET_CSI`, `READ_TAPS`, `START_RX` mode 1 | DOC G10 G5 mục 3 |
| G6 | `frame_ctrl.v`: mode 2, `BEGIN_RX.timing = 0xFFFF`, `READ_TAPS` đọc bảng từ estimator | DOC G10 G6 mục 3 |
| G7 | Hỗ trợ kiểm giao tiếp UART khi build P2 | DOC G10 mục 1 |

Không thuộc phần của Thanh (nhưng là phụ thuộc trực tiếp): QSF/SDC/build/nạp board và `host/*.py` (Tùng); `otfs_core` và mọi khối bên trong (Khôi); `model/*.py` và vector (Huy) [DOC G10].

## 2. Vấn đề cần giải quyết

Cả nhóm cần một đường **PC ↔ FPGA tin cậy qua một cổng COM** (USB–RS-232, 115200 8N1) để PC đọc I/Q TX, chạy mô hình kênh, ghi I/Q RX và đọc kết quả BER theo từng `frame_id` [DOC SPEC 1, 2, 7]. Nếu đường này sai byte, nhận gói hỏng, hoặc đổi trạng thái khi gặp lỗi, thì không thể chứng minh G4 (10 frame, 2.560 bit, 0 lỗi, không mất/lặp frame) [DOC SPEC N2, N3]. Ngoài ra G3 cần một bộ điều khiển thay PC để chạy ≥ 10⁶ bit trên board không qua UART [DOC SPEC 8.4 `loopback_selftest`].

Phần việc này nằm trên đường găng: G4 là "mốc phải đạt" của cả hai phương án lịch [DOC G10 "Rủi ro"], và G4 không thể qua nếu `packet_endpoint` + `frame_ctrl` chưa xong.

## 3. Mục tiêu (đo được)

1. **G0:** `vsim -c -do tb/g0.do` pass toàn bộ ca ở mục 9.2; trên board `HELLO` trả đúng payload `00 00 00 10 00 08 00 02 00 80 84 1E 00` và `GET_STATUS` trả state 0, không sai byte nào [DOC PLAN 7.2 G0, G10 G0 mục 4].
2. **G3:** `loopback_selftest` với `FRAMES=3` trong mô phỏng cho `pass=1, frames_done=3, bits_total=768`; trên board 4.000 frame, `bits_total=1.024.000`, `errors_total=0`, `LEDG[5]=1` [DOC PLAN 7.2 G3].
3. **G4:** `tb/g4.do` pass: mỗi ô "kiểm tham số" của bảng `frame_ctrl` có một ca sai trả đúng status và **không đổi** `state`, `active_frame_id`; chuỗi một frame identity trả `(256, 0)`; hai frame liền nhau; `ABORT` giữa `LOAD_RX` rồi frame mới chạy xong [DOC PLAN 7.2 G4, SPEC 8.4].
4. **G4 board (cùng Tùng):** 10 frame identity P0 liên tiếp, đủ 10 ID, `sum(bits_checked)=2560`, `sum(bit_errors)=0`, `link_errors` không tăng trong phiên [DOC SPEC N2; phần `link_errors` là SUY LUẬN].
5. **Timing:** phân hệ của Thanh không nằm trên đường timing xấu nhất ở 50 MHz (slack ≥ 0 trong báo cáo Quartus của Tùng) [DOC SPEC N5 cho cả thiết kế; áp riêng cho phân hệ là SUY LUẬN].

## 4. Ngoài phạm vi (non-goals)

| Không làm | Lý do |
|---|---|
| Mọi khối bên trong `otfs_core` (FFT, PRBS, CP, BER, CG, estimator…) | Thuộc Khôi; ranh giới là port `otfs_core` [DOC G10] |
| QSF/SDC, build Quartus, nạp `.sof`, chạy lab | Thuộc Tùng [DOC G10 G0] (Thanh chỉ cung cấp tên port/tham số top-level) |
| Phần mềm PC (`host/protocol.py`, `serial_link.py`, `bridge.py`, `report.py`) | Thuộc Tùng [DOC G10 G0, G4] |
| Flow control RTS/CTS, XON/XOFF; baud khác 115200 | SPEC 2 và 8.3: tắt flow control, không dùng RTS/CTS |
| Nhiều frame đồng thời, streaming liên tục, Ethernet | SPEC 12 |
| FPGA tự gửi lại gói, phát hiện gói lặp theo `seq` | PLAN 6.1: FPGA chỉ echo `seq`; việc khôi phục do PC (`GET_STATUS`/`ABORT`) [DOC] |
| Nhiều miền clock, PLL | SPEC 8.1: một miền 50 MHz, UART dùng bộ đếm chia |

## 5. Người dùng của khối (user stories)

- Là **Tùng (viết host)**, tôi muốn mọi request sai (CRC, độ dài, version, ID, offset) đều bị từ chối mà **không đổi trạng thái** để host có thể khôi phục bằng `GET_STATUS`/`ABORT` mà không đoán mò.
- Là **Tùng (lab)**, tôi muốn `HELLO` trả profile của bitstream và `LEDG[0]` nháy 1 Hz để biết ngay board đã nạp đúng và UART đúng chiều.
- Là **Khôi (otfs_core)**, tôi muốn `frame_ctrl` và `loopback_selftest` chỉ dùng đúng port ở SPEC 8.5, phát `tx_start`/`rx_start` một chu kỳ khi core rảnh, để tôi test core độc lập.
- Là **người chấm demo**, tôi muốn đối chiếu một frame từ màn hình tới log bằng `frame_id` và thấy `link_errors` để biết lỗi nằm ở đường truyền hay ở thuật toán [DOC SPEC N6, N7].
- Ca biên: PC timeout giữa gói → gửi một byte `0x00` → FPGA bỏ khung dở, gói kế tiếp vẫn nhận được [DOC SPEC 8.4 `packet_endpoint`].

## 6. Giao diện và kiểu dữ liệu

### 6.1. Quy ước chung [DOC SPEC 8.1]

- Một clock `clk` 50 MHz. Reset `rst` đồng bộ, mức 1, từ `reset_sync`. Sau reset: mọi `m_valid=0`, bộ đếm về 0, FSM về nghỉ.
- Stream `valid/ready`: truyền khi `valid && ready`; khi `valid=1, ready=0` phải giữ nguyên `valid`, `data` (và `sof/eof/last` nếu có). `m_valid` không phụ thuộc tổ hợp vào `m_ready`.
- Lệnh: `start` xung 1 chu kỳ, chỉ hiệu lực khi `busy=0`.
- RAM đồng bộ, đọc trễ đúng 1 chu kỳ.
- Bộ đếm 32 bit không dấu, **bão hòa** ở `0xFFFFFFFF`.

### 6.2. Kiểu dữ liệu mà phân hệ này chạm tới

| Kiểu | Dùng ở đâu trong phần của Thanh | Nguồn |
|---|---|---|
| byte stream 8 bit (`valid/ready/data`, thêm `last` ở `cobs_enc` và `rb_*`) | `uart_rx` → FIFO → `packet_endpoint` → `frame_ctrl` và chiều ngược lại | DOC SPEC 8.4 |
| `iq16` 32 bit `{Q[15:0], I[15:0]}` Q2.14 | `READ_TX` đọc `txr_rdata`; `WRITE_RX` ghi `rxw_wdata`; thứ tự byte trên dây `I_lo, I_hi, Q_lo, Q_hi` | DOC SPEC 3.1, 8.1 |
| tap 80 bit `{Q[15:0], I[15:0], phase_inc[31:0], delay[15:0]}` | `SET_CSI` → `csi_wdata`; `READ_TAPS` ← `tap_rdata` (G5/G6) | DOC SPEC 8.5 |
| `bitpair`, `iq24` | **Không** đi qua phân hệ này (chỉ nằm trong `otfs_core`) | SUY LUẬN từ cây module SPEC 8.2 |

Lưu ý: tín hiệu `sof/eof` của stream chung không có trong khối của Thanh; khung gói được đánh dấu bằng delimiter `0x00` (phía dây) và `s_last`/`rb_last` (phía byte thô) [DOC SPEC 8.4].

### 6.3. Port từng khối

Port chép nguyên từ SPEC 8.3–8.4, chỉ thêm cột nguồn và các tham số suy ra.

**`de2_115_top`** [DOC SPEC 8.3]: `CLOCK_50` (PIN_Y2), `KEY[0]` reset mức 0 (PIN_M23), `KEY[1]` go self-test (G3), `UART_RXD` (PIN_G12), `UART_TXD` (PIN_G9), `LEDG[8:0]`, `LEDR[17:0]`. Tham số `PROFILE_ID` (0/2), `SELFTEST` (0/1).
- [SUY LUẬN] Thêm tham số `CAPS[7:0]` (mặc định 0) truyền xuống `frame_ctrl` cho `HELLO` và kiểm mode, vì `caps` đổi theo build G4/G5/G6. Chân `KEY[1]` lấy từ QSF Terasic (Tùng xác nhận).
- [SUY LUẬN] `SELFTEST=1`: không instantiate `frame_ctrl`; UART có thể giữ hoặc bỏ. Đề xuất bỏ hẳn (`UART_TXD=1`) để build G3 gọn, đúng câu "thay `frame_ctrl` và UART" ở SPEC 8.3.

**`reset_sync`** [DOC SPEC 8.3]: `clk`, `rst_n_async`, `rst`. Bật `rst` ngay khi `rst_n_async=0` (bất đồng bộ), nhả sau 2 cạnh lên `clk`.

**`uart_rx`** [DOC SPEC 8.4]: tham số `CLK_HZ=50_000_000`, `BAUD=115200`, `DIV=434`. Port `rxd`, `m_valid` (xung), `m_data[7:0]`, `frame_err` (xung, byte bị bỏ). 2 FF đồng bộ; kiểm lại start bit ở 217 chu kỳ; lấy mẫu giữa bit. Không có `m_ready`.

**`uart_tx`** [DOC SPEC 8.4]: `s_valid`, `s_ready` (=1 khi rảnh), `s_data[7:0]`, `txd` (nghỉ mức 1). 8N1, LSB trước, byte kế phát ngay sau stop bit.

**`byte_fifo`** [DOC SPEC 8.4]: `DEPTH=1024`; ghi `s_valid/s_ready/s_data` (`s_ready=0` khi đầy); đọc FWFT `m_valid/m_ready/m_data`; `overflow` (xung khi ghi lúc đầy, byte bỏ); `level[10:0]`.

**`crc32`** [DOC SPEC 8.4]: `clear`, `en`, `data[7:0]`, `crc[31:0]` (hợp lệ chu kỳ sau `en`). ISO-HDLC: đa thức đảo `0xEDB88320`, init `0xFFFFFFFF`, xorout `0xFFFFFFFF`, LSB trước.

**`cobs_dec`** [DOC SPEC 8.4]: `s_valid/s_ready/s_data` (có delimiter), `m_valid/m_ready/m_data`, `end_valid`, `end_err`. Hai `0x00` liền nhau là khung rỗng, bỏ qua.

**`cobs_enc`** [DOC SPEC 8.4]: `s_valid/s_ready/s_data/s_last`, `m_valid/m_ready/m_data`; đệm nội 254 byte; kết thúc bằng đúng một `0x00`.

**`packet_endpoint`** [DOC SPEC 8.4]: tham số `MAX_PAYLOAD=520`, `TIMEOUT_CYC=500_000`. Port: `s_*` (từ FIFO RX), `m_*` (ra FIFO TX), `req_valid`, `req_ack`, `req_opcode[7:0]`, `req_seq[15:0]`, `req_frame_id[31:0]`, `req_len[15:0]`, `pl_raddr[9:0]`, `pl_rdata[7:0]` (trễ 1), `rsp_start`, `rsp_opcode[7:0]`, `rsp_seq[15:0]`, `rsp_frame_id[31:0]`, `rsp_len[15:0]`, `rb_valid/rb_ready/rb_data[7:0]/rb_last`, `rsp_busy`, `err_pulse`, `err_code[2:0]` (1 COBS, 2 độ dài, 3 CRC, 4 version/reserved, 5 timeout, 6 tràn bộ đệm).

**`frame_ctrl`** [DOC SPEC 8.4]: `req_*`, `pl_*`, `rsp_*`, `rb_*` đối xứng `packet_endpoint`; port điều khiển `otfs_core` đối xứng SPEC 8.5; `link_err_in`; `state[2:0]`; `link_errors[31:0]`.

**`loopback_selftest`** [DOC SPEC 8.4]: tham số `FRAMES=4000`, `SEED0=0x12345678`; `go` (cạnh xuống `KEY[1]`), port điều khiển `otfs_core`, `busy`, `pass`, `frames_done`, `bits_total`, `errors_total` (32 bit).

**Port `otfs_core` mà phân hệ này điều khiển** [DOC SPEC 8.5]:

| Nhóm | Tín hiệu (chiều nhìn từ `otfs_core`) | Ai dùng |
|---|---|---|
| Hủy | `core_abort` in | `frame_ctrl` (ABORT) |
| TX | `tx_start, tx_seed[31:0], tx_train` in; `tx_busy, tx_done, tx_len[15:0]` out | cả hai |
| Đọc TX RAM | `txr_addr[AW-1:0]` in, `txr_rdata[31:0]` out (chỉ khi `tx_busy=0`) | `READ_TX`, self-test copy |
| Ghi RX RAM | `rxw_we, rxw_addr[AW-1:0], rxw_wdata[31:0]` in | `WRITE_RX`, self-test copy |
| RX | `rx_start, rx_mode[1:0], rx_timing[15:0], rx_train, rx_max_iters[7:0], rx_lambda_q16[31:0]` in; `rx_busy, rx_done` out | cả hai |
| CSI (G5) | `csi_we, csi_idx[1:0], csi_wdata[79:0], csi_count[2:0]` in | `SET_CSI` |
| Tap (G5/G6) | `tap_raddr[1:0]` in; `tap_rdata[79:0], tap_count[7:0]` out | `READ_TAPS` |
| Kết quả | `bits_checked, bit_errors, tx_cycles, rx_cycles, clip_tx, clip_rx, flags` (32), `cg_iters[7:0]`, `sync_offset[15:0]` out | `READ_RESULT`, self-test |
| Debug | `inject_err` in | [SUY LUẬN] `frame_ctrl` buộc 0; self-test buộc 0 (ca `inject_err` là của testbench G3 phía Khôi) |

**Tap RAM** [GIẢ ĐỊNH, cần Khôi xác nhận trước G5 trên core thật]: `tap_rdata` là đầu ra đã đăng ký (registered) với độ trễ đọc đúng 1 chu kỳ, giống `txr_rdata`/`pl_rdata`, nghĩa là tap `i` hợp lệ ở chu kỳ ngay sau khi `tap_raddr = i`. `frame_ctrl` (pha `P_TAPS`) dựa vào giả định này; testbench G5 dùng stub có đúng độ trễ này.

`AW = $clog2(depth)`, P0: `tx_ram` 144 → AW 8, `rx_ram` 176 → AW 8 [DOC SPEC 8.1, 8.6; giá trị AW là SUY LUẬN].

## 7. Hành vi

### 7.1. Khung gói và kiểm tra trong `packet_endpoint` [DOC SPEC 7, 8.4; PLAN 6.1]

Trên dây: `COBS(header12 || payload || crc32_le) || 0x00`. Header `<BBHIHH`: `version, opcode, seq, frame_id, payload_len, reserved`, little-endian.

Nhận gói khi đủ cả 4 điều kiện, nếu không thì bỏ gói, phát `err_pulse` + `err_code`, không phát `req_valid`:
1. `16 ≤ L ≤ 536` (L là độ dài sau giải mã COBS).
2. `payload_len == L − 16`.
3. CRC của `L − 4` byte đầu bằng 4 byte cuối (LE).
4. `version == 1` và `reserved == 0`.

Thêm: khung COBS sai cấu trúc → code 1; vượt bộ đệm 1.024 byte → code 6; không có byte mới trong `TIMEOUT_CYC` khi đang nhận dở → code 5 (timeout là "(đề xuất)" trong SPEC). Khi `req_valid=1` giữ `s_ready=0`.

[SUY LUẬN] Thứ tự ưu tiên khi một gói vi phạm nhiều điều kiện: COBS(1) > tràn(6) > độ dài(2) > CRC(3) > version/reserved(4). Testbench chỉ tạo mỗi ca một lỗi nên thứ tự này không ảnh hưởng nghiệm thu, nhưng cần cố định để RTL và test khớp.

[SUY LUẬN] Byte `0x00` do host gửi để xóa khung dở sẽ kết thúc khung dở như một khung lỗi (thường code 2 hoặc 3), nên `link_errors` tăng 1. Đây là hành vi mong đợi, host nên bỏ qua mức tăng này khi tự khôi phục.

Response: header `(1, rsp_opcode, rsp_seq, rsp_frame_id, rsp_len, 0)`, rồi `rsp_len` byte từ `rb_*`, rồi CRC LE, tất cả qua `cobs_enc`. `rsp_busy=1` từ `rsp_start` đến khi `0x00` cuối vào FIFO TX.

### 7.2. Bắt tay `packet_endpoint` ↔ `frame_ctrl` [SUY LUẬN, SPEC chỉ cho tên tín hiệu]

1. `req_valid` lên → `frame_ctrl` đọc header từ `req_*`, đọc payload qua `pl_raddr/pl_rdata` (trễ 1).
2. `frame_ctrl` quyết định status, chốt `rsp_*` bằng `rsp_start` (chỉ khi `rsp_busy=0`).
3. `frame_ctrl` đẩy đúng `rsp_len` byte qua `rb_*`, byte cuối có `rb_last`.
4. `frame_ctrl` phát `req_ack` **sau khi** đã đọc xong payload (với `WRITE_RX`: sau khi ghi xong `rx_ram`), để bộ đệm request không bị ghi đè khi còn đang đọc.
5. Mỗi request hợp lệ nhận **đúng một** response. Gói bị `packet_endpoint` bỏ thì không có response (host timeout) [DOC PLAN 6.1].

### 7.3. FSM `frame_ctrl` [DOC SPEC 7, 8.4; PLAN 2, 6.1]

Trạng thái trên dây: `IDLE=0, MAKE_TX=1, TX_READY=2, LOAD_RX=3, RX_READY=4, RUN_RX=5, DONE=7` (6 dành riêng).

```text
IDLE ─START_TX─► MAKE_TX ─tx_done─► TX_READY ─BEGIN_RX─► LOAD_RX ─COMMIT_RX─► RX_READY
RX_READY ─START_RX─► RUN_RX ─rx_done─► DONE ─RELEASE─► IDLE
ABORT: mọi trạng thái → IDLE
```

Thanh ghi: `active_frame_id`, `train`, `tx_bytes`, `rx_count` (mẫu), `rx_written` (byte), `timing`, `csi_loaded`, `link_errors`.

Thứ tự kiểm mỗi request (DOC (đề xuất) SPEC 8.4); lỗi đầu tiên quyết định status; request lỗi **không đổi thanh ghi nào**:
1. Opcode lạ → `BAD_ARG`.
2. Sai quy tắc `frame_id` → `BAD_FRAME_ID`. `HELLO`, `GET_STATUS`, `ABORT` cần `frame_id=0`; `START_TX` cần `≠0`; còn lại cần `== active_frame_id`.
3. Lõi đang chạy (`MAKE_TX`, `RUN_RX`) và lệnh cần trạng thái khác → `BUSY`; sai trạng thái trường hợp khác → `BAD_STATE`.
4. Tham số sai → `BAD_ARG` hoặc `BAD_OFFSET`.

Bảng opcode (P0 + G5/G6) [DOC SPEC 8.4, PLAN 6.1]:

| Opcode | Req payload | Trạng thái | Kiểm tham số | Hành động / response sau status | Mốc |
|---|---|---|---|---|---|
| `01 HELLO` | rỗng | bất kỳ | — | `profile:u8, caps:u8, M:u16, N:u16, Lcp:u16, Fs:u32` (rsp_len 13) | G0 |
| `03 GET_STATUS` | rỗng | bất kỳ | — | `state:u8, active_frame_id:u32, tx_bytes:u32, rx_written:u32, link_errors:u32` (rsp_len 18). `tx_bytes=0` trước TX_READY | G0 |
| `02 START_TX` | `seed:u32, flags:u8` | IDLE | `seed≠0`; `flags[7:1]=0`; `flags[0]=1` cần `TRAIN_EN=1` | lưu ID, `train`; `tx_start`; → MAKE_TX; OK ngay. `tx_done` → TX_READY, `tx_bytes=4*tx_len` | G4 |
| `04 READ_TX` | `offset:u32, length:u16` | TX_READY | `offset%4=0`, `length%4=0`, `4≤length≤512`, `offset+length≤tx_bytes`; sai → `BAD_OFFSET` | `offset:u32` + `length` byte I/Q từ mẫu `offset/4` (rsp_len `5+length`) | G4 |
| `05 BEGIN_RX` | `sample_count:u32, timing:u16` | TX_READY | `sample_count==tx_len+32`; `timing≤16`, hoặc `0xFFFF` khi `train=1` và `caps[0]=1` | lưu, `rx_written=0` → LOAD_RX | G4 (0xFFFF ở G6) |
| `06 WRITE_RX` | `offset:u32, iq_bytes` | LOAD_RX | `offset==rx_written`; `len=req_len−4`, `4≤len≤512`, `len%4=0`; `offset+len≤4*sample_count`; sai → `BAD_OFFSET` | ghi `rx_ram` từ mẫu `offset/4`, cộng `rx_written`; trả `next_offset:u32` **sau khi ghi xong** | G4 |
| `07 COMMIT_RX` | rỗng | LOAD_RX | `rx_written==4*sample_count`, sai → `BAD_STATE` (đề xuất) | → RX_READY | G4 |
| `08 SET_CSI` | `count:u8` + `count`×12 byte | RX_READY | `caps[2]=1`; `count=1..4`; `req_len==1+12*count` | ghi `tap_ram`, `csi_loaded=1` | G5 |
| `09 START_RX` | `mode:u8, max_iters:u8, lambda_q16:u32` | RX_READY | mode có trong caps (0 luôn có); mode 1 cần `csi_loaded`; mode 2 cần `train=1`; mode≥1 cần `λ>0`, `max_iters=1..16` | `rx_start` → RUN_RX; `rx_done` → DONE | G4 (mode 1: G5, mode 2: G6) |
| `0A READ_RESULT` | rỗng | DONE | — | `bits_checked, bit_errors, tx_cycles, rx_cycles, clip_tx, clip_rx, flags` (u32), `cg_iters:u8, tap_count:u8, sync_offset:u16` (rsp_len 33) | G4 |
| `0D READ_TAPS` | rỗng | DONE | — | `count:u8` + tap theo định dạng `SET_CSI`; mode 0 trả `count=0` | G4 (trả 0) / G5–G6 |
| `0B RELEASE` | rỗng | DONE | — | `active_frame_id=0` → IDLE | G4 |
| `0C ABORT` | rỗng, ID 0 | bất kỳ | — | `core_abort`, xóa thanh ghi frame → IDLE | G4 |

Response lỗi có `rsp_len=1` (chỉ status). Status: `0 OK, 1 BAD_STATE, 2 BAD_ARG, 3 BAD_FRAME_ID, 4 BAD_OFFSET, 5 BUSY, 6 INTERNAL` [DOC PLAN 6.1].

Ở G0, `frame_ctrl` chỉ xử lý `HELLO`, `GET_STATUS`; mọi opcode khác trả `BAD_ARG`, `caps=0` [DOC PLAN 7.2 G0].

[SUY LUẬN, cần chốt] Độ dài payload cố định sai so với opcode (vd. `START_TX` có `req_len≠5`, `HELLO` có `req_len≠0`) trả `BAD_ARG` ở bước 4. SPEC chỉ ghi rõ quy tắc độ dài cho `WRITE_RX` và `SET_CSI`.

[SUY LUẬN] Thứ tự byte khi gửi `READ_TX`: mỗi mẫu đọc `txr_addr = offset/4 + i`, đợi 1 chu kỳ, gửi `rdata[7:0], rdata[15:8], rdata[23:16], rdata[31:24]` (= `I_lo, I_hi, Q_lo, Q_hi`). `WRITE_RX` ghép ngược lại rồi phát `rxw_we` một lần mỗi 4 byte.

[SUY LUẬN] `READ_TAPS` đóng gói `tap_rdata` theo thứ tự `delay:u16, reserved:u16 (=0), phase_inc:i32, I:i16, Q:i16`.

### 7.4. `loopback_selftest` [DOC SPEC 8.4]

Với mỗi frame `j = 0..FRAMES−1`: (1) `tx_start` với seed `SEED0 + j` (bỏ seed 0); (2) chép `tx_len` mẫu `tx_ram → rx_ram` cùng địa chỉ rồi ghi thêm 32 mẫu 0; (3) `rx_start` mode 0, timing 0; (4) cộng `bits_checked`, `bit_errors` vào tổng. `pass = (frames_done==FRAMES && errors_total==0)`.

[SUY LUẬN]
- `go` lấy cạnh xuống của `KEY[1]` sau 2 FF đồng bộ; bỏ qua `go` khi `busy=1`. Phím dội (bounce) chỉ có thể kích một lần vì sau lần đầu `busy=1` trong cả nghìn chu kỳ; nếu thấy kích lặp trên board thì thêm bộ chống dội ~10 ms.
- `go` mới sau khi xong thì xóa tổng và chạy lại.
- Nếu một frame có `flags≠0` thì vẫn cộng (frame lỗi đã trả `(0,0)`), và `pass` thêm điều kiện `bits_total == FRAMES*2*MN` để không "đạt" khi core trả 0 bit. Đề xuất này chặt hơn SPEC, cần nhóm đồng ý.

### 7.5. LED [DOC (đề xuất) SPEC 8.3]

`LEDG[0]` nhịp 1 Hz (đếm 25.000.000 chu kỳ rồi đảo); `LEDG[3:1]` = `state`; `LEDG[4]` = `tx_busy|rx_busy`; `LEDG[5]` = `pass` (build G3); `LEDR[0]` lỗi đường truyền dính tới reset; `LEDR[1]` frame gần nhất `bit_errors≠0`; `LEDR[2]` frame gần nhất có clip TX/RX.

## 8. Độ rộng bit, thời gian, latency, RAM

### 8.1. Số liệu UART

| Đại lượng | Giá trị | Nguồn |
|---|---|---|
| `DIV` | 434 chu kỳ/bit (baud thực ≈ 115.207, lệch +0,006%) | DOC SPEC 8.4; lệch là SUY LUẬN |
| Thời gian 1 byte 8N1 | 10 × 434 × 20 ns = 86,8 µs | SUY LUẬN |
| `TIMEOUT_CYC` | 500.000 = 10 ms ≈ 115 thời gian byte | DOC SPEC 8.4 |
| Gói lớn nhất sau COBS | L ≤ 536 → tối đa 539 byte mã + `0x00` = 540 byte | DOC SPEC 8.4 ("khoảng 540") |
| `HELLO` request trên dây | 16 byte thô → 18 byte | SUY LUẬN |
| Response `READ_TX` 512 byte | payload 517 → L 533 → ≤ 537 byte trên dây | SUY LUẬN |
| Số giao dịch một frame P0 R0 | 10 (`START_TX`, `READ_TX`×2, `BEGIN_RX`, `WRITE_RX`×2, `COMMIT_RX`, `START_RX`, `READ_RESULT`, `RELEASE`) | SUY LUẬN từ PLAN 7.2 G4 |
| Byte I/Q P0 mỗi chiều | 576 TX (chunk 512 + 64), 704 RX (512 + 192) | DOC SPEC 3.2, PLAN G4 |

### 8.2. Latency nội bộ [SUY LUẬN, chưa có trong docs]

Phân hệ này không có yêu cầu latency cứng trong tài liệu, vì UART chậm hơn logic hàng nghìn lần. Ngân sách đề xuất để test có ngưỡng cụ thể:

| Đường | Ngân sách |
|---|---|
| `uart_rx`: giữa stop bit → `m_valid` | ≤ 3 chu kỳ |
| Delimiter `0x00` vào `packet_endpoint` → `req_valid` hoặc `err_pulse` | ≤ 16 chu kỳ |
| `req_valid` → `rsp_start` (lệnh không chờ core) | ≤ 32 chu kỳ |
| `rb_*` đẩy payload response | ≥ 1 byte / 2 chu kỳ (không phải nút cổ chai) |
| `WRITE_RX` 512 byte: `req_valid` → `req_ack` | ≤ 1.100 chu kỳ |
| `ABORT` → `core_abort` | ≤ 2 chu kỳ (core cần thêm ≤ 4 chu kỳ để về nghỉ, DOC SPEC 8.5) |

### 8.3. RAM và tài nguyên

| Bộ nhớ | Kích thước | Nguồn |
|---|---|---|
| FIFO RX, FIFO TX | 2 × 1.024 × 8 bit | DOC SPEC 8.4, 8.6 |
| Bộ đệm request trong `packet_endpoint` | 1.024 × 8 bit | DOC SPEC 8.4, 8.6 |
| Bộ đệm `cobs_enc` | 254 × 8 bit | DOC SPEC 8.4 |
| Ước lượng M9K | ~4 khối (mỗi M9K 1.024 × 9) trên 432 khối của EP4CE115 | SUY LUẬN |

Không dùng bộ nhân. Logic ước lượng vài trăm đến ~2.000 LE (< 2% của 114.480 LE) [SUY LUẬN, xác nhận bằng báo cáo Quartus của Tùng].

### 8.4. P0 và P2

Phân hệ này gần như không đổi giữa P0 và P2: `READ_TX`/`WRITE_RX` vẫn chunk ≤ 512 byte. Khác biệt: `AW` của `txr_addr`/`rxw_addr` tăng (P2 có training: `LRX=8.736` → AW 14); `tx_bytes`, `rx_written`, `offset` đều đã 32 bit. `HELLO` lấy `PROFILE_ID, M, N, LCP` từ tham số [DOC SPEC 8.1; AW P2 là SUY LUẬN].

## 9. Yêu cầu, tiêu chí nghiệm thu và test plan

### 9.1. Mức ưu tiên

- **P0 (bắt buộc):** toàn bộ G0, `loopback_selftest` G3, `frame_ctrl` đủ opcode P0 + `tb/g4.do` ở G4. Thiếu một trong số này thì không có demo tối thiểu.
- **P1 (nên có):** `SET_CSI`, `READ_TAPS`, mode 1 (G5); mode 2 và `timing=0xFFFF` (G6). Phụ thuộc Khôi xong `tap_ram`/estimator.
- **P2 (chuẩn bị cho sau):** chạy với P2 (AW lớn hơn, `TRAIN_EN=1`), không cần đổi giao thức.

### 9.2. G0 — tiêu chí nghiệm thu (mỗi ca một assertion trong `tb/g0.do`) [DOC PLAN 7.2 G0 trừ chỗ ghi SUY LUẬN]

- [ ] `uart_rx` nhận `00 FF 55 AA` ở baud danh định và lệch ±2%, đúng `m_data`.
- [ ] `uart_rx` nhận byte liền nhau không khoảng nghỉ [DOC SPEC 8.4].
- [ ] Stop bit bằng 0 → `frame_err`, không có `m_valid`.
- [ ] `byte_fifo`: burst vượt biên FIFO (ghi khi đầy → `overflow`, byte bị bỏ; dữ liệu còn lại đúng thứ tự) [DOC G10 G0 mục 4].
- [ ] `crc32("123456789") = 0xCBF43926`.
- [ ] `cobs_enc`/`cobs_dec` khớp vector: `[]`, `[00]`, `[11 22 00 33] ↔ 03 11 22 02 33`, 254 và 255 byte khác 0; hai `0x00` liền nhau không phát `end_valid`.
- [ ] `packet_endpoint` với `TIMEOUT_CYC=1000`: CRC sai → 3, độ dài sai → 2, version sai → 4, khung dở quá timeout → 5. Sau mỗi ca, một `HELLO` hợp lệ vẫn ra `req_valid`.
- [ ] End-to-end `uart_rx → … → uart_tx`: `HELLO` trả payload `00 00 00 10 00 08 00 02 00 80 84 1E 00`.
- [ ] [SUY LUẬN] `GET_STATUS` ở IDLE trả `00 00 00000000 00000000 00000000 <link_errors>`; một opcode khác (vd. `START_TX`) ở G0 trả `BAD_ARG`; `HELLO` với `frame_id≠0` trả `BAD_FRAME_ID`.
- [ ] [SUY LUẬN] Mọi stream có ca stall ngẫu nhiên ở phía `m_ready` (FIFO TX, `cobs_enc`), kiểm dữ liệu giữ nguyên khi `valid && !ready` [DOC SPEC 8.7 yêu cầu stall cho khối có stream].
- [ ] `vsim -c -do tb/g0.do` trả mã thoát khác 0 khi có assertion sai [DOC PLAN 7.2].
- [ ] Board (Tùng chạy, Thanh hỗ trợ debug): `LEDG[0]` 1 Hz; `SerialLink("COMx",115200,2).transact(0x01,0,b"")` trả `(0, 000010000800020080841e00)`; `GET_STATUS` trả state 0.

### 9.3. G3

- [ ] Mô phỏng `loopback_selftest` `FRAMES=3`: `pass=1`, `frames_done=3`, `bits_total=768` [DOC PLAN 7.2 G3].
- [ ] `de2_115_top` với `SELFTEST=1` elaborate được, `KEY[1]` → `go` [DOC].
- [ ] [SUY LUẬN] Ca core trả `bits_checked=0` (frame có cờ lỗi) → `pass=0`.
- [ ] Board: 4.000 frame, `bits_total=1.024.000`, `errors_total=0`, `LEDG[5]=1`, ghi `tx_cycles`/`rx_cycles` (Tùng đo) [DOC].

### 9.4. G4

- [ ] Mỗi ô "kiểm tham số" trong bảng 7.3 có một ca sai, trả đúng status; `state`, `active_frame_id` không đổi [DOC SPEC 8.4].
- [ ] Chuỗi `START_TX → READ_TX×2 → BEGIN_RX → WRITE_RX×2 → COMMIT_RX → START_RX(0) → READ_RESULT` với identity trả `(256, 0)` [DOC PLAN G4].
- [ ] Hai frame liền nhau; `ABORT` giữa `LOAD_RX` rồi frame mới xong [DOC].
- [ ] Lệnh trong `MAKE_TX` → `BUSY`; `COMMIT_RX` thiếu mẫu → `BAD_STATE`; `SET_CSI` với `caps=0` → `BAD_ARG` [DOC].
- [ ] CRC sai, sai ID, sai offset, thiếu chunk, timeout giữa gói: không đổi trạng thái, gói kế tiếp chạy [DOC G10 G4 mục 4].
- [ ] [SUY LUẬN] `GET_STATUS` sau mỗi bước trả `tx_bytes=576`, `rx_written` tăng đúng 512 rồi 704.
- [ ] [SUY LUẬN] `link_errors` tăng đúng 1 cho mỗi gói lỗi đã bơm và bão hòa ở `0xFFFFFFFF` (ca force giá trị).

### 9.5. G5/G6 (P1)

- [ ] `START_RX.mode=1` khi chưa `SET_CSI` → `BAD_ARG`; `SET_CSI` `count=0`/`5` hoặc `req_len` sai → `BAD_ARG` [DOC PLAN G5, SPEC 8.4].
- [ ] `SET_CSI` 3 tap rồi `READ_TAPS` sau `DONE` trả lại đúng 3 tap đó (mode 1) [SUY LUẬN].
- [ ] `BEGIN_RX.timing=0xFFFF` khi `train=0` → `BAD_ARG` [DOC PLAN G6].

### 9.6. Cách làm testbench [SUY LUẬN]

- Verilog-2001 thuần, không dùng tính năng chỉ có trên Questa, để chạy được cả Icarus (như quy ước của Khôi [DOC G10]) và Questa.
- Một testbench cho mỗi khối (`tb/tb_uart_rx.v`, `tb_uart_tx.v`, `tb_byte_fifo.v`, `tb_crc32.v`, `tb_cobs.v`, `tb_packet_endpoint.v`, `tb_frame_ctrl.v`, `tb_top_g0.v`) và `tb/g0.do` gọi tất cả.
- Task Verilog `send_uart_byte` (bit-bang `rxd` với chu kỳ bit chỉnh được để thử ±2%) và `recv_uart_byte`.
- Vector gói (đã COBS + CRC) sinh bằng `host/protocol.py` của Tùng, ghi ra `tb/vectors/g0/*.hex`; nhúng trực tiếp trong `g0.do` các vector COBS cố định như PLAN yêu cầu.
- **Stub `otfs_core`** (`tb/stubs/otfs_core_stub.v`, cùng port SPEC 8.5): `tx_done` sau K chu kỳ, `tx_ram` chứa mẫu có quy luật, `rx_done` trả `(256, 0)` hoặc kết quả cấu hình được. Dùng để viết và test `frame_ctrl` G4 và `loopback_selftest` **trước khi** Khôi xong `otfs_core`. Không đưa stub vào build Quartus.

## 10. Phụ thuộc

| Cần gì | Từ ai | Khi nào | Nguồn |
|---|---|---|---|
| Port `otfs_core` chốt (SPEC 8.5) | Khôi (cả nhóm chốt) | CP1 | DOC G10 CP1 |
| `otfs_core` TX+RX bypass chạy được | Khôi | trước khi nghiệm thu G3 | DOC G10 CP2 |
| `host/protocol.py` (vector gói), `SerialLink` | Tùng | G0 | DOC G10 G0 |
| QSF/SDC, chân `KEY[1]`, build và nạp | Tùng | G0, G3, G4 | DOC G10 |
| Đọc counter G3 (SignalTap / In-System Sources & Probes) | Tùng | G3 | DOC SPEC 8.4 |
| `tap_ram`, đường CSI trong `otfs_core` | Khôi | G5 | DOC G10 G5 |
| `training_gen`, `frame_sync`, `channel_estimator`, `caps[0..1]` | Khôi | G6 | DOC G10 G6 |
| `frame_ctrl` G4 xong | Tùng cần để chạy `bridge.py` trên board | G4 | DOC G10 G4 |

## 11. Rủi ro

| Rủi ro | Ảnh hưởng | Giảm thiểu |
|---|---|---|
| **Trễ lịch:** theo phương án 1, CP1 (G0) là tối 09/12 và CP2 là tối 11/12; hôm nay 11/12 repo chưa có RTL | G4 (13/12) bị dồn | Làm G0 ngay; viết `frame_ctrl` G4 song song với stub `otfs_core`, không chờ Khôi [SUY LUẬN] |
| Adapter USB–RS-232 có khoảng nghỉ giữa các gói USB, hoặc host ghi gói thành nhiều lần | Timeout 10 ms cắt gói hợp lệ, `err_code=5` | `TIMEOUT_CYC` là tham số; đo trên board ở G0 với gói 540 byte; nếu cần tăng lên 50–100 ms [SUY LUẬN] |
| Sai chiều TX/RX của cáp DB9 | Không có `HELLO` | Kiểm bằng echo trước rồi `HELLO` [DOC SPEC 2] |
| Đọc RAM trễ 1 chu kỳ (`pl_rdata`, `txr_rdata`) làm lệch 1 byte | Sai dữ liệu I/Q nhưng CRC vẫn đúng (vì CRC tính trên dữ liệu đã sai) | Test so từng byte `READ_TX` với nội dung stub; test `WRITE_RX` đọc lại qua stub [SUY LUẬN] |
| `frame_ctrl` đổi thanh ghi trước khi kiểm xong tham số | Vi phạm N3 | Kiểm toàn bộ trước, chỉ commit thanh ghi ở một chu kỳ "accept" duy nhất [SUY LUẬN] |
| Ranh giới với `tb/g3.do`/`tb/g4.do` chưa rõ (Tùng viết `.do`, Thanh viết ca test) | Làm trùng hoặc bỏ sót | Câu hỏi mở 1 |
| Questa chỉ có ở lab | Chậm vòng sửa lỗi | Chạy Icarus tại máy, Questa trước khi nghiệm thu [SUY LUẬN] |

## 12. Câu hỏi mở

| # | Câu hỏi | Ai trả lời | Chặn? |
|---|---|---|---|
| 1 | `tb/g4.do` (và phần UART/`frame_ctrl` của `tb/g3.do`) do Thanh hay Tùng viết? G10 ghi Thanh "chạy pass `tb/g4.do`" ở G4 nhưng PLAN giao `.do` cho từng mốc, G3 giao `g3.do` cho Tùng. | Nhóm | Chặn G4 |
| 2 | Độ dài payload sai với opcode có độ dài cố định trả `BAD_ARG`? (spec này đề xuất có) | Nhóm / người giữ SPEC | Không chặn G0, chặn G4 |
| 3 | Khi nào trả status `6 INTERNAL`? Đề xuất: chỉ khi `rsp_start` bị từ chối hoặc lỗi bất khả kháng; G4 không có ca nào. | Nhóm | Không |
| 4 | `SET_CSI` có `reserved≠0` thì từ chối (`BAD_ARG`) hay bỏ qua? | Nhóm | G5 |
| 5 | Chốt các "(đề xuất)" của SPEC mà phần này dùng: thứ tự kiểm request, `COMMIT_RX` thiếu → `BAD_STATE`, timeout 10 ms, bảng LED | Nhóm | Nên chốt trước G4 |
| 6 | `pass` của self-test có thêm điều kiện `bits_total == FRAMES*256` không? (mục 7.4) | Nhóm | G3 |
| 7 | G3 đọc counter bằng SignalTap hay In-System Sources & Probes? Có cần hiển thị thêm trên LED/HEX không? | Tùng | G3 |
| 8 | Build `SELFTEST=1` có giữ khối UART không (để vẫn trả `HELLO`)? | Nhóm | Không |

## 13. Lịch đề xuất cho phần của Thanh [SUY LUẬN, khớp G10]

| Ngày | Phương án 1 (17/12) | Phương án 2 (24/12) |
|---|---|---|
| 11–12/12 | G0 RTL + `tb/g0.do` pass; giao Tùng nạp board | G0 RTL + `tb/g0.do` |
| 12/12 | `loopback_selftest` + `SELFTEST` (test bằng stub, chờ core của Khôi) | G3 self-test |
| 12–13/12 | `frame_ctrl` đủ opcode P0 + `tb/g4.do` với stub, rồi với `otfs_core` thật | 13–14/12 G4 |
| 14/12 | Hỗ trợ board G4; G5 `SET_CSI` nếu kịp | 15–18/12 G5, G6 |
| 15–16/12 | Rà log/cycles cho báo cáo | 19–20/12 G7 hỗ trợ |

Thứ tự viết RTL đề xuất: `reset_sync` → `uart_tx` → `uart_rx` → `byte_fifo` → `crc32` → `cobs_dec`/`cobs_enc` → `packet_endpoint` → `frame_ctrl` (G0) → `de2_115_top` → `tb/g0.do`. Mỗi khối viết testbench trước (PLAN 7.2: chạy test cho thấy FAIL rồi mới viết khối).
