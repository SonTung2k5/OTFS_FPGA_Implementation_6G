# 1. Tổng quan dự án & Kiến trúc hệ thống

[← Mục Lục](00_muc_luc.md) | [Tiếp: 2. Định dạng dữ liệu & Bộ nhớ →](02_data_formats_and_memory.md)

---

## 1.1. Vì sao dùng OTFS thay vì OFDM?

Trong các liên kết không dây di động tốc độ cao (tàu cao tốc, xe cộ, UAV...), kênh truyền chịu đồng thời **đa đường (multipath delay)** và **dịch tần Doppler**.

| Phương pháp | Miền biểu diễn | Bản chất mô tả kênh |
|---|---|---|
| **OFDM** | Thời gian – Tần số (TF) | Mô tả *hậu quả* (sóng lúc mạnh lúc yếu ở từng thời điểm/tần số) → dày đặc và đổi liên tục; dịch Doppler phá vỡ tính trực giao giữa các sóng mang con. |
| **OTFS** | Trễ – Doppler (DD), lưới `M × N` | Mô tả *nguyên nhân* (có mấy đường phản xạ, mỗi đường trễ bao nhiêu, Doppler bao nhiêu) → chỉ có vài đường (**thưa**) và gần như đứng yên suốt ~2 ms của frame (**bất biến**). |

> [!TIP]
> **Tóm gọn:** Kết quả sóng nhận thay đổi liên tục theo từng thời điểm, nhưng các tác nhân vật lý gây ra nó (vật phản xạ, độ trễ, vận tốc) hầu như chưa kịp thay đổi trong suốt một frame.

---

## 1.2. Phạm vi nguyên mẫu: 1 DE2-115 + 1 PC

Dự án xây dựng **nguyên mẫu bộ thu phát OTFS băng gốc** trên một bo mạch **Terasic DE2-115** (`Cyclone IV E EP4CE115`, 50 MHz) kết nối với **1 PC** qua JTAG (nạp `.sof`) và một cổng COM RS-232 (`115200 8N1`).

- **Trong phạm vi:** Chuỗi phần cứng RTL cho TX/RX, ước lượng kênh (`R2`), bộ phát hiện LMMSE-CG (`R1`/`R2`), mô hình kênh số trên PC (`Fs = 2 MS/s`) và đếm BER trên chip.
- **Ngoài phạm vi:** Phát RF (USRP/anten), streaming thời gian thực liên tục, MIMO và FEC.

**Sơ đồ liên quan:** [Kiến trúc hệ thống](../../figures/system_topology/01_system_topology.md) · [Cấu trúc khung phát](../../figures/system_topology/02_tx_burst_structure.md) · [Ba chế độ bộ thu](../../figures/system_topology/03_receiver_progression.md)

---

## 1.3. Vai trò các khối chính trên FPGA

### Bộ thu phát OTFS băng gốc (`de2_115_top` + `otfs_core`)
- **Băng gốc (Baseband):** Xử lý tín hiệu dưới dạng các cặp số phức `(I, Q)` trong mạch số, trước khi trộn lên sóng vô tuyến cao tần.
- **Thu phát (Transceiver):** Gộp cả **TX (phát)** và **RX (thu)** vào chung một file bitstream `.sof`.
- **Đầu vào:** Lệnh từ PC (`START_TX`, `WRITE_RX`, `START_RX`) và mẫu I/Q thu về.
- **Đầu ra:** Mẫu I/Q phát gửi lên PC, và kết quả `bits_checked` / `bit_errors` (BER) trả về PC.

### Chuỗi phần cứng TX (Bên phát)
1. Tự sinh bit dữ liệu (`prbs32`) và lưu vào `ref_bit_ram`.
2. Gom 2 bit thành 1 ký hiệu `QPSK` (`qpsk_mapper`).
3. Xếp lên lưới Trễ–Doppler (`grid_ram`).
4. Chạy `IFFT` theo chiều Doppler (`otfs_tx`).
5. Chèn `CP` (`cp_insert`) và chuỗi `training` nếu bật (`training_gen`).
6. Lượng tử hóa và lưu mẫu `(I, Q)` vào `tx_ram` để gửi lên PC.

