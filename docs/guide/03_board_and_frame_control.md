# 3. Board Top-Level, Clock, Reset & Máy trạng thái `frame_ctrl`

[← Trước: 2. Định dạng dữ liệu & Bộ nhớ](02_data_formats_and_memory.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 4. Tầng truyền tải UART →](04_uart_transport.md)

---

## 3.1. `de2_115_top` — Lớp vỏ ngoài & Chân vật lý

`de2_115_top` là module Verilog cao nhất, nối các chân vật lý trên DE2-115 vào logic bên trong:

| Chân vật lý | Vị trí | Chức năng |
|---|---|---|
| `CLOCK_50` | `PIN_Y2` | Clock chính 50 MHz (chu kỳ 20 ns) |
| `KEY[0]` | `PIN_M23` | Reset mức thấp (qua `reset_sync`) |
| `KEY[1]` | Theo QSF Terasic | Kích hoạt self-test (chỉ dùng ở build G3) |
| `UART_RXD` / `UART_TXD` | `PIN_G12` / `PIN_G9` | Giao tiếp RS-232 (`115200 8N1`, không flow control) |
| `LEDG[8:0]`, `LEDR[17:0]` | 27 LED trên board | Hiển thị nhịp tim, trạng thái FSM và cờ lỗi |

- **Tham số build:** `PROFILE_ID` (`0` = P0, `2` = P2) và `SELFTEST` (`0` = chạy UART bình thường với `frame_ctrl`; `1` = build G3 tự kiểm tra nội bộ bằng `loopback_selftest`).
- **Đèn LED trạng thái:**
  - `LEDG[0]`: nhấp nháy 1 Hz (chứng tỏ clock và reset đang chạy)
  - `LEDG[3:1]`: mã trạng thái `frame_ctrl` (`0–7`) · `LEDG[4]`: `otfs_core` đang bận · `LEDG[5]`: G3 self-test đạt
  - `LEDR[0]`: đã có lỗi đường truyền (giữ tới khi reset) · `LEDR[1]`: frame gần nhất có `bit_errors ≠ 0` · `LEDR[2]`: có clipping TX hoặc RX

---

## 3.2. Một miền Clock 50 MHz duy nhất & `reset_sync`

- **Một miền clock:** Toàn bộ mạch chạy chung một `clk` **50 MHz** — tránh hoàn toàn lỗi chuyển miền clock (CDC). Ngay cả UART cũng dùng bộ đếm chia (`434` chu kỳ/bit).
- **`reset_sync`:** Bật `rst = 1` ngay khi nhấn `KEY[0] = 0`, và nhả `rst = 0` đồng bộ sau **2 cạnh lên của `clk`**.

---

## 3.3. Máy trạng thái `frame_ctrl` & Chế độ G3 `loopback_selftest`

```text
IDLE (0) ─START_TX─► MAKE_TX (1) ─tx_done─► TX_READY (2) [READ_TX]
TX_READY (2) ─BEGIN_RX─► LOAD_RX (3) [WRITE_RX] ─COMMIT_RX─► RX_READY (4) [SET_CSI]
RX_READY (4) ─START_RX─► RUN_RX (5) ─rx_done─► DONE (7) [READ_RESULT, READ_TAPS]
DONE (7) ─RELEASE─► IDLE (0)       (mã 6 để trống; ABORT đưa về IDLE từ mọi trạng thái)
```

- **An toàn trạng thái:** Lệnh sai opcode, sai `frame_id`, sai offset hoặc gửi khi lõi đang bận đều bị từ chối và **không** làm đổi trạng thái.
- **`loopback_selftest` (`SELFTEST = 1`):** Nhấn `KEY[1]` để chạy `4.000` frame P0 liên tiếp (**≥ 10⁶ bit**), chép thẳng `tx_ram → rx_ram` (+ 32 mẫu 0), chạy RX bypass và bật `LEDG[5]` nếu 0 lỗi.

**Sơ đồ liên quan:** [de2_115_top & Reset](../../figures/board_and_frame_control/01_de2_115_top_and_reset.md) · [FSM frame_ctrl](../../figures/board_and_frame_control/02_frame_ctrl_fsm.md) · [G3 loopback_selftest](../../figures/board_and_frame_control/03_loopback_selftest.md)

---
[← Trước: 2. Định dạng dữ liệu & Bộ nhớ](02_data_formats_and_memory.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 4. Tầng truyền tải UART →](04_uart_transport.md)
