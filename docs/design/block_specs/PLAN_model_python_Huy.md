# Kế hoạch triển khai phần Huy (mô hình Python, fixed-point, vector) — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Có reference Python (float64 và fixed-point khớp bit RTL) cùng vector `.hex` cho P0/P2, để Khôi kiểm `otfs_core` từng bit, Thanh thay `tx_dump.hex`, Tùng so `fixed_rx` với board; sau đó là model detector (G5), estimator (G6) và sweep (G7).

**Architecture:** Gói `model/` thuần NumPy, mỗi file một trách nhiệm theo SPEC mục 9. `model/fixed.py` chỉ dùng số nguyên và chép đúng số học RTL hiện có (`fft_row_core.v`, `iq_quant.v`, `cp_remove.v`). `model/make_vectors.py` ghi `tb/vectors/<profile>/*.hex` + `manifest.json`. Một testbench Icarus riêng của Huy (`tb/tb_vectors_p0.v`) đối chiếu vector với RTL mà không sửa file của Khôi.

**Tech Stack:** Python ≥ 3.10, NumPy, pytest (đã có trong `host/requirements.txt`), Icarus Verilog `-g2001`.

**Spec:** `docs/design/block_specs/SPEC_model_python_Huy_v0.1.md` (đọc cùng `docs/design/OTFS_FPGA_SPEC_v0.3.md` mục 8–9 và `PLAN_OTFS_DE2_115.md` mục 3–4, 7.2).

## Global Constraints

- Nhánh `huy` tách từ `origin/main`; không push `main`. Commit author `KaneThanh <141145981+KaneThanh@users.noreply.github.com>`, **không** có `Co-Authored-By`, `Claude-Session` hay nhắc tới Claude.
- Không sửa `host/`, `model/channel.py`, `configs/channel_cases.json` (của Tùng) hay `rtl/`, testbench của Khôi/Thanh. Lệch hợp đồng thì ghi vào spec mục 12 và báo người sở hữu.
- `Xdd[m,k]`, `m` axis 0; địa chỉ `m*N+k`; burst `t = n*(M+LCP)+j`, CP trước. PRBS `0x80200003`, bit ra `s & 1`. QPSK `I = bI ? −0,5 : +0,5`. `iq16` Q2.14, `iq24` W24 F18. Làm tròn half-even, bão hòa, không wraparound.
- `model.config.Profile` có cùng trường `M, N, LCP, FS` với `host.bridge.Profile` để `apply_channel` nhận cả hai.
- Hex: một từ mỗi dòng, chữ thường, đủ chữ số, `{Q, I}`, đọc bằng `$readmemh`.
- Chạy mọi lệnh từ thư mục gốc repo. `python -m pytest -q` toàn repo phải vẫn pass (41 test cũ + test mới).

## Review Focus

- Seed 0 hoặc > 32 bit: `prbs_bits`/`fixed_tx` phải `ValueError`, không âm thầm sinh chuỗi 0 → Task 1.
- `fft_row_fixed` gặp đầu vào ở biên ±2²³: phải bão hòa và đếm, không tràn số Python vô hạn rồi ghi hex sai độ rộng → Task 3.
- `fixed_rx` với `timing` làm cửa sổ vượt cuối `rx_iq` (ví dụ timing 17 khi chỉ có 176 mẫu): `ValueError` → Task 4.
- Giá trị âm khi ghi hex (`-1` phải ra `ffffff`, không phải `-000001`) → Task 5.
- Chạy `make_vectors` hai lần cho cùng seed phải ra file giống hệt (manifest không chứa thời gian chạy) → Task 5.

---

### Task 1: Profile, PRBS, QPSK, lượng tử (G1 phần 1)

**Files:**
- Create: `configs/p0.json`, `configs/p2.json`, `model/__init__.py`, `model/config.py`, `model/prbs.py`, `model/iq.py`
- Test: `tests/test_g1_model.py`

