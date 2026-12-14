# Ghi chú detector G5: quy tắc fixed-point cho `model/fixed.py`

Người viết: Khôi. Gửi: Huy. Ngày: 13/12/2026.

Mục đích: Huy viết phần detector trong `model/fixed.py` khớp từng bit với RTL. Port của từng khối nằm ở [spec mục 8.8](../OTFS_FPGA_SPEC_v0.3.md).

## 1. Thay đổi chính: CG chạy trước FFT của RX

```text
Cũ:  bỏ CP -> FFT -> CG -> bit
Mới: bỏ CP -> CG -> FFT -> bit
```

CG làm việc trên lưới ngay sau khi bỏ CP (`grid_rx` trong `fixed_rx`). FFT theo Doppler là unitary nên kết quả và số vòng lặp giống `detect_cg`, nhưng trong vòng lặp không còn FFT. Đã thử bằng mô hình float của Huy ở P0 và P2: sai khác lớn nhất 6e-15.

**Nếu Huy đã có bản fixed theo thứ tự cũ, báo Khôi ngay.** Đến ngày 13/12 chưa thấy bản nào trên GitHub.

## 2. Định dạng số

| Đại lượng | Định dạng | Căn cứ |
|---|---|---|
| Vector `x, r, p, q` | `iq24`, W24 F18 mỗi thành phần (không dùng W32) | Số bit lỗi bằng float ở mọi ca đã thử, P0 và P2, 10 dB đến không nhiễu |
| `gain` của tap | I/Q 16 bit, F14 | như `SET_CSI` |
| `phase_inc` | 32 bit, `round(f/Fs·2^32)`, f âm thì âm | PLAN 4.3 |
| `cos`, `sin` | W18 F16 | spec 8.8 |
| `λ`, `α`, `β` | Q16.16, 32 bit không dấu | Số bit lỗi như float, lệch tối đa 1 bit |
| Tích vô hướng | 64 bit, F36, chính xác | không làm tròn |

Giới hạn đã biết: kênh rất yếu (khoảng −20 dB) ở 12 dB SNR có thêm vài bit lỗi so với float và CG chạy hết 16 vòng.

## 3. Quy tắc số nguyên

`rs(v, s)` giống FFT: chia `2^s`, làm tròn half-even, bão hòa 24 bit. I và Q làm riêng.

**Pha (`phase_nco`)**

```text
ph = (phase_inc · t) mod 2^32
cos(ph):
  r = ph[29:14];  nếu ph[30]=1 thì r = 65536 − r
  i = r >> 12;    f = r & 4095
  v = T[i] − (((T[i] − T[i+1])·f + 2048) >> 12)
  cos = −v nếu ph[31] ≠ ph[30], ngược lại v
sin(ph) = cos(ph − 2^30)
T[i] = round(65536·cos(π·i/32)), i = 0..16;  T[17] = 0
```

**Kênh (`chan_apply`)**, một khối cho cả `C` và `Cᴴ`:

```text
t(m,n)   = data_start + n·(M+LCP) + LCP + m          (data_start = 0 hoặc 4096, không cộng offset đồng bộ)
w_p(m,n) = rs(gain_p · (cos + j·sin), 12)             F18
C:   y[m,n] = rs( Σp      w_p(m,n)     · x[(m−d_p) mod M, n], 18 )
Cᴴ:  y[m,n] = rs( Σp conj(w_p(m',n))   · x[m', n],            18 ),   m' = (m+d_p) mod M
```

Tổng các tap giữ chính xác, chỉ làm tròn một lần ở cuối. Cần `d_p ≤ LCP`.

**Cập nhật vector (`vec_alu`)**

```text
a ± k·b = rs(a·65536 ± k·b, 16)                       k là λ, α hoặc β
```

**Tích vô hướng (`complex_mac`)**: cộng chính xác, không làm tròn.

**Phép chia (`fixed_div`)**, cho `α = rho/den` và `β = rho_new/rho`:

```text
q = (num·65536) // den                                làm tròn xuống, Q16.16
lỗi nếu den ≤ 0 hoặc q ≥ 2^32
```

**Vòng lặp (`cg_solver`)**

```text
r = Cᴴ(y);  p = r;  u = 0;  rho = rho0 = Σ|r|²        rho0 = 0 -> trả u = 0, 0 vòng, không cờ
lặp:
  t = C(p);  q = Cᴴ(t);  q = q + λ·p                   mỗi bước làm tròn riêng
  α = rho / Re(Σ conj(p)·q)                            lỗi chia -> CG_FAIL, dừng, vòng này không tính
  u = u + α·p;  r = r − α·q;  rho_new = Σ|r|²;  iters += 1
  dừng nếu có bão hòa, rho_new ≤ rho0 >> 20, hoặc iters = max_iters
  β = rho_new / rho                                    lỗi chia -> CG_FAIL, dừng
  p = r + β·p;  rho = rho_new
CG_FAIL = có lỗi chia hoặc có bão hòa ở bất kỳ bước nào
x̂ = FFT_row(u)
```

`rho0 >> 20` thay cho `tol² = 1e-6`, để không cần phép nhân.

## 4. Kết quả và giới hạn

Đưa frame có nhiễu từ `apply_channel` qua RTL (Icarus), `data_start = 4096`, số bit lỗi:

| Ca | SNR | Số vòng tối đa | Không detector | `detect_cg` float | RTL |
|---|---:|---:|---:|---:|---:|
| P0 `doppler_three_tap`, 10 frame | 12 dB | 4 | 50 | 2 | 2 |
| P2 `doppler_four_tap_p2`, 1 frame | 12 dB | 4 | 294 | 17 | 17 |
| P2 `doppler_four_tap_p2`, 1 frame | 12 dB | 16 | 294 | 6 | 6 |

