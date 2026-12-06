# 4. Tầng truyền tải PC ↔ FPGA (UART, COBS, CRC32)

[← Trước: 3. Board Top-Level & FSM](03_board_and_frame_control.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 5. Đường dữ liệu phát TX →](05_tx_datapath.md)

---

## 4.1. Cấu trúc gói tin trên dây

UART thô (`115200, 8N1`) chỉ truyền từng byte rời rạc, nên mọi bản tin đều được đóng khung thành:

```text
COBS( Header 12 byte || Payload (0..520 B) || CRC32 4 byte ) || 0x00
```

- **COBS:** Loại bỏ hoàn toàn byte `0x00` khỏi dữ liệu mã hóa để `0x00` làm **dấu kết thúc gói** duy nhất.
- **CRC32 (ISO-HDLC):** Kiểm tra toàn vẹn trên `Header || Payload` (`"123456789" → 0xCBF43926`).

---

## 4.2. Chuỗi khối RTL tầng truyền tải (`rtl/transport/`)

```text
UART_RXD ─► uart_rx ─► byte_fifo (1024B) ─► packet_endpoint (cobs_dec + crc32) ─► frame_ctrl
UART_TXD ◄─ uart_tx ◄─ byte_fifo (1024B) ◄─ packet_endpoint (cobs_enc + crc32) ◄─ frame_ctrl
```

- **`uart_rx` / `uart_tx`:** Bộ đếm chia `DIV = 434` chu kỳ/bit (50 MHz ÷ 115200). `uart_rx` đồng bộ 2 flip-flop, lấy mẫu giữa bit và bỏ byte nếu stop bit sai (`frame_err`).
- **`byte_fifo` (`DEPTH = 1024`):** Đệm hai chiều; một gói COBS tối đa (~540 B) luôn vừa gọn trong FIFO.
- **`packet_endpoint`:** Giải mã COBS, kiểm tra `16 ≤ L ≤ 536`, `payload_len == L − 16`, CRC32, `version == 1`, `reserved == 0` và timeout **10 ms** (`500.000` chu kỳ). Chỉ gói hợp lệ mới bật `req_valid`; gói lỗi bị bỏ và tăng `link_errors`.

---

## 4.3. Header 12 byte & Các Opcode (`0x01`–`0x0D`)

- **Header (`<BBHIHH`, little-endian):** `version (1B)`, `opcode (1B)`, `seq (2B)`, `frame_id (4B)`, `payload_len (2B)`, `reserved (2B = 0)`.
- **Response:** Echo `seq` và `frame_id`, đặt `opcode | 0x80`, mở đầu payload bằng `status` (`0 OK`, `1 BAD_STATE`, `2 BAD_ARG`, `3 BAD_FRAME_ID`, `4 BAD_OFFSET`, `5 BUSY`, `6 INTERNAL`).
- **Opcodes:** `01 HELLO`, `02 START_TX`, `03 GET_STATUS`, `04 READ_TX`, `05 BEGIN_RX`, `06 WRITE_RX`, `07 COMMIT_RX`, `08 SET_CSI`, `09 START_RX`, `0A READ_RESULT`, `0B RELEASE`, `0C ABORT`, `0D READ_TAPS`. Chunk I/Q tối đa **512 byte** (128 mẫu).
- **Khôi phục khi timeout:** PC gửi 1 byte `0x00` để xóa khung dở, rồi gọi `GET_STATUS` hoặc `ABORT`.

**Sơ đồ liên quan:** [Giao tiếp PC ↔ DE2-115](../../figures/uart_transport/01_pc_fpga_communication.md) · [Cấu trúc & Kiểm tra gói tin](../../figures/uart_transport/02_packet_anatomy_and_validation.md) · [Trình tự lệnh một frame](../../figures/uart_transport/03_frame_command_sequence.md)

---
[← Trước: 3. Board Top-Level & FSM](03_board_and_frame_control.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 5. Đường dữ liệu phát TX →](05_tx_datapath.md)