**Interfaces:**
- Produces: `Profile(M, N, LCP, FS=2_000_000, profile_id=0)` (NamedTuple) với property `MN`, `LDATA`, và method `lburst(train=0)`, `lrx(train=0)`; `load_profile(name) -> Profile`; `prbs_bits(seed, nbits) -> uint8[nbits]`; `qpsk_map(bits) -> complex128[K]`; `qpsk_demap(sym) -> uint8[2K]`; `quantize(x) -> (int16[L,2], clip_count)`; `pack_iq(q) -> bytes`; `unpack_iq(b) -> int16[L,2]`.

- [ ] **Step 1: Viết test**

```python
def test_profile_sizes():
    p0, p2 = load_profile("p0"), load_profile("p2")
    assert (p0.MN, p0.LDATA, p0.lburst(), p0.lrx(), p0.lburst(1)) == (128, 144, 144, 176, 4240)
    assert (p2.MN, p2.LDATA, p2.lrx(), p2.lrx(1)) == (4096, 4608, 4640, 8736)
    assert p0.profile_id == 0 and p2.profile_id == 2
def test_prbs_matches_lfsr():  # LFSR viết lại trong test, 16 bit, seed 0x12345678
def test_prbs_rejects_bad_seed():  # seed 0 và 1<<32 -> ValueError
def test_qpsk_map_table():
    assert np.allclose(qpsk_map([0,0, 0,1, 1,1, 1,0]), [.5+.5j, .5-.5j, -.5-.5j, -.5+.5j])
def test_qpsk_demap_zero_is_bit0():  # qpsk_demap([0j]) == [0, 0]; round trip 256 bit ngẫu nhiên
def test_quantize_edges():
    q, c = quantize(np.array([2.0, -2.0, 0.5, 0.5*2**-14, 1.5*2**-14]) + 0j)
    assert q[:, 0].tolist() == [32767, -32768, 8192, 0, 2] and c == 1
def test_pack_iq_byte_order():
    assert pack_iq(np.array([[1, -2]], np.int16)) == bytes([1, 0, 0xFE, 0xFF])  # + round trip
```

- [ ] **Step 2:** `python -m pytest -q tests/test_g1_model.py` → FAIL (ImportError).
- [ ] **Step 3:** Hiện thực. `configs/p0.json` = `{"profile_id": 0, "M": 16, "N": 8, "LCP": 2, "FS": 2000000}`, p2 `{2, 128, 32, 16}`. `load_profile` đọc `configs/<name>.json`, tên lạ → `ValueError`. `quantize` dùng `np.rint`, `clip_count` đếm thành phần (`2.0` → 1 lần).
- [ ] **Step 4:** Chạy lại → PASS.
- [ ] **Step 5:** Commit `G1: profiles, PRBS, QPSK and iq16 helpers`.

### Task 2: OTFS float đầy đủ và rút gọn (G1 phần 2)

**Files:**
- Create: `model/otfs.py`
- Test: `tests/test_g1_model.py`

**Interfaces:**
- Consumes: Task 1; `model.channel.apply_channel(x, taps, snr_db, noise_seed, offset, prof)` (Tùng, có sẵn).
- Produces: `grid_from_symbols(sym, prof) -> complex[M,N]`; `tx_full(xdd, prof)`, `tx_reduced(xdd, prof) -> complex[LDATA]`; `rx_full(y, prof, start)`, `rx_reduced(y, prof, start) -> complex[M,N]`.

- [ ] **Step 1: Viết test**

