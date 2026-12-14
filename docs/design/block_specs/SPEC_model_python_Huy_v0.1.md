# Spec khối "Mô hình Python, Reference fixed-point & Vector" — phần việc của Huy

Phiên bản: v0.1 (bản nháp chờ duyệt) · Ngày: 12/12/2026 · Người phụ trách trong phân công: Bùi Quang Huy · Người thực hiện: Thanh (làm thay phần của Huy theo yêu cầu)
Phạm vi mốc: G1 → G2/G3 (`model/fixed.py`, vector) → G5 (detector) → G6 (estimator) → G7 (sweep, báo cáo, demo)

## Cập nhật 12/12/2026 tối (sau khi đọc `main` mới nhất `61a158b`)

- Tùng đã merge `tung/PC` (PR #1): có `host/{protocol,serial_link,bridge,report}.py`, `model/channel.py` (`apply_channel`), `configs/channel_cases.json`, Quartus P0/P2/selftest, `tb/g2.do`, `g3.do`, `g5.do`, `g6.do`, 41 test Python pass. Vì vậy:
  - `apply_channel` **đã có** và đã được `bridge.py` dùng. Huy **không viết lại**; chỉ dùng và báo Tùng nếu thấy lệch (mục 7.3 giữ làm mô tả hành vi). Tap trong JSON là `[delay, hz, gain_i, gain_q]`; nhiễu dùng `numpy.random.default_rng(noise_seed)` (trả lời Q6).
  - `bridge.py` tự định nghĩa `Profile(M, N, LCP, FS)` và `encode_taps` (gain Q2.14, `phase_inc = round(hz/FS·2³²)`), `λ = max(1, round(2·variance·2¹⁶))` (trả lời một phần Q5). `model/config.Profile` phải **tương thích trường** với Profile của bridge.
  - Phần `configs/` còn thiếu: `p0.json`, `p2.json`.
- Thanh xác nhận chưa ai code phần Huy (trả lời Q2). Code trên nhánh **`huy`** tách từ `main`, không push `main` (trả lời Q3). Plan: `docs/design/block_specs/PLAN_model_python_Huy.md`.
- Q4 (chép số học theo RTL): áp dụng mặc định, kiểm bằng Icarus.

## 0. Cách đọc spec này

- Spec này **không thay** [Đặc tả v0.3](../OTFS_FPGA_SPEC_v0.3.md) và [PLAN](../PLAN_OTFS_DE2_115.md). Nó gom mọi thứ liên quan tới phần việc của Huy vào một chỗ và bổ sung phần còn thiếu (định dạng file, quy tắc số học cụ thể, test plan, rủi ro, câu hỏi mở) để bắt đầu viết code.
- Khi lệch với Đặc tả v0.3 thì **theo Đặc tả v0.3** (CLAUDE.md: spec thắng plan về giao diện). Đặc tả mục 9 ghi "tên hàm là đề xuất… không được đổi đầu vào/đầu ra".
- Nhãn nguồn:
  - **[DOC …]**: lấy trực tiếp từ tài liệu. `SPEC` = OTFS_FPGA_SPEC_v0.3.md, `PLAN` = PLAN_OTFS_DE2_115.md, `G10` = docs/guide/10_phan_chia_cong_viec.md, `G9` = docs/guide/09_phan_chia_du_an.md, `G6g` = docs/guide/06_channel_model.md.
  - **[DOC (đề xuất)]**: tài liệu có ghi nhưng chính nó gắn "(đề xuất)".
  - **[RTL]**: lấy từ code Verilog Khôi đã merge vào `main` (commit `e75f215`), chủ yếu chú thích đầu file `rtl/common/fft_row_core.v`, `iq_quant.v`, `cp_remove.v`, `perf_counters.v`. Đây là sự thật hiện có, chưa phải tài liệu.
  - **[SUY LUẬN]**: người viết spec suy ra hoặc đề xuất thêm, cần Thanh/nhóm xác nhận.
- Hiện trạng repo (12/12/2026): `configs/`, `model/`, `host/`, `tests/` **trống** (chỉ `.gitkeep`). `tb/vectors/` chỉ có `g0/` (gói UART của Thanh). RTL TX + RX mode 0 của `otfs_core` đã có, nhưng testbench chỉ so với số thực có dung sai (`tb_otfs_core.v`: `TOL=3` LSB `iq16`; `tb_fft_row_core.v`: `TOL=32` LSB `iq24`) và ghi rõ "bit-exact check comes with model/fixed.py".

## 1. Khối được giao là gì

Nguồn: [DOC G10 "Tổng hợp công việc theo từng thành viên", mục 4] và [DOC G10 từng mốc, mục 3].

"Khối của Huy" là **toàn bộ phần mềm tham chiếu**: mô hình float64, mô hình kênh chạy trên PC, reference fixed-point khớp bit với RTL, bộ sinh vector cho testbench, mô hình detector và estimator, cùng sweep/báo cáo cuối kỳ. Huy cùng cặp với Khôi; ranh giới với cặp Thành + Tùng là port `otfs_core` (SPEC 8.5) [DOC G10 "Hai cặp làm việc"].

| Mốc | File / việc | Nguồn |
|---|---|---|
| G1 | `configs/{p0,p2,channel_cases}.json`; `model/{config,prbs,iq,otfs,channel,make_vectors}.py`; `tests/test_g1_model.py`; chạy pytest, xuất vector P0/P2 + `manifest.json` | DOC G10 G1 mục 3 |
| G2 | `model/fixed.py` (`fixed_tx`, bảng twiddle, quy tắc scale/rounding); `tests/test_g2_fixed.py`; vector bit-exact (ưu tiên vector FFT); bảng fixed-point trong tài liệu | DOC G10 G2 mục 3 |
| G3 | `fixed_rx` trong `model/fixed.py`; vector RX | DOC G10 G3 mục 3 |
| G4 | Không có việc riêng ("bắt đầu sớm G5"). CP3: duyệt kịch bản trình diễn R0 | DOC G10 G4 mục 3, bảng checkpoint |
| G5 | `model/detector.py` (`detect_dense`, `detect_cg`); stage CG trong `fixed.py`; `tests/test_g5_detector.py`; kiểm adjoint, dense vs CG, chốt số vòng CG (4/8/16), ngưỡng hội tụ, `λ` | DOC G10 G5 mục 3 |
| G6 | `model/estimator.py` (`sync`, `estimate`); stage estimator trong `fixed.py`; `tests/test_g6_estimator.py`; khóa ngưỡng sync, ngưỡng tin cậy `|C|`, dung sai Doppler/gain | DOC G10 G6 mục 3 |
| G7 | Sweep Python diện rộng; đồ thị board vs model; báo cáo cuối kỳ; slide; dẫn kịch bản demo | DOC G10 G7 mục 3 |

Không thuộc phần của Huy (nhưng là phụ thuộc trực tiếp): mọi RTL trong `otfs_core` (Khôi); `host/*.py` gồm `protocol`, `serial_link`, `bridge`, `report` (Tùng); `tb/*.do`, Quartus, lab (Tùng); `frame_ctrl`, transport UART (Thành) [DOC G10]. `host/bridge.py` **gọi** `model/channel.apply_channel`, nên chữ ký hàm này là hợp đồng giữa Huy và Tùng [DOC SPEC 6.2, 9].

## 2. Vấn đề cần giải quyết

Mọi kiểm chứng "khớp từng bit" của dự án đều cần một reference phần mềm: SPEC 9 ghi "`model/fixed.py` là reference duy nhất cho RTL. Mọi word length, scale và quy tắc làm tròn trong mục 8 phải có giá trị tương ứng trong file này" [DOC SPEC 9]. Không có nó thì:

- G2/G3 không qua được tiêu chí "144 mẫu TX `iq16` khớp từng bit" và "`grid_dd` sau `otfs_rx` khớp `fixed_rx` từng bit" [DOC G10 G2/G3 mục 4, PLAN 7.2]. Hiện RTL của Khôi chỉ được kiểm bằng dung sai [RTL].
- G4 thiếu mô hình kênh cho `host/bridge.py` (ca `identity`, `awgn_20`) và thiếu so sánh "BER board vs `fixed_rx` trên cùng RX I/Q" [DOC PLAN 7.2 G4].
- Thanh's `tb_frame_ctrl` đang phải dùng `tx_dump.hex` tự chép từ chính `otfs_core` thay cho `tb/vectors/p0/tx_iq.hex` của Huy [DOC PLAN_board_uart_ctrl_Thanh mục Task 18; memory dự án].
- G5/G6 không chốt được số vòng CG, `λ`, ngưỡng sync/estimator, nên Khôi không viết được RTL detector/estimator [DOC G10 G5/G6, SPEC 14].

Lịch: G10 đặt CP1 (G1 xong) tối 09/12 và CP2 (vector fixed khóa) tối 11/12 (phương án 1) hoặc 12/12 (phương án 2) [DOC G10 "Lịch trình"]. Hôm nay 12/12 phần G1 chưa có file nào, nên đây là **đường găng** của cả nhóm. G10 cũng ghi rõ rủi ro: "vector `fixed.py` của Huy trễ thì Khôi không kiểm được RTL" [DOC G10 "Rủi ro"].

## 3. Mục tiêu (đo được)

1. **G1:** `python -m pytest -q tests/test_g1_model.py` pass. Identity seed `0x12345678`: P0 ra 144 mẫu TX / 176 mẫu RX, khôi phục đủ 256 bit; P2 ra 4.608 / 4.640, khôi phục đủ 8.192 bit. `norm(full − reduced)/norm(full) ≤ 1e-10` trên impulse, tone, random ở P0 và P2 [DOC G10 G1 mục 4, PLAN 7.2 G1].
2. **G2:** `python -m pytest -q tests/test_g2_fixed.py` pass; `fixed_tx(0x12345678, p0)` cho 144 mẫu `iq16` **trùng từng bit** với `otfs_core` RTL hiện có (đối chiếu bằng Icarus khi Khôi đổi `tb_otfs_core` sang đọc `tx_iq.hex`); `clip_tx == 0` với seed fixture; manifest ghi đủ width/scale/rounding từng stage [DOC PLAN 7.2 G2; phần đối chiếu Icarus là SUY LUẬN vì nhóm chưa có Questa ở cặp Khôi + Huy].
3. **G3:** `fixed_rx(rx_iq, p0, timing)` cho `grid_dd` trùng từng bit với RTL; identity timing 0 và 5 → `(bits_checked, bit_errors) = (256, 0)` [DOC PLAN 7.2 G3].
4. **G4 (hỗ trợ):** `apply_channel` chạy ca `identity` trả đúng 176 mẫu = 144 mẫu TX + 32 mẫu 0, `noise_var = 0`, `clip = 0`; ca `awgn_20` (seed 41) tái lập được từng bit khi gọi lại cùng tham số [DOC PLAN 4.2, 7.3; "tái lập từng bit" là SUY LUẬN từ N6].
5. **G5:** test adjoint `|<Hu,v> − <u,Hᴴv>| ≤ 1e-9·‖u‖‖v‖` (SUY LUẬN cho ngưỡng); CG khớp dense P0 trên fixture hội tụ; `b = 0 → x = 0`; mẫu số hỏng → `CG_FAIL`; chốt `max_iters`, `tol`, `λ` và ghi vào SPEC 14 [DOC PLAN 4.4, 7.2 G5].
6. **G6:** fixture không nhiễu P0 offset 0/8/16, 2–3 tap khác delay: đúng offset, delay, thứ tự tap; training toàn 0 hoặc đỉnh ở offset 17 → `SYNC_FAIL`; dung sai Doppler/gain và ngưỡng `|C|` đã khóa [DOC PLAN 7.2 G6].
7. **G7:** một lệnh sweep tái lập được (seed ghi trong manifest) sinh đồ thị BER theo SNR cho R0/R1/R2 và đồ thị board vs model từ log `runs/` của Tùng [DOC G10 G7; dạng "một lệnh" là SUY LUẬN].

## 4. Ngoài phạm vi (non-goals)

| Không làm | Lý do |
|---|---|
| Viết hoặc sửa RTL (`otfs_core`, FFT, detector, estimator) | Thuộc Khôi [DOC G10]. Huy chỉ cung cấp reference và vector; nếu reference lệch RTL thì báo Khôi, không tự sửa RTL |
| `host/protocol.py`, `serial_link.py`, `bridge.py`, `report.py`, màn hình demo | Thuộc Tùng [DOC G10 G0, G4] |
| `tb/*.do` cho Questa | Thuộc Tùng [DOC G10] |
| Thiết kế lại số học FFT | RTL đã chọn cách chia scale; SPEC 8.5 cho phép "người viết core chọn, khóa trong `model/fixed.py`" [DOC SPEC 8.5 `fft_row_core`]. `fixed.py` chép theo RTL [SUY LUẬN, xem câu hỏi Q4] |
| Dense detector cho P2 | Ma trận 4.096 × 4.096 phức ≈ 256 MB; PLAN chỉ yêu cầu bản dense cho P0 [DOC PLAN 4.4] |
| MIMO, QAM bậc cao, FEC, pilot DD nhúng, delay phân số, nhiều tap cùng delay, CFO riêng | SPEC 12 |
| Chứng minh OTFS hơn OFDM | SPEC 12: đối chứng chính là R0 ↔ R1 ↔ R2 |

## 5. Người dùng của khối (user stories)

- **Khôi (RTL):** muốn file `.hex` đọc được bằng `$readmemh` cho từng stage (bit, lưới DD, lưới sau IFFT, `iq16`, lưới RX) để testbench so từng từ thay cho dung sai hiện tại.
- **Tùng (host):** muốn gọi `apply_channel(x, taps, snr_db, noise_seed, offset, prof)` trong `bridge.py` và nhận đúng `LBURST + 32` mẫu `iq16`, `noise_var` để tính `λ`, cùng số lần clipping.
- **Thanh (`frame_ctrl`, G4):** muốn `tb/vectors/p0/tx_iq.hex` để thay `tx_dump.hex` tự sinh trong `tb_frame_ctrl`.
- **Khôi (G5/G6):** muốn word length, số vòng CG, `λ`, ngưỡng sync và ngưỡng `|C|` đã chốt trước khi viết `cg_solver`, `frame_sync`, `channel_estimator`.
- **Cả nhóm (báo cáo):** muốn đồ thị BER R0/R1/R2 và bảng đối chiếu board vs model, mỗi điểm truy ngược được tới seed và `frame_id`.
- **Ca biên:** seed `0` bị từ chối; burst toàn 0 không gây chia cho 0 khi tính SNR (dùng `Pnoise = 0`); `b = 0` trong CG trả `x = 0`; sync không tìm thấy trả lỗi chứ không trả offset rác.

## 6. Giao diện và kiểu dữ liệu

### 6.1. Quy ước chung [DOC SPEC 3.1, 8.1; PLAN 3]

| Quy ước | Giá trị |
|---|---|
| Trục lưới | `Xdd[m, k]`, `m` delay (axis 0), `k` Doppler (axis 1). Ô của ký hiệu `i` là `(i // N, i % N)`, địa chỉ `m*N + k` |
| Sau IFFT | mẫu `(m, n)` ở cùng địa chỉ `m*N + n` |
| Burst dữ liệu | mẫu `t = n*(M+LCP) + j`; `j < LCP` → `m = M−LCP+j` (CP), còn lại `m = j−LCP` |
| PRBS | LFSR 32 bit, seed ≠ 0; bit ra = `s & 1`; `s = (s >> 1) ^ (0x80200003 if bit else 0)` |
| QPSK | cặp `(bI, bQ)`, `bI` trước; `I = −0,5 nếu bI else +0,5`, tương tự Q. Demap: `bI = (I < 0)`, đúng 0 cho bit 0 |
| `iq16` | Q2.14 signed, `[−2, 2 − 2⁻¹⁴]`; byte `I_lo, I_hi, Q_lo, Q_hi`; trong hex `{Q[15:0], I[15:0]}` |
| `iq24` | W24 F18; `{Q[23:0], I[23:0]}`; `iq16 → iq24` = mở rộng dấu rồi dịch trái 4 bit |
| Đổi số thực → số nguyên | làm tròn gần nhất, điểm giữa về chẵn (`numpy.rint`), rồi bão hòa; không wraparound |
| Biến đổi float | unitary (`norm="ortho"`), không `fftshift` |
| `Fs` | 2.000.000 mẫu phức/s |

### 6.2. Profile và file cấu hình

`Profile` có `M, N, LCP, FS = 2_000_000` và các đại lượng suy ra `MN, LDATA, LBURST, LRX` theo SPEC 8.1 [DOC SPEC 8.1, 9]. Thêm `profile_id` (0 hoặc 2) [DOC PLAN 3] và `train` (0/1) để tính `LBURST = train*4096 + LDATA` [SUY LUẬN: SPEC cho công thức nhưng chưa nói `train` nằm ở đâu].

Schema JSON [SUY LUẬN]:

```json
// configs/p0.json
{"profile_id": 0, "M": 16, "N": 8, "LCP": 2, "FS": 2000000, "train_len": 4096}
// configs/channel_cases.json (5 ca, PLAN 7.3)
{"identity": {"taps": [[0, 0.0, [1.0, 0.0]]], "snr_db": null, "noise_seed": null,
              "offsets": [0], "train": 0, "profiles": ["p0", "p2"], "rx_mode": 0}, ...}
```

Mỗi tap là `[delay_samples, doppler_hz, [gain_re, gain_im]]`. `snr_db = null` nghĩa là không nhiễu. Giá trị 5 ca lấy nguyên PLAN 7.3 [DOC]:

| Ca | Tap `(delay, Hz, gain)` | Ghi chú |
|---|---|---|
| `identity` | `(0, 0, 1)` | không nhiễu, offset 0, R0 |
| `awgn_20` | `(0, 0, 1)` | 20 dB, `noise_seed = 41`, R0 |
| `static_two_tap` | `(0, 0, 0.85)`, `(1, 0, 0.30−0.10j)` | không nhiễu rồi 20 dB, R1 |
| `doppler_three_tap` | `(0, 0, 0.85)`, `(1, +500, 0.30−0.10j)`, `(2, −1000, 0.18+0.12j)` | training bật, offset 0/8/16, R1/R2 |
| `doppler_four_tap_p2` | như trên + `(6, +750, 0.15−0.05j)` | P2, training bật |

### 6.3. Hàm Python [DOC SPEC 9, PLAN 5 và 7.2; chi tiết kiểu trả và ngoại lệ là SUY LUẬN]

| File | Hàm | Vào | Ra / ghi chú |
|---|---|---|---|
| `model/config.py` | `load_profile(name, train=0)` | `"p0"`/`"p2"` | `Profile` (dataclass bất biến). Tên lạ → `ValueError` |
| `model/prbs.py` | `prbs_bits(seed, nbits)` | u32 ≠ 0 | `uint8[nbits]`. Seed 0 → `ValueError` |
| `model/iq.py` | `qpsk_map(bits)` | `uint8[2K]` | `complex128[K]`, ±0,5 |
| | `qpsk_demap(sym)` | `complex[K]` | `uint8[2K]` |
| | `quantize(x)` | `complex[L]` | `(int16[L,2], clip_count)`; cột 0 = I, 1 = Q; `clip_count` = số **thành phần** bị bão hòa [DOC PLAN 7.2 G1] |
| | `pack_iq(q)` / `unpack_iq(b)` | `int16[L,2]` / `bytes` | `bytes` / `int16[L,2]`; `len(b) % 4 ≠ 0` → `ValueError` |
| `model/otfs.py` | `grid_from_symbols(sym, prof)` | `complex[MN]` | `complex[M,N]` |
| | `tx_full`, `tx_reduced(xdd, prof)` | `complex[M,N]` | `complex[LDATA]` có CP |
| | `rx_full`, `rx_reduced(y, prof, start)` | `complex[L]`, chỉ số đầu dữ liệu | `complex[M,N]`; `start + LDATA > L` → `ValueError` |
| `model/channel.py` | `apply_channel(x, taps, snr_db, noise_seed, offset, prof)` | burst `complex[LBURST]` | `(int16[LBURST+32,2], noise_var, clip_count)`; `offset ∉ 0..16` hoặc > 4 tap → `ValueError` |
| `model/detector.py` | `detect_dense(ydd, taps, lam)` | `complex[M,N]` | `(complex[M,N], 0, flags)`; chỉ P0 |
| | `detect_cg(ydd, taps, lam, iters)` | | `(complex[M,N], iters_used, flags)` |
| `model/estimator.py` | `sync(y, prof)` | cửa sổ RX | `offset` hoặc `None` (+ cờ `SYNC_FAIL`) |
| | `estimate(y, offset, prof)` | | `(taps, flags)`, ≤ 4 tap, sắp theo delay |
| `model/fixed.py` | `fixed_tx(seed, prof)` | | dict `bits, grid_dd, grid_dt, tx_iq16, clip_tx` [DOC PLAN 7.2 G2] |
| | `fixed_rx(rx_iq, prof, timing, ref_bits=None)` | `int16[L,2]` | dict `grid_dd, bits, bits_checked, bit_errors` [DOC PLAN 7.2 G3]; thêm `grid_rx` (lưới trước FFT) và `clip_rx` [SUY LUẬN]. `ref_bits` để tính BER |
| | `fft_row_fixed(row, inverse)` | `int[N,2]` (iq24) | `(int[N,2], sat_count)` [SUY LUẬN: tách riêng để sinh vector FFT trước, theo G10 G2] |
| `model/make_vectors.py` | CLI `--profile --out [--seed] [--stage]` | | file vector + `manifest.json` |

`taps` trong mọi hàm: list `(delay_samples:int, doppler_hz:float, gain:complex)`. Detector nhận thêm dạng đã lượng tử `(delay, phase_inc:int32, gain_iq16)` khi chạy fixed (G5) [SUY LUẬN].

### 6.4. Định dạng vector và manifest [tên file DOC PLAN 7.2 G1/G2; định dạng là SUY LUẬN]

Thư mục `tb/vectors/<profile>/`. Mọi `.hex`: **một từ mỗi dòng, chữ thường, đủ chữ số, không tiền tố**, đọc được bằng `$readmemh` (khác định dạng `g0/` của Thanh vốn là gói byte có độ dài).

| File | Số dòng (P0) | Mỗi dòng | Stage |
|---|---:|---|---|
| `tx_bits.hex` | 128 | 1 chữ số: `{bQ, bI}` | đầu ra `prbs32`, thứ tự `i` |
| `grid_dd.hex` | 128 | 12 chữ số `iq24` `{Q, I}` | sau `qpsk_mapper`, địa chỉ `m*N+k` |
| `grid_dt.hex` | 128 | 12 chữ số `iq24` | sau `otfs_tx` (IFFT từng hàng) |
| `tx_iq.hex` | 144 | 8 chữ số `iq16` `{Q, I}` | sau `cp_insert → iq_quant` |
| `fft_cases.hex` | tùy | 12 chữ số | impulse, DC, tone, random; đầu vào và kỳ vọng FFT/IFFT 1 hàng |
| `rx_<case>_s<offset>.hex` | 176 | 8 chữ số `iq16` | cửa sổ RX từ `apply_channel` |
| `rx_grid_<case>_s<offset>.hex` | 128 | 12 chữ số `iq24` | sau `otfs_rx` (`fixed_rx["grid_dd"]`) |
| `rx_bits_<case>_s<offset>.hex` | 128 | 1 chữ số | sau `qpsk_demapper` |

`manifest.json` [DOC PLAN 7.2 G1: "profile, seed, số mẫu, ordering"; G2: "width, scale và rounding từng stage"]:

```json
{"profile": "p0", "M": 16, "N": 8, "LCP": 2, "seed": "0x12345678", "git_rev": "...",
 "ordering": {"grid": "m*N+k", "burst": "n*(M+LCP)+j, CP first", "hex": "{Q,I}"},
 "stages": [{"name": "grid_dd", "format": "iq24", "W": 24, "F": 18, "file": "grid_dd.hex"}, ...],
 "fft": {"twiddle": "W18 F16, 32-point cos table", "scale": "odd log2N prescale 46341; first floor(L/2) stages >>1",
         "rounding": "half-even", "saturation": "24 bit per component"},
 "expected": {"bits_checked": 256, "bit_errors": 0, "clip_tx": 0},
 "cases": {"rx_identity_s0": {"taps": [...], "snr_db": null, "noise_seed": null, "noise_var": 0.0}}}
```

## 7. Hành vi và thuật toán

### 7.1. Float: PRBS, QPSK, lượng tử [DOC SPEC 3.1, PLAN 3, 7.2 G1]

- `quantize`: `v = rint(x * 2**14)` từng thành phần, kẹp về `[−32768, 32767]`, đếm số thành phần bị kẹp. Kiểm: `2.0 → 32767`, `−2.0 → −32768`, `0.5 → 8192`, `0.5·2⁻¹⁴ → 0`, `1.5·2⁻¹⁴ → 2`.
- `pack_iq`: `q.astype('<i2').tobytes()` cho ra đúng `I_lo, I_hi, Q_lo, Q_hi` [SUY LUẬN: tận dụng numpy, không viết vòng lặp].

### 7.2. Float: OTFS đầy đủ và rút gọn [DOC PLAN 4.1, SPEC 6.1]

```python
# TX
x_dt_full = ifft(fft(ifft(x_dd, axis=1, norm="ortho"), axis=0, norm="ortho"), axis=0, norm="ortho")
x_dt      = ifft(x_dd, axis=1, norm="ortho")
# Serialize theo cột n, mỗi cột: x_dt[M-LCP:M, n] rồi x_dt[0:M, n]
# RX: lấy y_dt[m, n] = y[start + n*(M+LCP) + LCP + m]
y_dd_full = fft(ifft(fft(y_dt, axis=0, norm="ortho"), axis=0, norm="ortho"), axis=1, norm="ortho")
y_dd      = fft(y_dt, axis=1, norm="ortho")
```

Ghi chú: `fft` rồi `ifft` theo axis 0 triệt tiêu nhau, nên `full == reduced` là phép kiểm có ý nghĩa về thứ tự trục và serialize, không phải về số học [SUY LUẬN]. Test vẫn chạy cả hai đường như PLAN yêu cầu.

### 7.3. Mô hình kênh `apply_channel` [DOC SPEC 6.2, PLAN 4.2, G6g 6.2]

1. `x[t]`, `t = 0..LBURST−1` (gồm training nếu có), 0 ngoài burst.
2. `y_clean[t] = Σp hp · exp(j·2π·fp·t/Fs) · x[t − dp]` cho `t = 0..LBURST+32−1−offset` (đuôi kênh giữ lại nếu còn chỗ).
3. `Psignal = mean(|y_clean[t]|²)` chỉ trên phần dữ liệu có CP (`t = train*4096 .. train*4096 + LDATA − 1`), trước nhiễu.
4. Đặt vào cửa sổ dài `LBURST + 32` tại vị trí `offset` (`0 ≤ offset ≤ 16`); pha Doppler không đổi theo offset.
5. Nếu `snr_db` là `None`: `Pnoise = 0`. Ngược lại `Pnoise = Psignal / 10**(snr_db/10)`, cộng nhiễu phức phương sai `Pnoise/2` mỗi nhánh **trên toàn cửa sổ**.
6. `quantize` một lần, trả `(rx_iq16, Pnoise, clip_count)`.

[SUY LUẬN] Bộ sinh nhiễu: `numpy.random.default_rng(noise_seed).standard_normal((L, 2))`. NumPy không cam kết luồng số giống hệt giữa mọi phiên bản, nên **file RX I/Q đã lưu là nguồn sự thật** cho so sánh board vs model (PLAN 7.3 cũng yêu cầu "Python và FPGA dùng cùng file I/Q nhận") và manifest ghi phiên bản numpy.

[SUY LUẬN] Thứ tự bước 4 ↔ 5: nhiễu cộng cả vào 32 mẫu đệm và vùng trước offset (G6g bước 5 cộng nhiễu sau khi đặt cửa sổ). Điều này quan trọng cho G6 vì `frame_sync` đo nền nhiễu.

### 7.4. Reference fixed-point G2/G3 (khớp bit với RTL hiện có)

Toàn bộ mục này chép quy tắc số học **từ RTL Khôi đã viết** [RTL], vì SPEC để người viết core chọn cách chia scale và khóa trong `fixed.py` [DOC SPEC 8.5]. Dùng số nguyên Python (`int`/`np.int64`), không dùng float ở bất kỳ stage nào.

**Hàm làm tròn chung** `rs(v, sh)`: `v / 2^sh` làm tròn half-even, rồi bão hòa 24 bit (`[−2²³, 2²³−1]`) từng thành phần; trả thêm cờ bão hòa. `rs(v, 0)` chỉ bão hòa [RTL `fft_row_core.v`].

**TX** (`fixed_tx(seed, prof)`):

1. `bits = prbs_bits(seed, 2*MN)`; cặp `i` → `{bQ, bI}`.
2. `grid_dd[i] = (±131072, ±131072)` (`I = −131072 nếu bI`) [DOC SPEC 8.5 `qpsk_mapper`].
3. Mỗi hàng `m`: `grid_dt[m, :] = fft_row_fixed(grid_dd[m, :], inverse=1)`.
4. `cp_insert`: với `n = 0..N−1` lấy `m = M−LCP..M−1` rồi `m = 0..M−1`, đọc `grid_dt[m, n]` [DOC SPEC 8.5].
5. `iq_quant`: mỗi thành phần `r = x >> 4` (dịch số học), cộng 1 nếu `x[3] = 1` và (`x[2:0] ≠ 0` hoặc `x[4] = 1`), rồi kẹp về 16 bit; đếm mẫu có I **hoặc** Q bị kẹp [RTL `iq_quant.v`].
6. `clip_tx` = số lần bão hòa trong FFT TX + số mẫu bị kẹp ở `iq_quant` (xem rủi ro R4 về cách đếm).

**`fft_row_fixed(row, inverse)`** [RTL `fft_row_core.v`, chú thích "model/fixed.py must copy bit for bit"], `L = log2(N)`:

1. Nạp `x[n]` vào `a[bitrev(n)]`.
2. Nếu `L` lẻ: mỗi từ `a[i] = rs(a[i] · 46341, 16)` (46341 ≈ 1/√2 ở F16).
3. Tầng `s = 0..L−1`, `half = 2^s`; với mỗi cặp `(ia, ib = ia + half)`, `pos = ia mod half`:
   - `k = pos << (4 − s)` (chỉ số trên vòng tròn 32 điểm); `cos_k`, `sin_k` lấy từ bảng `qcos[0..8] = 65536, 64277, 60547, 54491, 46341, 36410, 25080, 12785, 0` với `cos_k = qcos[k]` nếu `k ≤ 8`, ngược lại `−qcos[16−k]`; `sin_k = qcos[8−k]` nếu `k ≤ 8`, ngược lại `qcos[k−8]`.
   - `W = (cos_k, −sin_k)` cho FFT, `(cos_k, +sin_k)` cho IFFT.
   - `t.re = rs(b.re·W.re − b.im·W.im, 16)`, `t.im = rs(b.re·W.im + b.im·W.re, 16)` (làm tròn trên **cả tổng**).
   - `a' = a + t`, `b' = a − t`; nếu `s < L//2` thì `a' = rs(a + t, 1)`, `b' = rs(a − t, 1)`, ngược lại `rs(·, 0)`.
4. Kết quả `a[0..N−1]` theo thứ tự tự nhiên.

Tổng hệ số: N = 8 → `1/√2 · 1/2 = 1/√8`; N = 32 → `1/√2 · 1/4 = 1/√32`, đúng hợp đồng unitary [SUY LUẬN, tính lại từ RTL]. Bảng chỉ hỗ trợ `N ≤ 32` (đủ cho P0 và P2) [RTL].

**RX** (`fixed_rx(rx_iq, prof, timing)`):

1. `data_start = timing + train*4096` [DOC SPEC 8.5 trình tự RX].
2. `cp_remove`: `grid_rx[m, n] = rx_iq[data_start + n*(M+LCP) + LCP + m] << 4` (mở rộng dấu) [RTL `cp_remove.v`].
3. Mỗi hàng: `grid_dd[m, :] = fft_row_fixed(grid_rx[m, :], inverse=0)`; `clip_rx` = số lần bão hòa.
4. Demap: `bI = (I < 0)`, `bQ = (Q < 0)` theo `i = 0..MN−1`.
5. `bits_checked = 2·MN`, `bit_errors = popcount(bits ^ ref_bits)` nếu có `ref_bits` [DOC SPEC 8.5 `ber_counter`].

### 7.5. Detector float G5 [DOC PLAN 4.4, SPEC 6.3]

Toán tử (không dựng ma trận trừ bản dense P0):

```text
H(x)  = U_rx( P( C( T(x) ) ) )        Hᴴ(y) = Tᴴ( Cᴴ( Pᴴ( U_rxᴴ(y) ) ) )
C(x)[n]  = Σp hp·exp(jωp(data_start+n))·x[n−dp]            (0 ngoài frame)
Cᴴ(z)[m] = Σp conj(hp·exp(jωp(data_start+m+dp)))·z[m+dp]
```

- `T` = `tx_reduced` (IFFT Doppler + serialize + CP); `Tᴴ` cộng mẫu CP vào mẫu đuôi tương ứng rồi đảo serialize và FFT unitary (chỉ bỏ CP sẽ sai adjoint). `P` giữ mẫu sau CP; `Pᴴ` chèn 0 vào vị trí CP. `U_rx` = reshape + FFT Doppler. `ωp = 2π·fp/Fs`. `data_start = 4096` khi có training, 0 khi không.
- `detect_dense`: dựng `H` (128 × 128 ở P0) từ vector cơ sở, giải `(HᴴH + λI)x = Hᴴy` bằng `numpy.linalg.solve`.
- `detect_cg`: `b = Hᴴy`, `x = 0`, `r = b`, `p = r`, `rho = Re(rᴴr)`; nếu `rho = 0` trả `x = 0`, `iters = 0`. Mỗi vòng `q = Hᴴ(Hp) + λp`, `den = Re(pᴴq)`; `den ≤ eps` → cờ `CG_FAIL`, trả nghiệm hiện tại; `α = rho/den`, `x += αp`, `r −= αq`, `rho_new = Re(rᴴr)`; dừng khi `rho_new ≤ tol²·rho_0` hoặc đủ `iters`; `p = r + (rho_new/rho)p`.
- `λ = max(noise_variance/0,5, 2⁻¹⁶)`; trên dây `lambda_q16 = round(λ·2¹⁶)` [DOC PLAN 4.4, 6.1].
- Cờ trả về theo bit `READ_RESULT.flags`: bit 2 `CG_FAIL` [DOC PLAN 6.1].
- Việc chốt: chạy 4/8/16 vòng trên `static_two_tap` và `doppler_three_tap` (không nhiễu và 20 dB), chọn số vòng nhỏ nhất cho BER bằng dense trên fixture SNR cao, và `tol` [DOC G10 G5]. Giá trị khởi đầu `tol = 1e-3`, `eps = 2⁻³⁰` [SUY LUẬN].

### 7.6. Detector fixed G5 [SUY LUẬN toàn bộ, chốt cùng Khôi trước khi viết RTL]

SPEC 8.8 để port G5 "chốt tại G5 sau khi khóa word length" [DOC SPEC 8.8, 14]. Đề xuất khởi đầu, chỉ để có điểm xuất phát cho thảo luận:

| Đại lượng | Đề xuất | Căn cứ |
|---|---|---|
| Tap từ `SET_CSI` | `delay:u16`, `phase_inc:i32` = `round_even(f/Fs·2³²)`, gain `I:i16, Q:i16` Q2.14 | phase_inc từ DOC PLAN 4.3; gain Q2.14 là SUY LUẬN (câu hỏi Q5) |
| `phase_nco` | pha u32 tích lũy modulo 2³², `cos/sin` W18 F16 từ LUT | W18 F16 từ DOC SPEC 8.8; kích thước LUT chưa có |
| Vector `x, r, p, q` | phức W32 F18 mỗi thành phần | PLAN 4.4 nêu "W=32" làm ví dụ và 4 vector |
| Tích vô hướng | accumulator 80 bit, rồi đổi scale | DOC PLAN 4.4 |
| `λ` | Q16.16 u32 | DOC PLAN 6.1 |
| Chia `rho/den` | divider tuần tự, thương Q?.? | chưa có; chốt cùng Khôi |
| Ngưỡng `CG_FAIL` | `den ≤ 0`, hoặc `den < 2⁻²⁰` sau scale, hoặc bão hòa | DOC PLAN 4.4 nêu 3 điều kiện, giá trị là SUY LUẬN |

Cách làm: viết `fixed.py` stage CG song song với float, đo sai số so với float trên 2 fixture, rồi đề xuất bảng cuối cho Khôi. `fixed_cg` trả `x_hat`, `iters`, `flags` và các vector trung gian vòng 1 để Khôi so từng stage.

### 7.7. Estimator G6 [DOC PLAN 4.3, SPEC 6.3]

- Training: `t = r·256`, `r = 0..15`, `I = 8192` (0,5), `Q = 0`; còn lại 0 [DOC SPEC 8.5 `training_gen`].
- `sync`: `E[l] = mean_r |y[r·256 + l]|²` với `l = 0..16+LCP`; nền nhiễu = trung bình năng lượng tại offset 64..95 giữa các xung; ngưỡng `max(6·noise_floor, (4·2⁻¹⁴)²)`; chọn `l` sớm nhất qua ngưỡng; ngoài `0..16` → `SYNC_FAIL`.
- `estimate`: quét `d = 0..LCP`, giữ tối đa 4 tap mạnh nhất vượt ngưỡng, sắp theo delay, cờ `TAP_TRUNCATED` nếu cắt, `CSI_FAIL` nếu không có tap. Doppler: `C = Σ(r=0..14) z_(r+1)·conj(z_r)`, `f = arg(C)·Fs/(2π·256)`, dừng nếu `|C|` dưới ngưỡng tin cậy. Gain: `h = (1/(16·0,5))·Σ z_r·exp(−j2πf(r·256+d)/Fs)`. Xuất `(delay, phase_inc, gain_i, gain_q)`.
- [SUY LUẬN] Ngưỡng chọn tap theo delay chưa có trong docs; đề xuất dùng cùng công thức ngưỡng sync áp cho `mean_r |z_r|²` tại từng `d`. Ngưỡng `|C|` và dung sai Doppler/gain chốt bằng đo trên fixture (câu hỏi Q11).
- [DOC PLAN 4.3] Giới hạn: một tap mỗi delay nguyên, tap không đổi trong burst; `|f| < 3.906,25 Hz`.

### 7.8. Sweep, đồ thị, báo cáo G7 [DOC G10 G7; cách làm là SUY LUẬN]

- `model/sweep.py --profile p0 --cases ... --snr 0:2:30 --frames K` → CSV/JSON BER theo SNR cho R0, R1 (CSI thật), R2 (CSI ước lượng), ghi seed từng frame.
- Đồ thị board vs model đọc log `runs/<run_id>/` do `host/report.py` của Tùng ghi; ghép theo `frame_id` [DOC SPEC N6, N7].
- Báo cáo/slide: theo cấu trúc F1–F6, N1–N7 và bảng R0 ↔ R1 ↔ R2 [DOC SPEC 4, 5, 12]. Dạng file (Beamer, PowerPoint) chưa chốt (câu hỏi Q12).

## 8. Độ chính xác, kích thước, thời gian chạy

| Kiểm | Ngưỡng | Nguồn |
|---|---|---|
| `full` vs `reduced` float | `≤ 1e-10` RMS chuẩn hóa | DOC SPEC N1 |
| `fixed_tx` vs `tx_reduced` | `max|tx_iq16/2¹⁴ − tx_reduced| ≤ 4·2⁻¹⁴` | DOC (đề xuất) PLAN 7.2 G2 |
| `fixed_*` vs RTL | trùng từng bit | DOC SPEC N1, PLAN 7.2 G2/G3 |
| Adjoint | `≤ 1e-9` tương đối | SUY LUẬN |
| CG vs dense P0 (float, đã hội tụ) | `‖x_cg − x_dense‖/‖x_dense‖ ≤ 1e-6` | SUY LUẬN |
| Estimator fixture sạch | offset và delay đúng tuyệt đối; Doppler/gain trong dung sai đo được | DOC PLAN 7.2 G6 |

Kích thước: P0 vector < 10 KB; P2 `tx_iq.hex` 4.608 dòng (~41 KB), có training ~80 KB [SUY LUẬN]. Thời gian: toàn bộ `pytest` G1–G2 dưới 30 s trên laptop; `fft_row_fixed` viết bằng Python thuần đủ nhanh cho P2 (32 hàng × 32 điểm) [SUY LUẬN].

## 9. Yêu cầu, tiêu chí nghiệm thu và test plan

### 9.1. Mức ưu tiên [SUY LUẬN, theo "G4 là mục tiêu phải đạt" của DOC G10]

- **P0 (phải có cho G4):** G1 đầy đủ; `fixed_tx`, `fixed_rx`, `fft_row_fixed`; `make_vectors` cho P0; `apply_channel` với `identity` và `awgn_20`.
- **P1 (G5, cộng thêm ở phương án 1):** `detector.py` float + fixed CG; ca `static_two_tap`, `doppler_three_tap`.
- **P2 (G6/G7, chỉ ở phương án 2):** `estimator.py`; vector P2; sweep, đồ thị, báo cáo.

### 9.2. `tests/test_g1_model.py` [DOC PLAN 7.2 G1]

- `prbs_bits(0x12345678, 16)` khớp LFSR viết lại trong test.
- `qpsk_map([0,0, 0,1, 1,1, 1,0]) == [.5+.5j, .5−.5j, −.5−.5j, −.5+.5j]`.
- Kích thước P0 144/176/256, P2 4.608/4.640/8.192.
- `full` vs `reduced` ≤ 1e-10 trên impulse, tone, random, P0 và P2.
- Identity offset 0 và 5: `qpsk_demap(rx_reduced(...)) == bits`.
- Các giá trị biên của `quantize` (mục 7.1) và `clip_count`.
- `pack_iq` đúng thứ tự byte, `unpack_iq(pack_iq(q)) == q`.
- [SUY LUẬN] `apply_channel` identity: 144 mẫu đầu = `quantize(x)`, 32 mẫu cuối = 0; offset 5 dời đúng 5 mẫu; `awgn_20` gọi hai lần ra cùng kết quả và SNR đo lại nằm trong 20 ± 1 dB.

### 9.3. `tests/test_g2_fixed.py` [DOC PLAN 7.2 G2, thêm SUY LUẬN có ghi]

- `fixed_tx(0x12345678, p0)["bits"] == prbs_bits(0x12345678, 256)`.
- Sai số so với float ≤ 4·2⁻¹⁴; `clip_tx == 0`.
- Manifest có đủ width/scale/rounding từng stage.
- [SUY LUẬN] `fft_row_fixed`: impulse → hằng `round(x/√N)`, DC → impulse; IFFT(FFT(x)) lệch ≤ vài LSB; bão hòa ở input ±2²³ đếm đúng.
- [SUY LUẬN, G3] `fixed_rx(quantize-lại TX + 32 mẫu 0, p0, 0)` → `(256, 0)`; timing 5 với cửa sổ dời 5 mẫu → `(256, 0)`.
- [SUY LUẬN] Đối chiếu RTL: chạy Icarus `tb_otfs_core` với đọc `tx_iq.hex` (Khôi thêm), kỳ vọng 0 khác biệt. Trước khi Khôi sửa testbench, Huy tự chạy một testbench nhỏ đọc `txr_rdata` và `$writememh` để so (không sửa RTL).

### 9.4. G5, G6 [DOC PLAN 7.2 G5/G6]

- G5: adjoint; CG khớp dense P0; `b = 0 → x = 0`; mẫu số không hợp lệ → `CG_FAIL`; fixed CG gần float trong dung sai đã chốt.
- G6: offset 0/8/16 đúng, delay và thứ tự tap đúng; training toàn 0 hoặc đỉnh ở 17 → `SYNC_FAIL`, `bits_checked = 0`.

### 9.5. Cách chạy [SUY LUẬN]

- Python ≥ 3.10, `numpy`, `pytest` (máy Linux trong VM có numpy 2.2.6, **chưa có pytest**). Không thêm thư viện khác cho model; `matplotlib` chỉ cho G7.
- Chạy từ thư mục gốc repo: `python -m pytest -q tests/test_g1_model.py`, `python -m model.make_vectors --profile p0 --out tb/vectors/p0`.
- Đối chiếu RTL bằng Icarus như Khôi (`iverilog -g2001`), vì cặp Khôi + Huy không có Questa [DOC G10 "Hai cặp"].

## 10. Phụ thuộc

| Cần gì | Từ ai | Trạng thái 12/12 |
|---|---|---|
| Quy tắc số học FFT, `iq_quant`, `cp_remove` | Khôi (RTL) | Có trong `main` `e75f215` |
| Khôi đổi `tb_otfs_core`/`tb_fft_row_core` sang so bit-exact với `.hex` | Khôi | Chưa |
| Port và word length G5/G6 trong SPEC 8.8 | Khôi + Huy | Chưa |
| `TRAIN_EN`/training trong `otfs_core` | Khôi | Chưa (memory dự án: core chưa có `TRAIN_EN`) |
| `bridge.py` gọi `apply_channel` | Tùng | Chưa có `host/` |
| Log board `runs/` cho G7 | Tùng | Chưa |
| Ai cung cấp gì cho Huy | — | Huy **cung cấp** cho: Khôi (vector), Tùng (`apply_channel`, `λ`), Thanh (`tx_iq.hex`) |

## 11. Rủi ro

| # | Rủi ro | Ảnh hưởng | Giảm thiểu |
|---|---|---|---|
| R1 | Trễ lịch: G1 đáng lẽ xong 09/12 | Khôi không kiểm bit-exact, G4 thiếu kênh | Làm theo thứ tự P0 ở 9.1; ra `tx_iq.hex` và `apply_channel` trước |
| R2 | `fixed.py` lệch RTL do hiểu sai chú thích | Vector sai, mất thời gian debug | Viết `fft_row_fixed` theo đúng từng dòng RTL; so với chính RTL bằng Icarus ngay khi xong |
| R3 | Chú thích RTL và code RTL lệch nhau | `fixed.py` đúng chú thích nhưng sai RTL | Kiểm thực nghiệm bằng Icarus, không chỉ đọc chú thích; báo Khôi nếu lệch |
| R4 | Đếm clipping: RTL đếm **mỗi chu kỳ** có `quant_clip || fft_sat` khi `tx_busy` [RTL `perf_counters.v`], không phải mỗi thành phần | `clip_tx` của model khác RTL khi có bão hòa | Model đếm theo đúng sự kiện RTL (mỗi butterfly/mỗi mẫu có bão hòa); ghi rõ trong manifest; fixture chuẩn có `clip = 0` nên không chặn G2 |
| R5 | Luồng số ngẫu nhiên numpy đổi giữa phiên bản | `awgn_20` không tái lập | Lưu file RX I/Q và phiên bản numpy trong manifest/run |
| R6 | P2 dense detector quá lớn | Hết RAM PC | Dense chỉ P0 (non-goal) |
| R7 | Word length CG chọn sai | RTL G5 không hội tụ | Chốt bằng đo `fixed` vs float trước, có sự đồng ý của Khôi |
| R8 | Hai người cùng sửa `tb/vectors/` (Thanh dùng `g0/`, `g4/`) | Xung đột file | Huy chỉ ghi `tb/vectors/p0/`, `tb/vectors/p2/` |

## 12. Câu hỏi mở

| # | Câu hỏi | Ai trả lời | Chặn? |
|---|---|---|---|
| Q1 | Deadline là phương án 1 (17/12) hay 2 (24/12)? Quyết định G5/G6/G7 có trong phạm vi không | Thanh / nhóm | Chặn phạm vi, không chặn G1 |
| Q2 | Huy thật đã có code model ở đâu chưa (máy riêng, nhánh chưa push)? Tránh làm trùng | Thanh hỏi Huy | **Chặn** trước khi code |
| Q3 | Code để ở nhánh nào (`huy/model`? `thanh/model`?), có mở PR vào `main` không. Commit author KaneThanh, không có dòng Claude | Thanh | Chặn commit |
| Q4 | Đồng ý `fixed.py` **chép theo RTL hiện có** (không thiết kế lại scale FFT)? | Thanh + Khôi | Chặn G2 |
| Q5 | Định dạng gain trong `SET_CSI` (`I:i16, Q:i16`) có phải Q2.14 như I/Q trên dây? Dấu của `phase_inc` (f > 0 ↔ phase_inc > 0)? | Khôi + Thanh (frame_ctrl) | Chặn G5 |
| Q6 | Dùng `numpy.random.default_rng(seed).standard_normal` cho nhiễu? | Tùng (bridge) | Không chặn |
| Q7 | Định dạng `.hex` mục 6.4 có hợp với testbench của Khôi không? | Khôi | Chặn vector G2 |
| Q8 | `clip_tx` của model đếm theo chu kỳ RTL (R4) hay theo thành phần như `quantize`? | Khôi | Không chặn |
| Q9 | Môi trường Python chuẩn của nhóm (Windows của Tùng? phiên bản numpy?) và có được cài `pytest` lên máy không | Tùng / Thanh | Không chặn |
| Q10 | Word length CG (bảng 7.6) | Khôi | Chặn G5 RTL |
| Q11 | Ngưỡng chọn tap theo delay và ngưỡng `|C|` | Khôi + Huy (đo) | Chặn G6 |
| Q12 | Báo cáo/slide cuối kỳ làm bằng gì (Beamer, PowerPoint), ai trình bày | Nhóm | Không chặn |
| Q13 | Có commit vector P2 vào git không (vài chục KB) hay sinh lại khi cần | Nhóm | Không chặn |

## 13. Lịch đề xuất cho phần của Huy [SUY LUẬN, khớp G10 nhưng dời theo hiện trạng 12/12]

| Ngày | Việc | Đầu ra |
|---|---|---|
| 12/12 tối | G1 P0: `config`, `prbs`, `iq`, `otfs`, `channel` (identity, awgn), test G1 | pytest G1 P0 pass |
| 13/12 sáng | `fixed_tx`, `fft_row_fixed`, `make_vectors` P0; so Icarus với RTL | `tb/vectors/p0/*.hex` + manifest; báo Khôi, Thanh |
| 13/12 chiều | `fixed_rx`, vector RX identity/offset 5/awgn_20; G1 P2 | CP2 phía Huy xong |
| 14/12 | G5 float: operator, adjoint, dense, CG; chốt số vòng | `test_g5_detector.py` pass |
| 15/12 | G5 fixed CG cùng Khôi; (phương án 1: đóng băng) | bảng word length G5 |
| 16–18/12 | (phương án 2) G6 estimator float + fixed, ngưỡng | `test_g6_estimator.py` pass |
| 19–20/12 | Sweep, vector P2, đồ thị | CSV/đồ thị R0/R1/R2 |
| 21–23/12 | Báo cáo, slide, dry-run demo | bản nộp |

## 14. Kết quả reference trên nhánh huy

### G1–G3 và vector

- Python dùng profile P0/P2, FFT unitary theo trục Doppler, thứ tự lưới `m*N+k` và `{Q,I}` trên mỗi từ hex. Hai manifest trong `tb/vectors/` ghi số từ, quy tắc làm tròn và bộ đếm từng ca.
- Icarus Verilog chạy `tb_vectors_p0` với seed `0x12345678`. Kết quả khớp từng bit trên 144 từ TX và 128 từ lưới RX mỗi ca `identity_s0`, `identity_s5`, `awgn_20_s0`. Mỗi ca trả 0 lỗi trên 256 bit và 0 clipping. Testbench chạy lại TX trước mỗi RX vì `otfs_core` xóa bộ đếm khi mở frame TX mới.
- Đảo dấu I mẫu 6 (đếm từ 0) gây 4 lỗi. Mẫu dữ liệu đầu tiên có I = 5793, đảo dấu ở vị trí đó vẫn giữ nguyên quyết định bit với seed fixture.

### G5 detector float

Seed PRBS `0x12345678`, seed nhiễu 41, mỗi ca kiểm 256 bit. `static_two_tap` dùng offset 0, tắt training. `doppler_three_tap` dùng offset 8, bật training. Mỗi mục CG ghi số lỗi và số vòng thực hiện.

| Ca | SNR | Lỗi R0 | Lỗi dense | CG tối đa 4 | CG tối đa 8 | CG tối đa 16 |
|---|---:|---:|---:|---:|---:|---:|
| static_two_tap | Sạch | 0 | 0 | 0 / 4 | 0 / 7 | 0 / 7 |
| static_two_tap | 20 dB | 0 | 0 | 0 / 4 | 0 / 7 | 0 / 7 |
| doppler_three_tap | Sạch | 0 | 0 | 0 / 4 | 0 / 8 | 0 / 8 |
| doppler_three_tap | 20 dB | 0 | 0 | 0 / 4 | 0 / 8 | 0 / 8 |

Reference dùng `max_iters=4`, `tol=1e-3`, `λ=max(2*noise_var, 2^-16)`. Guard mẫu số float so `den` với `2^-30 * ||p||²` để ngưỡng tỷ lệ với độ lớn của residual. Kết quả một frame mỗi điểm chỉ xác nhận các fixture này.

### G6 đồng bộ và ước lượng

- Ngưỡng năng lượng timing và delay trong mô hình là `max(6*noise_floor, (4*2^-14)^2)`. Ngưỡng tương quan Doppler đề xuất là 15 lần ngưỡng năng lượng vì có 15 cặp xung kế tiếp. Ngưỡng này được dùng ở bản float và còn cần hiệu chỉnh khi triển khai fixed.
- `doppler_three_tap` sạch, offset 0/8/16, qua lượng tử Q2.14 cho đúng timing và delay [0, 1, 2]. Sai số Doppler lớn nhất 0,0241 Hz, sai số gain lớn nhất 2,66e-5. Dung sai kiểm fixture là 5 Hz và 1e-3.
- `fixed_training` sinh mẫu Q2.14. `fixed_sync` và `fixed_taps` xử lý số nguyên. `fixed_estimate` đổi thanh ghi đầu ra sang Hz và gain phức để so với float.

### Cấu hình tạm cho RTL G5/G6 ngày 14/12

| Khối | Quy ước của model |
|---|---|
| CSI | Mỗi tap gồm delay, phase_inc signed 32 bit theo vòng/2³², gain I và Q signed Q2.14. Bộ đếm thời gian Doppler bắt đầu tại đầu burst, loại offset transport. |
| NCO | Pha modulo 2³², làm tròn half-even về địa chỉ 14 bit. LUT sin 16.384 điểm W18 F16, cos dịch 1/4 vòng. |
| Kênh | IFFT và FFT W24 F18. Với delay ≤ CP, dịch vòng theo trục m từng cột. Tích gain và NCO làm tròn về F16, cộng các tích phức trước khi làm tròn về F18. Adjoint nhân liên hợp trước khi dịch ngược. |
| CG | Vector W32 F18, dot W80 F36, λ unsigned Q16.16, α và β unsigned Q8.24 chia half-even. Dừng khi rho × 10⁶ ≤ rho ban đầu. Cờ 4 nếu den raw < 65.536 (2⁻²⁰), bão hòa hoặc thương tràn. |
| Estimator | So năng lượng với ngưỡng bằng nhân chéo số nguyên. CORDIC vectoring 31 bước cho arg(C), chia 256 half-even. Khử pha bằng NCO, dịch phải 19 bit half-even cho gain Q2.14. |

Trong manifest P0/P2, mỗi mục `cg` chứa tap, timing, λ, số vòng, cờ, lỗi và vô hướng vòng đầu. File `cg_<case>_<mode>_{b,hp,q,x,r,p}.hex` lưu b ban đầu, Hp, q và x/r/p sau lần cập nhật đầu, mỗi dòng 64 bit {Q,I} theo m*N+k. `x_hat` và `bits` là kết quả cuối. R2 lấy tap từ training. Để đối chiếu RTL, dùng `rx_<case>.hex` làm đầu vào và `rx_grid_<case>.hex` sau FFT.

Trên tám ca sạch ở hai profile, sai số phức lớn nhất so với CG float 4 vòng trên cùng lưới RX là 1,77×10⁻⁴ (làm tròn lên), dưới dung sai tạm 0,002. Cả tám ca trả cờ 0, tổng 0 lỗi trên 41.728 bit. Sai số Doppler lớn nhất của estimator fixed là 0,0241 Hz, gain 2,73×10⁻⁵. Đây là kết quả Python. Việc xác nhận từng bit với RTL detector và estimator cần các khối DSP tương ứng.

### G7 sweep và log board

```powershell
python -m pytest -q
python -m model.make_vectors --profile p0 --out tb/vectors/p0
python -m model.make_vectors --profile p2 --out tb/vectors/p2
python -m model.sweep --profile p0 --cases awgn_20,static_two_tap,doppler_three_tap --snr 0:2:30 --frames 50 --out runs/huy_fixed_p0
```

Sweep fixed dùng cùng RX I/Q cho ba chế độ, training chung và offset luân phiên 0/8/16. 2.400 frame tạo 144 dòng kết quả. Ở 20 dB với doppler_three_tap, R0 ghi 5/12.800 lỗi bit, R1 ghi 0/12.800 và R2 ghi 7/8.704 với 16/50 frame thất bại. Các frame lỗi bị loại khi tính BER. Xem [CSV](../../../runs/huy_fixed_p0/ber.csv) và [đồ thị](../../../runs/huy_fixed_p0/ber.png).

CLI đọc log host qua `--board-runs`, mặc định quét `runs/`. Ưu tiên file `<frame_id>_rx.iq`. Với trace Questa, CLI dựng lại RX từ WRITE_RX sau khi kiểm CRC, phản hồi, ID, offset và COMMIT_RX. [Bảng đối chiếu](../../../runs/huy_fixed_p0/board_comparison.csv) khớp 11/11 frame mô phỏng Questa, gồm identity 0/2.560 và AWGN 20 dB 0/256. Nguồn đo board thực tế còn chờ log phần cứng.
