# 7. Đường dữ liệu thu RX (`R0`, `R1` và `R2`)

[← Trước: 6. Mô hình kênh số](06_channel_model.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 8. Kiểm chứng & Tài nguyên →](08_verification_and_resources.md)

---

Khi `rx_start` kích hoạt trong `otfs_core`, bên thu chạy tối đa **6 bước** tùy theo `rx_mode` (`0 = R0`, `1 = R1`, `2 = R2`):

```text
rx_ram ─► [R2: frame_sync + channel_estimator -> tap_ram]
       ─► cp_remove (iq16->iq24) ─► grid_ram ⇄ otfs_rx (FFT)
       ─► [R1/R2: cg_solver (LMMSE-CG)] ─► qpsk_demapper ─► ber_counter (so ref_bit_ram) ─► rx_done
```

---

## 7.1. R0 — Đường thu cơ bản (Bypass, `rx_mode = 0`, G3–G4)

- **`cp_remove`:** Đọc từ `data_start = timing + rx_train * 4096` trong `rx_ram`, bỏ `LCP` mẫu đệm đầu mỗi cột, mở rộng `iq16 → iq24` và ghi vào `grid_ram[m*N + n]`.
- **`otfs_rx`:** Chạy `M` phép FFT `N` điểm **tại chỗ** theo từng hàng Doppler qua lõi dùng chung `fft_row_core` (`inverse = 0`, `fft_arbiter.sel = 1`) để thu lại lưới Trễ–Doppler `Y_dd`.
- **`qpsk_demapper` → `ber_counter`:** Xét dấu (`I < 0`, `Q < 0`) ra `bitpair` rồi so với `ref_bit_ram` (`bits_checked += 2`, `bit_errors += popcount(rx ^ ref)`). Có chân `inject_err` để cố tình đảo 1 bit kiểm tra bộ đếm ở G3.

---

## 7.2. R1 — Bộ phát hiện LMMSE-CG không lưu ma trận (`rx_mode = 1`, CSI từ PC, G5)

Với kênh đa đường/Doppler, `Y_dd` vẫn bị nhòe. Ở R1, PC nạp ≤ 4 tap thật vào **`tap_ram`** (`80 bit/tap`: `{Q, I, phase_inc, delay}`), và **`cg_solver`** chạy chen giữa `otfs_rx` và `qpsk_demapper`:

- **Không lưu ma trận:** Thay vì lưu ma trận kênh khổng lồ `4.096 × 4.096`, **`chan_apply` (`H`)** và **`chan_adjoint` (`Hᴴ`)** tính tác động kênh trực tiếp bằng `tap_ram`, **`phase_nco`** (`cos`/`sin`) và `fft_row_core` dùng chung.
- **Vòng lặp CG (1–16 vòng):** Dùng **`complex_mac`** (bộ tích lũy tới 80 bit cho P2), **`vec_alu`** và **`fixed_div`** giải `(HᴴH + λI)x̂ = HᴴY_dd`, ghi các ký hiệu đã làm sạch `x̂` trở lại `grid_ram`.
- **An toàn lỗi:** Nếu residual ban đầu `b = 0` thì trả `x̂ = 0`; nếu mẫu số hỏng/không dương thì bật cờ `CG_FAIL` và ép `bits_checked = bit_errors = 0` để frame lỗi không làm sai lệch BER.

---

## 7.3. R2 — Tự đồng bộ & Ước lượng kênh trên FPGA (`rx_mode = 2`, CSI FPGA, G6)

Ở R2, PC **không** gửi `SET_CSI` (`rx_timing = 0xFFFF`, `rx_train = 1`):

- **`frame_sync`:** Tính trung bình năng lượng qua 16 xung training trên `l = 0..16+LCP` (dùng offset `64..95` đo nền nhiễu) để khóa `sync_offset` (`0..16`), hoặc báo `SYNC_FAIL` (`0xFFFF`).
- **`channel_estimator`:** Tìm tối đa 4 độ trễ mạnh nhất (`d = 0..LCP`), tính Doppler từ góc quay pha giữa 2 xung liên tiếp (`|f| < 3.906,25 Hz`), khử pha & lấy trung bình ra gain, rồi ghi vào `tap_ram` (hoặc báo `CSI_FAIL` / `TAP_TRUNCATED`).
- Phần RX còn lại (`cp_remove → otfs_rx → cg_solver → demapper → BER`) chạy bình thường bằng bảng tap FPGA vừa tự ước lượng.

**Sơ đồ liên quan:** [Đường dữ liệu RX (`R0` / `R1` / `R2`)](../../figures/rx_datapath/01_rx_pipeline.md)

---
[← Trước: 6. Mô hình kênh số](06_channel_model.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 8. Kiểm chứng & Tài nguyên →](08_verification_and_resources.md)