```python
@pytest.mark.parametrize("name", ["p0", "p2"])
@pytest.mark.parametrize("kind", ["impulse", "tone", "random"])
def test_full_equals_reduced(name, kind):  # TX và RX: norm(full-reduced)/norm(full) <= 1e-10
@pytest.mark.parametrize("name", ["p0", "p2"])
@pytest.mark.parametrize("offset", [0, 5])
def test_identity_loopback(name, offset):
    # bits = prbs_bits(0x12345678, 2*MN); x = tx_reduced(grid_from_symbols(qpsk_map(bits)))
    # rx, var, clip = apply_channel(x, [(0, 0, 1)], None, 41, offset, prof)
    # assert rx.shape == (prof.lrx(), 2) and len(x) == prof.LDATA
    # assert np.array_equal(qpsk_demap(rx_reduced(rx[:,0]/2**14 + 1j*rx[:,1]/2**14, prof, offset).ravel()), bits)
def test_cp_is_copy_of_tail():  # p0: x[n*18 + j] == x[n*18 + 16 + j] với j < 2
def test_rx_rejects_short_window():  # rx_reduced(np.zeros(150), p0, 10) -> ValueError
```

- [ ] **Step 2:** Chạy → FAIL.
- [ ] **Step 3:** Hiện thực theo PLAN 4.1 (`numpy.fft`, `norm="ortho"`). Serialize: `x_cp = np.vstack([x_dt[M-LCP:], x_dt])` rồi `x_cp.T.ravel()`. RX: lấy `y[start:start+LDATA].reshape(N, M+LCP)[:, LCP:].T`.
- [ ] **Step 4:** Chạy → PASS.
- [ ] **Step 5:** Commit `G1: full and reduced OTFS transforms`.

### Task 3: `fft_row_fixed` và `fixed_tx` (G2)

**Files:**
- Create: `model/fixed.py`
- Test: `tests/test_g2_fixed.py`

**Interfaces:**
- Consumes: Task 1, 2.
- Produces: `rs(v, sh) -> (int, bool)`; `fft_row_fixed(row, inverse) -> (int64[N,2], sat_count)` với `row` là `int[N,2]` (cột I, Q, giá trị iq24); `fixed_tx(seed, prof) -> dict` khóa `bits (uint8[2MN])`, `grid_dd (int64[M,N,2])`, `grid_dt (int64[M,N,2])`, `tx_iq16 (int16[LDATA,2])`, `clip_tx (int)`.

Số học (chép từ chú thích `rtl/common/fft_row_core.v`, xem spec mục 7.4): nạp `bitrev`; nếu `log2 N` lẻ nhân `46341` rồi `rs(·,16)`; tầng `s`: `k = pos << (4−s)`, bảng `qcos = [65536, 64277, 60547, 54491, 46341, 36410, 25080, 12785, 0]`, `W = (cos_k, ∓sin_k)` (− cho FFT), `t = rs(tích phức, 16)` làm tròn trên cả tổng, `a',b' = rs(a±t, 1 nếu s < L//2 else 0)`. `iq_quant`: `r = x >> 4`, cộng 1 nếu `x&8` và (`x&7` hoặc `x&16`), kẹp 16 bit. `clip_tx` = số butterfly/từ scale có bão hòa trong TX + số mẫu bị kẹp ở `iq_quant`.

- [ ] **Step 1: Viết test**

```python
def test_rs_half_even():
    assert rs(3, 1) == (2, False) and rs(5, 1) == (2, False) and rs(-3, 1) == (-2, False)
    assert rs(1 << 30, 0) == ((1 << 23) - 1, True) and rs(-(1 << 30), 0) == (-(1 << 23), True)
def test_fft_impulse_and_dc():  # N=8: impulse 131072 -> mọi bin ≈ 131072/sqrt(8) (±2 LSB); DC -> chỉ bin 0 khác 0 (±2 LSB)
def test_fft_matches_float():  # random N=8 và N=32, FFT và IFFT: |fixed - numpy ortho| <= 32 LSB iq24
def test_fft_saturation_counted():  # hàng toàn (2**23-1, 2**23-1) -> sat_count > 0, mọi giá trị trong [-2**23, 2**23-1]
def test_fixed_tx_bits():  # fixed_tx(0x12345678, p0)["bits"] == prbs_bits(0x12345678, 256)
def test_fixed_tx_close_to_float():
    # max|tx_iq16/2**14 - tx_reduced(grid_from_symbols(qpsk_map(bits)))| <= 4 * 2**-14, ca p0 và p2
def test_fixed_tx_no_clip():  # clip_tx == 0 với seed 0x12345678, p0 và p2
def test_fixed_tx_rejects_seed0():  # ValueError
```

