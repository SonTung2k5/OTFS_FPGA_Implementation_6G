# 8. Các mốc kiểm chứng (`G0`–`G7`) & Ngân sách tài nguyên

[← Trước: 7. Đường dữ liệu thu RX](07_rx_datapath.md) | [Mục Lục](00_muc_luc.md)

---

## 8.1. Quy trình kiểm chứng 4 tầng

Không bao giờ viết Verilog xong rồi nạp thẳng lên board mà không kiểm từng tầng. Mọi mốc đều tách bạch **4 loại bằng chứng**:

1. **Mô hình chuẩn Python (`model/`, `tests/`):** Chứng minh thuật toán đúng ở float64 và khóa mô hình số cố định (`model/fixed.py` + `manifest.json`).
2. **Mô phỏng RTL (`tb/g*.do` trên Questa):** Nạp vector từ Python vào testbench Verilog, kiểm tra **khớp từng bit**, kiểm tra stall (`valid && !ready`) và reset giữa khung.
3. **Báo cáo Quartus post-fit (`fpga/de2_115/`):** Xác nhận mạch lắp vừa `EP4CE115` và đạt timing **50 MHz** (chu kỳ 20 ns).
4. **Đo trên board thật DE2-115 (`runs/`):** Log chạy thật, tách riêng số chu kỳ FPGA (`tx_cycles`, `rx_cycles`) khỏi thời gian truyền UART và thời gian mô phỏng kênh trên PC.

---

## 8.2. Tám mốc nghiệm thu (`G0`–`G7`)

Thứ tự: **`G0 + G1 → G2 → G3 → G4 (Demo tối thiểu) → G5 → G6 → G7 (Mở rộng P2)`**

| Mốc | Nội dung xây dựng | Điều kiện qua mốc |
|---|---|---|
| **G0** | QSF/SDC, nháy LED, UART echo + `HELLO` | Programmer nhận FPGA, LED chạy, `HELLO` trả đúng P0, test `00 FF 55 AA` không sai |
| **G1** | Mô hình float Python (`model/`, `configs/`) | Lệch full/reduced `≤ 1e-10`; kênh identity khôi phục đúng 100% bit ở P0 & P2 |
| **G2** | Reference fixed-point + TX RTL (`otfs_tx`, `fft_row_core`, `cp_insert`, `iq_quant`) | TX P0 khớp `model/fixed.py` **từng mẫu một**, kể cả khi bị stall và reset |
| **G3** | RX bypass RTL + `loopback_selftest` | Identity = `(256, 0)`, `inject_err` = `(256, 1)`; self-test trên board đạt **≥ 10⁶ bit, 0 lỗi** |
| **G4** | **Demo tối thiểu:** Đủ giao thức UART + `frame_ctrl` + `host/bridge.py` | **10 frame identity P0 liên tiếp** qua COM (**2.560 bit, 0 lỗi**, đủ 10 ID) + `awgn_20` + test lỗi CRC/ID/chunk |
| **G5** | Bộ phát hiện R1 LMMSE-CG (`cg_solver`, `chan_apply`/`chan_adjoint`, `tap_ram`) | Qua bài test adjoint, CG khớp dense P0, RTL khớp fixed trên `static_two_tap` & `doppler_three_tap` |
| **G6** | R2 Training, `frame_sync`, `channel_estimator` | Tìm đúng `sync_offset` (`0, 8, 16`) và độ trễ tap trên ca sạch; R2 chạy **không** gọi `SET_CSI` |
| **G7** | Build P2 (`128 × 32`), timing & báo cáo board | Báo cáo post-fit 50 MHz + log board cho P2 (mở rộng có điều kiện, không chặn nghiệm thu P0) |

---

## 8.3. Ngân sách tài nguyên Cyclone IV E (`EP4CE115`)

| Hạng mục | Dung lượng / Ngân sách | Ghi chú |
|---|---|---|
| **Tài nguyên sẵn có trên DE2-115** | `114.480` LE · `~3,9 Mbit` (~487 KiB) RAM · `266` bộ nhân 18×18 | Mục tiêu giữ **< 70%** để dễ routing |
| **P0 (`TRAIN_EN=0`, G4)** | **< 40 Kbit (~1% RAM chip)** | Gồm `grid_ram`, `tx_ram`, `rx_ram`, `ref_bit_ram` và 3 bộ đệm UART 1 KiB |
| **P2 (`128 × 32`, G7)** | **~230+ KiB** (chưa tính RAM FFT/tạm) | 1 lưới (`16 KiB`) + data+CP (`18 KiB`) + 2 burst TX/RX có training (`~68,1 KiB`) + 4 vector CG `W=32` (`128 KiB`); cần chia sẻ RAM giữa các giai đoạn |

---
[← Trước: 7. Đường dữ liệu thu RX](07_rx_datapath.md) | [Mục Lục](00_muc_luc.md)
