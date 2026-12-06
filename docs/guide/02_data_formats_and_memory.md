# 2. Định dạng dữ liệu, Biểu diễn số & Đánh địa chỉ bộ nhớ

[← Trước: 1. Tổng quan dự án](01_tong_quan_du_an.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 3. Board Top-Level & FSM →](03_board_and_frame_control.md)

---

## 2.1. Ba kiểu từ dữ liệu phần cứng (Fixed-Point)

FPGA tính số nguyên nhanh và gọn hơn số thực, nên số thập phân như `0,5` được nhân với lũy thừa của 2. Mọi tín hiệu trong `otfs_core` dùng đúng 3 định dạng cố định để Python, Verilog và testbench khớp từng bit:

| Kiểu từ | Số bit | Bố cục bit | Định dạng & Tỷ lệ | Nơi sử dụng |
|---|---:|---|---|---|
| `bitpair` | 2 bit | `{bQ, bI}` | 2 bit thô (`bI` ra từ PRBS trước) | `prbs32`, `ref_bit_ram`, `qpsk_demapper`, `ber_counter` |
| `iq16` | 32 bit | `{Q[15:0], I[15:0]}` | Có dấu **Q2.14** (× `2¹⁴ = 16.384`, `±0,5 → ±8192`). Trên UART: `I_lo, I_hi, Q_lo, Q_hi` | `tx_ram`, `rx_ram`, dây UART |
| `iq24` | 48 bit | `{Q[23:0], I[23:0]}` | Có dấu **Q6.18** (× `2¹⁸ = 262.144`, `±0,5 → ±131072`). Rộng hơn để tránh tràn số | `grid_ram`, `fft_row_core` |

- **Mở rộng (`iq16 → iq24`):** Mở rộng dấu rồi dịch trái 4 bit (không mất thông tin).
- **Thu gọn (`iq24 → iq16` trong `iq_quant`):** Bỏ 4 bit thấp theo luật **làm tròn half-even**, rồi **bão hòa (clip)** về `[-32768, 32767]` (tuyệt đối không tràn vòng). Mỗi lần bão hòa phát xung `clip_pulse`.

---

## 2.2. `prbs32` và Ánh xạ QPSK

- **`prbs32`:** Thanh ghi dịch LFSR 32 bit (`seed ≠ 0`) tạo chuỗi bit giả ngẫu nhiên nhưng lặp lại được để Python và FPGA luôn sinh cùng dữ liệu. Mỗi ký hiệu:
  - Lấy `bI = s[0]`, cập nhật `s = (s >> 1) ^ (s[0] ? 0x80200003 : 0)`.
  - Lấy `bQ = s[0]`, cập nhật tương tự.
- **`qpsk_mapper`:** Gom 2 bit `(bI, bQ)` thành 4 góc hình vuông tại `±0,5` (`±131072` ở `iq24`, tương đương `±8192` ở `iq16`):
  - `00 → (+0,5, +0,5)` · `01 → (+0,5, −0,5)` · `11 → (−0,5, −0,5)` · `10 → (−0,5, +0,5)`
- **`qpsk_demapper`:** Chỉ kiểm tra dấu — dương (hoặc `0`) cho bit `0`, âm cho bit `1`: `bI = (I < 0)`, `bQ = (Q < 0)`.

---

## 2.3. Lưu lưới 2D trong RAM 1D (`m*N + k`) & Tuần tự hóa CP

```text
Lưới Trễ–Doppler (M hàng × N cột, lưu trong grid_ram tại địa chỉ = m*N + k)
  Hàng m (delay) ──► otfs_tx chạy IFFT N điểm theo từng hàng TẠI CHỖ
  Cột n (time)   ──► cp_insert đọc từng cột: [LCP hàng cuối] rồi [hàng 0..M-1]
```

- **Địa chỉ lưới:** Ký hiệu thứ `i` (`0..MN−1`) nằm ở hàng `m = i / N`, cột `k = i % N` → `grid_ram[m*N + k]`.
- **IFFT tại chỗ:** `otfs_tx` biến đổi hàng `m` theo trục Doppler (`k → n`) và ghi đè kết quả về đúng `grid_ram[m*N + n]`.
- **Chèn CP & xuất chuỗi:** Với mỗi cột `n = 0..N−1`, `cp_insert` xuất `LCP` hàng cuối `m = M−LCP .. M−1` (CP) trước, rồi xuất đủ `m = 0..M−1` (dữ liệu).
- **Bên thu làm ngược lại:** `cp_remove` đọc từ `data_start` trong `rx_ram`, bỏ qua `LCP` mẫu đầu mỗi cột, mở rộng `iq16 → iq24` rồi ghi lại vào `grid_ram[m*N + n]`.

**Sơ đồ liên quan:** [Luồng độ chính xác](../../figures/data_formats_and_memory/01_data_width_and_precision_flow.md) · [Ánh xạ QPSK](../../figures/data_formats_and_memory/02_qpsk_mapping_and_demapping.md) · [Lưới 2D, IFFT & CP](../../figures/data_formats_and_memory/03_grid_indexing_ifft_and_cp.md)

---
[← Trước: 1. Tổng quan dự án](01_tong_quan_du_an.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 3. Board Top-Level & FSM →](03_board_and_frame_control.md)