- [ ] **Step 2:** `python -m pytest -q tests/test_g2_fixed.py` → FAIL.
- [ ] **Step 3:** Hiện thực bằng `int` Python (không float) trong `fft_row_fixed`; `fixed_tx` ghép mapper ±131072 → `fft_row_fixed(inverse=1)` từng hàng → `cp_insert` → `iq_quant`.
- [ ] **Step 4:** Chạy → PASS.
- [ ] **Step 5:** Commit `G2: fixed-point FFT and fixed_tx matching RTL arithmetic`.

### Task 4: `fixed_rx` (G3)

**Files:**
- Modify: `model/fixed.py`
- Test: `tests/test_g2_fixed.py`

**Interfaces:**
- Produces: `fixed_rx(rx_iq, prof, timing, ref_bits=None, train=0) -> dict` khóa `grid_rx (int64[M,N,2])`, `grid_dd (int64[M,N,2])`, `bits (uint8[2MN])`, `bits_checked`, `bit_errors`, `clip_rx`. `bits_checked = bit_errors = 0` khi `ref_bits is None`.

- [ ] **Step 1: Viết test**

```python
@pytest.mark.parametrize("timing", [0, 5, 16])
def test_fixed_rx_identity(timing):  # cửa sổ 176 mẫu: zeros, đặt tx_iq16 ở vị trí timing -> (256, 0), clip_rx == 0
def test_fixed_rx_counts_errors():  # đảo dấu I của mẫu dữ liệu đầu tiên -> bit_errors > 0, bits_checked == 256
def test_fixed_rx_widening():  # grid_rx == rx_iq * 16 tại đúng vị trí (m, n)
def test_fixed_rx_rejects_window():  # timing 33 trên cửa sổ 176 -> ValueError
def test_fixed_rx_awgn_matches_float_decisions():
    # apply_channel(..., [(0,0,1)], 20, 41, 0, p0) rồi so bits của fixed_rx với qpsk_demap(rx_reduced) : khác nhau <= 2 bit
```

- [ ] **Step 2:** Chạy → FAIL.
- [ ] **Step 3:** Hiện thực theo spec 7.4 RX: `data_start = timing + 4096*train`, `cp_remove` (`<< 4`), `fft_row_fixed(inverse=0)`, demap theo dấu.
- [ ] **Step 4:** Chạy → PASS.
- [ ] **Step 5:** Commit `G3: fixed_rx`.

### Task 5: `make_vectors` và vector P0/P2

**Files:**
- Create: `model/make_vectors.py`, `tb/vectors/p0/*`, `tb/vectors/p2/*`
- Test: `tests/test_g2_fixed.py`

**Interfaces:**
- Consumes: Task 1–4, `apply_channel`, `configs/channel_cases.json`.
- Produces: CLI `python -m model.make_vectors --profile p0 --out tb/vectors/p0 [--seed 0x12345678]`; hàm `write_hex(path, words, digits)`; file: `tx_bits.hex` (1 chữ số `{bQ,bI}`), `grid_dd.hex`, `grid_dt.hex` (12 chữ số), `tx_iq.hex` (8 chữ số), `fft_in.hex`/`fft_out.hex`/`ifft_out.hex` (impulse, DC, tone, random: 4 hàng × N), `rx_identity_s0.hex`, `rx_identity_s5.hex`, `rx_awgn_20_s0.hex` (8 chữ số, `LRX` dòng), `rx_grid_<case>.hex`, `rx_bits_<case>.hex`, `manifest.json` (profile, seed, ordering, stage format, quy tắc FFT, `expected` gồm `bits_checked`, `bit_errors`, `clip_tx`, `clip_rx` cho từng ca RX, numpy version).

