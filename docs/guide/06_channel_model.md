# 6. Mô hình kênh số (chạy trên PC)

[← Trước: 5. Đường dữ liệu phát TX](05_tx_datapath.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 7. Đường dữ liệu thu RX →](07_rx_datapath.md)

---

## 6.1. Vai trò của `model/channel.py`

Ngay sau khi PC đọc xong burst phát (`READ_TX`), `host/bridge.py` gọi trực tiếp **`model/channel.py`** ngay trên máy — thay thế hoàn toàn anten và thiết bị RF. Mô hình giả lập kênh di động tốc độ cao ở **`Fs = 2.000.000` mẫu phức/s** (`0,5 µs`/mẫu) và trả về burst thu bị méo với đúng `frame_id` cũ.

---

## 6.2. Trình tự 6 bước xử lý kênh

1. **Giải nén đầu vào:** `host/bridge.py` nhận các byte `iq16` từ FPGA (`READ_TX`), đổi thành dãy số phức `x[t]` (`t = 0` là mẫu đầu tiên; ngoài khung coi như `x[t] = 0`).
2. **Áp kênh đa đường + Doppler:** Với tối đa 4 tap `(dp, fp, hp)` ở tốc độ `Fs = 2 MS/s`, tạo các bản trễ `dp` mẫu, quay pha `fp` Hz (tính từ `t = 0`), nhân hệ số `hp` rồi cộng lại. *(Phần "đuôi" bị trễ lòi ra sau `LBURST` vẫn được giữ lại nếu còn chỗ trong cửa sổ.)*
3. **Đo công suất tín hiệu `Psignal`:** Chỉ đo trên **phần dữ liệu sạch + CP sau khi qua kênh, trước khi cộng nhiễu** (không tính chuỗi training và không tính phần đệm 32 mẫu).
4. **Đặt vào cửa sổ `LBURST + 32` với độ lệch `s` (`0..16`):** Tạo khung cố định dài `LBURST + 32` mẫu, đặt tín hiệu sạch sau kênh lệch sang phải `s` mẫu (giữ nguyên pha Doppler đã tính ở bước 2).
5. **Cộng nhiễu trắng AWGN:** Từ `Psignal` và `SNR`, tính `Pnoise` (hoặc `Pnoise = 0` nếu tắt nhiễu), rồi cộng nhiễu Gauss với phương sai `Pnoise / 2` vào riêng từng nhánh I và Q theo `noise_seed`.
6. **Lượng tử hóa 1 lần & trả kết quả:** Làm tròn half-even + bão hòa về `iq16` (Q2.14), trả về `(rx_iq, noise_variance, clip_count)` cùng `frame_id` gốc. *(PC dùng `noise_variance` này để tính `λ` gửi xuống FPGA ở chế độ R1/R2.)*

---

## 6.3. Năm ca thử chuẩn (`configs/channel_cases.json`)

| Mức | Ca thử | Mô tả | Chế độ kiểm tra |
|---:|---|---|---|
| 1 | `identity` | Giữ nguyên không làm méo (`s = 0`, không nhiễu) | R0 / G4 |
| 2 | `awgn_20` | Thêm nhiễu trắng 20 dB (`seed = 41`) | R0 / G4 |
| 3 | `static_two_tap` | 2 đường phản xạ đứng yên (chưa có Doppler) | R1 / G5 |
| 4 | `doppler_three_tap` | 3 đường + có Doppler + dịch lệch `s = 0, 8, 16` | R1–R2 / G5–G6 |
| 5 | `doppler_four_tap_p2` | 4 đường phản xạ trên lưới lớn P2 | G7 |

---
[← Trước: 5. Đường dữ liệu phát TX](05_tx_datapath.md) | [Mục Lục](00_muc_luc.md) | [Tiếp: 7. Đường dữ liệu thu RX →](07_rx_datapath.md)
