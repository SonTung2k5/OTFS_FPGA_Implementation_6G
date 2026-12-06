# 5. Đường dữ liệu phát TX (`otfs_core` TX)

[← Trước: 4. Tầng truyền tải UART](04_uart_transport.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 6. Mô hình kênh số →](06_channel_model.md)

---

## 5.1. Trình tự 6 bước khi `tx_start` kích hoạt

```text
prbs32 ─┬─► ref_bit_ram (lưu lại để RX so BER)
        └─► qpsk_mapper ─► grid_ram ⇄ otfs_tx (fft_row_core, inverse=1)
                                │
                                ▼
             [training_gen] + cp_insert ─► iq_quant ─► tx_ram ─► tx_done
```

1. **Xóa bộ đếm:** Xóa `perf_counters` và `ber_counter` cho frame mới.
2. **Sinh bit & ánh xạ (`prbs32` → `qpsk_mapper`):** Sinh `MN` cặp bit (`128` ở P0, `4.096` ở P2), ghi `bitpair` gốc vào `ref_bit_ram`, đồng thời ghi ký hiệu QPSK `iq24` (`±0,5`) vào `grid_ram[0..MN−1]`.
3. **Biến đổi OTFS (`otfs_tx`):** Với từng hàng trễ `m = 0..M−1`, đọc `N` mẫu từ `grid_ram`, đưa qua lõi dùng chung `fft_row_core` (`inverse = 1`, `fft_arbiter.sel = 0`) rồi ghi đè **tại chỗ** vào đúng hàng đó.
4. **Chèn Training tùy chọn (`training_gen`, chỉ ở R2):** Nếu `tx_train = 1`, ghi 4.096 mẫu `iq16` (16 xung thực `0,5` tại `t = r*256`) vào đầu `tx_ram`.
5. **Chèn CP & lượng tử hóa (`cp_insert` → `iq_quant`):** Đọc `grid_ram` theo từng cột (`[LCP hàng cuối] + [M hàng]`), làm tròn & bão hòa `iq24 → iq16` (đếm `clip_tx`), rồi ghi `LDATA` mẫu (`144` ở P0, `4.608` ở P2) vào `tx_ram`.
6. **Hoàn tất:** Phát xung `tx_done`; `frame_ctrl` chuyển `MAKE_TX → TX_READY` để PC gọi `READ_TX`.

---

## 5.2. Vì sao chỉ cần một phép IFFT theo hàng?

- Với xung chữ nhật và không xử lý gì trong miền TF, cặp `FFT` và `IFFT` theo trục Delay trong đường OTFS đầy đủ **triệt tiêu nhau**, chỉ còn lại **`M` phép IFFT `N` điểm theo trục Doppler**.
- Toàn bộ lượt TX của P0 tốn **≤ 10.000 chu kỳ** (~0,2 ms ở 50 MHz), nhỏ hơn hàng trăm lần so với thời gian truyền UART (~50 ms).

**Sơ đồ liên quan:** [Đường dữ liệu TX](../../figures/tx_datapath/01_tx_pipeline.md) · [OTFS Đầy đủ vs. Rút gọn](../../figures/tx_datapath/02_full_vs_reduced_tx.md)

---
[← Trước: 4. Tầng truyền tải UART](04_uart_transport.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 6. Mô hình kênh số →](06_channel_model.md)