- [ ] **Step 1: Viết test**

```python
def test_write_hex_negative(tmp_path):  # write_hex(p, [(-1, 1)], 12) -> "000001ffffff\n" (Q ở 6 chữ số cao)
def test_make_vectors_deterministic(tmp_path):  # chạy main(["--profile","p0","--out",d]) hai lần: mọi file byte-identical
def test_manifest_and_counts(tmp_path):  # tx_iq.hex 144 dòng, rx_identity_s0.hex 176 dòng; manifest expected identity == (256, 0)
```

- [ ] **Step 2:** Chạy → FAIL.
- [ ] **Step 3:** Hiện thực; hex Q ở nửa cao: `((q & mask) << w) | (i & mask)`. Manifest không chứa thời gian chạy.
- [ ] **Step 4:** Chạy → PASS. Sinh `tb/vectors/p0` và `tb/vectors/p2`.
- [ ] **Step 5:** Commit `Vectors: make_vectors CLI and P0/P2 vectors`.

### Task 6: Đối chiếu bit với RTL bằng Icarus

**Files:**
- Create: `tb/tb_vectors_p0.v`

**Interfaces:**
- Consumes: `tb/vectors/p0/{tx_iq,rx_identity_s0,rx_identity_s5,rx_awgn_20_s0}.hex`, `manifest.json` (giá trị kỳ vọng chép vào testbench); `otfs_core` port SPEC 8.5 (như `tb/tb_otfs_core.v`).

- [ ] **Step 1:** Viết testbench: `tx_start` seed `0x12345678`, đọc 144 từ qua `txr_*` (trễ 1 chu kỳ), so **bằng nhau từng bit** với `tx_iq.hex`; với mỗi ca RX nạp `rx_*.hex` qua `rxw_*`, `rx_start` mode 0, timing tương ứng, so `(bits_checked, bit_errors)` với manifest. In `PASS tb_vectors_p0`, `$stop` khi sai.
- [ ] **Step 2:** `iverilog -g2001 -o build/tbv tb/tb_vectors_p0.v rtl/common/*.v rtl/tx/*.v rtl/rx/*.v && vvp -N build/tbv` → `PASS tb_vectors_p0`. Nếu lệch: sửa `model/fixed.py` theo RTL (không sửa RTL); nếu nghi RTL sai thì ghi vào spec mục 12 và báo Khôi.
- [ ] **Step 3:** Commit `Cross-check fixed vectors against otfs_core in Icarus`.

### Task 7: Detector float (G5)

**Files:**
- Create: `model/detector.py`
- Test: `tests/test_g5_detector.py`

**Interfaces:**
- Produces: `channel_op(x_dd, taps, prof, data_start=0) -> complex[M,N]` (H), `channel_adj(y_dd, taps, prof, data_start=0)` (Hᴴ), `detect_dense(ydd, taps, lam, prof, data_start=0)`, `detect_cg(ydd, taps, lam, iters, prof, data_start=0, tol=1e-3) -> (x_hat, iters_used, flags)`. `taps` là `(delay, hz, gain)`. Bit cờ `CG_FAIL = 4`.

- [ ] **Step 1: Viết test**: adjoint `|<Hu,v> − <u,Hᴴv>| ≤ 1e-9·‖u‖‖v‖` cho `static_two_tap` và `doppler_three_tap` (data_start 0 và 4096); `channel_op` khớp `rx_reduced(apply_channel(tx_reduced(x)))` không nhiễu, không lượng tử (so trên float, ≤ 1e-9); CG 64 vòng khớp dense P0 ≤ 1e-6; `ydd = 0` → `x = 0, iters 0, flags 0`; `λ = 0` với `taps` toàn gain 0 → `flags & 4`; `static_two_tap` không nhiễu: `qpsk_demap(detect_cg(...,8))` == bits phát.
- [ ] **Step 2–4:** FAIL → hiện thực theo PLAN 4.4 → PASS.
- [ ] **Step 5:** Chạy bảng 4/8/16 vòng × {`static_two_tap`, `doppler_three_tap`} × {không nhiễu, 20 dB}, ghi BER vào spec mục 14 (đề xuất `max_iters`, `tol`). Commit `G5: float LMMSE-CG detector`.