### Chuỗi phần cứng RX (Bên thu)
1. Nhận các mẫu `(I, Q)` đã bị méo từ PC vào `rx_ram`.
2. **Ước lượng kênh (`frame_sync` + `channel_estimator`, chỉ ở R2):**
   - *Đầu vào:* **4.096 mẫu training** ở đầu `rx_ram` (16 xung biên độ `0,5`, cách đều 256 mẫu).
   - *4 bước:* (1) Tìm vị trí đầu khung `sync_offset = 0..16`; (2) Quét tìm tối đa **4 đường phản xạ mạnh nhất** (`d = 0..LCP`); (3) Đo góc quay pha giữa 2 xung liên tiếp để tính Doppler (`phase_inc`); (4) Khử quay pha rồi lấy trung bình qua 16 xung để ra biên độ phức `(I, Q)`.
   - *Đầu ra:* Bảng **≤ 4 tap kênh** `(delay, phase_inc, gain_I, gain_Q)` lưu vào `tap_ram`.
3. Bỏ `CP` (`cp_remove`) và chạy `FFT` theo chiều Doppler (`otfs_rx`).
4. **Bộ phát hiện LMMSE-CG (`cg_solver`, dùng ở R1 & R2):**
   - *Đầu vào:* Lưới `M × N` bị méo `Y_dd` (từ FFT) + bảng ≤ 4 tap trong `tap_ram` + hệ số nhiễu `λ`.
   - *Xử lý:* Giải hệ phương trình `(HᴴH + λI)x̂ = HᴴY_dd` bằng vòng lặp **Conjugate Gradient (CG)** (1–16 vòng) để gỡ rối đa đường và nhiễu.
   - *Đầu ra:* Lưới sạch `x̂` ghi lại vào `grid_ram`.
5. Giải mã `qpsk_demapper` về bit và so với `ref_bit_ram` trong `ber_counter` để đếm lỗi (`BER`).

---

## 1.4. Từ điển nhanh (Notes)

| Khái niệm | Giải thích ngắn gọn |
|---|---|
| **Tap** | Một đường truyền (tiếng vang) từ TX tới RX. Tối đa 4 tap, mỗi tap gồm 3 thông tin: **độ trễ** (`delay`), **dịch tần** (`Doppler`) và **độ mạnh** (`gain`). |
| **CP (Cyclic Prefix)** | Copy `LCP` mẫu cuối của mỗi subsymbol (`2` ở P0, `16` ở P2) dán lên đầu làm vùng đệm bảo vệ chống giao thoa do trễ. Bên thu chỉ việc cắt bỏ. |
| **Training (Preamble)** | Chuỗi mẫu **4.096 mẫu đã biết trước** (16 xung `0,5` cách nhau 256 mẫu) đặt trước dữ liệu thật khi `train = 1` để `frame_sync` và `channel_estimator` đo kênh ở R2. *(Không phải tập train AI/ML.)* |
| **R0 (Bypass)** | Không có detector, không ước lượng kênh (`Bỏ CP → FFT → Demap`). Dùng cho `identity` và `AWGN`. |
| **R1 (CSI từ PC)** | Bật LMMSE-CG, PC gửi sẵn bảng tap thật qua `SET_CSI` để kiểm tra riêng bộ phát hiện. |
| **R2 (CSI FPGA)** | Bộ thu hoàn chỉnh: PC không gửi tap; FPGA tự đo tap từ training rồi đưa vào LMMSE-CG. |

---
[← Mục Lục](00_muc_luc.md) | [Tiếp: 2. Định dạng dữ liệu & Bộ nhớ →](02_data_formats_and_memory.md)