Mọi ca 20 dB và không nhiễu: RTL 0 lỗi.

- Kênh quá mạnh (tổng `|gain|` gần 3) làm tràn 24 bit và trả `CG_FAIL`. Kênh khoảng −30 dB cũng trả `CG_FAIL`.
- P2 ở 12 dB lỗi ít hơn rõ rệt với 16 vòng so với 4 vòng. `max_iters=4` đủ cho P0.


## 5. Trạng thái RTL

`phase_nco`, `chan_apply`, `complex_mac`, `vec_alu`, `fixed_div`, `cg_solver` đạt testbench riêng trên Icarus. Mode 1 đã ghép vào `otfs_core` và đạt testbench cả frame. Chưa chạy Questa, Quartus và board.

Trước khi chạy mode 1 trên board:

- Tùng: thêm vào `de2_115.qsf` các file `rtl/common/{complex_mac,vec_alu,fixed_div}.v` và `rtl/rx/{phase_nco,chan_apply,cg_solver}.v`.
- Thành: đặt `CAPS[2]=1` trong `de2_115_top` (hiện mặc định `CAPS=0`, `SET_CSI` bị từ chối).

## 6. Frame có training (14/12)

`otfs_core` nhận `TRAIN_EN=1`: TX ghi 4.096 mẫu training (`rtl/tx/training_gen.v`) trước dữ liệu, `tx_len = 4096 + LDATA`. RX bỏ qua phần đó (`data_start = rx_timing + 4096`) và detector dùng `t` bắt đầu từ 4096. Đã đối chiếu P0 `doppler_three_tap` với Huy: 4.240 mẫu TX và lưới RX khớp `fixed_tx`/`fixed_rx(train=1)` từng bit, detector 0 lỗi. Self-sync (`timing = 0xFFFF`) đã có (mục 7). Mode 2 ở mục 8.

Để chạy trên board:

- Thành: trong `de2_115_top` truyền `.TRAIN_EN(TRAIN_EN)` cho `u_core`, build với `TRAIN_EN=1` và `CAPS=8'h07` (bit 1 là mode 2, mục 8). `host/bridge.py` đòi `caps[0]=1` mới chạy ca có training.
- Tùng: thêm `rtl/tx/training_gen.v` vào `de2_115.qsf`. `tx_ram` và `rx_ram` lớn thêm 4.096 mẫu mỗi RAM (khoảng 256 Kbit).

## 7. Tự đồng bộ (14/12)

`rx_timing = 0xFFFF` chạy `rtl/rx/frame_sync.v`: tìm offset 0..16 từ 16 xung training rồi giải điều chế từ offset đó, `sync_offset` báo giá trị tìm được. Quy tắc ngưỡng ở spec mục 8.8. Tốn khoảng 540 đến 840 chu kỳ. Mode 0 và 1 đều dùng được.

Đã kiểm trên Icarus: 600 cửa sổ RX ngẫu nhiên cho cùng kết quả với `fixed_sync` của Huy (branch `huy`, 19417c6); testbench cả core ở P0 và P2. Chưa chạy Questa, Quartus và board.

- Tùng: thêm `rtl/rx/frame_sync.v` vào `de2_115.qsf`.
- Thành: `frame_ctrl` đã nhận `timing = 0xFFFF`, không cần sửa.

## 8. Ước lượng kênh trên FPGA, mode 2 (14/12)

`rtl/rx/channel_estimator.v` đo tối đa 4 tap từ training rồi ghi `tap_ram`, sau đó detector chạy như mode 1. Host đọc tap bằng `READ_TAPS`. Quy tắc ở spec mục 8.8. Tốn tối đa khoảng 1.200 chu kỳ. Khối mới đi kèm: `rtl/common/vec_angle.v`.

Đối chiếu trên Icarus với `fixed_estimate` của Huy (branch `huy`, 19417c6), 800 cửa sổ RX ngẫu nhiên ở P0 và P2, có nhiễu: cùng cờ và cùng delay ở mọi cửa sổ, Doppler lệch tối đa 0,0004 Hz, gain lệch tối đa 0,001.

**Giới hạn: mode 2 chỉ tốt khi ít nhiễu.** Số lỗi dưới đây tính bằng model Python của Huy; 20 frame P0 và 6 frame P2 cho mỗi mức:

| Ca | SNR | Tap thật (mode 1): lỗi | Tap ước lượng (mode 2): lỗi / frame giải được |
|---|---:|---:|---:|
| P0 `doppler_three_tap` | 25 dB | 0 | 0 / 19 |
| | 20 dB | 0 | 7 / 17 |
| | 12 dB | 1 | 322 / 16 |
| P2 `doppler_four_tap_p2` | 30 dB | 0 | 0 / 6 |
| | 25 dB | 0 | 40 / 6 |
| | 20 dB | 0 | 406 / 3 |

RTL cho đúng cùng số lỗi ở các ca P0 12 và 20 dB, nên đây là giới hạn của phương pháp: ngưỡng 6 lần nhiễu bỏ sót các tap yếu. Demo mode 2 nên dùng kênh không nhiễu hoặc từ 30 dB. Muốn tốt hơn thì phải đổi ngưỡng trong `model/estimator.py` và RTL cùng lúc.

- Doppler đo được trong khoảng ±3.906 Hz. Ngoài khoảng đó kết quả sai mà không báo lỗi.
- Tùng: thêm `rtl/rx/channel_estimator.v` và `rtl/common/vec_angle.v` vào `de2_115.qsf`.
- Thành: `CAPS=8'h07`. `frame_ctrl` đã nhận mode 2, không cần sửa.
- Chưa chạy Questa, Quartus và board.