### Task 8: Detector fixed (G5, thông số tạm theo spec mục 14)

**Files:** Modify `model/fixed.py`; Test `tests/test_g5_detector.py`.

- [x] **Step 1:** Dùng bảng tạm tại spec mục 14 theo quyết định ngày 14/12. Khôi đối chiếu khi triển khai RTL.
- [x] **Step 2:** `fixed_cg(grid_dd, taps_q, lambda_q16, max_iters, prof, data_start) -> dict` (`x_hat`, `iters`, `flags`, vector vòng 1). Test: sai số so với `detect_cg` ≤ dung sai đã chốt; `b=0 → x=0`.
- [x] **Step 3:** Thêm vector G5 vào `make_vectors`. Commit.

### Task 9: Estimator (G6)

**Files:** Create `model/estimator.py`; Modify `model/fixed.py`; Test `tests/test_g6_estimator.py`.

**Interfaces:** `training(prof) -> complex[4096]` (16 xung 0,5 tại `r*256`); `sync(y, prof) -> (offset | None, flags)`; `estimate(y, offset, prof) -> (taps, flags)`. Bit cờ `SYNC_FAIL=1`, `CSI_FAIL=2`, `TAP_TRUNCATED=8`.

- [x] **Step 1:** Test: `doppler_three_tap` không nhiễu, offset 0/8/16 → đúng offset, delay `[0,1,2]`, Doppler sai ≤ 5 Hz, gain sai ≤ 1e-3 (float); training toàn 0 → `SYNC_FAIL`; đỉnh ở offset 17 → `SYNC_FAIL`.
- [x] **Step 2–4:** FAIL → hiện thực PLAN 4.3 → PASS. Đo và ghi ngưỡng `|C|`, dung sai fixed vào spec 14.
- [x] **Step 5:** Commit `G6: training sync and channel estimator model`.

### Task 10: Sweep và đồ thị (G7)

**Files:** Create `model/sweep.py`.

- [x] CLI `python -m model.sweep --profile p0 --cases awgn_20,static_two_tap,doppler_three_tap --snr 0:2:30 --frames 50 --out runs/<id>_sweep` ghi `ber.csv` (R0/R1/R2), seed từng frame; đồ thị bằng `matplotlib` nếu có. Hỗ trợ log host và trace Questa. Xem kết quả mô phỏng tại spec mục 14. Commit.

## Thứ tự và mốc

Task 1–6 là P0 (cần cho G2/G3/G4, làm ngay). Task 7 trước 15/12. Task 8–10 theo deadline nhóm (17/12 hay 24/12, spec Q1).

## Trạng thái triển khai trên huy

| Task | Đầu ra đã kiểm chứng |
|---|---|
| 1–2 | Profile P0/P2, xử lý I/Q, OTFS float full/reduced, identity loopback và kiểm thử Python. |
| 3–5 | FFT và TX/RX fixed-point, vector và manifest P0/P2. Kiểm sinh vector hai lượt và so từng byte. |
| 6 | Icarus so TX và lưới RX P0 với model. Mỗi ca là một frame TX/RX riêng để bộ đếm khớp vòng đời của lõi. |
| 7 | Toán tử, adjoint, dense/CG float và bảng đo 4/8/16 vòng tại spec Huy mục 14. |
| 8 | CG fixed W32 F18, thương Q8.24, vector vòng đầu và kết quả R1/R2 cho P0/P2. |
| 9 | Training, đồng bộ và estimator float/fixed, kiểm trên I/Q Q2.14. Kết quả sai số tại spec Huy mục 14. |
| 10 | Sweep fixed 2.400 frame, CSV, đồ thị, replay 11 frame Questa. Đo board cần log phần cứng. |
