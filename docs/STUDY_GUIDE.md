# OTFS trên DE2-115: hướng dẫn học theo từng module

Tài liệu này bám theo báo cáo môn học ([main.pdf](reports/latex/main.pdf), 72 trang) nhưng đổi thứ tự. Báo cáo trình bày "toàn bộ phương pháp, rồi toàn bộ phần cứng, rồi kết quả". Ở đây mỗi chủ đề được học trọn một lượt: **ý tưởng (báo cáo chương 2) → Python → Verilog (báo cáo chương 3) → testbench → câu hỏi**. Mục của báo cáo được ghi là **R§x.y**.

**Khi các tài liệu mâu thuẫn nhau**, hãy tin RTL và `model/fixed.py` trước, rồi đến báo cáo, rồi [đặc tả](design/OTFS_FPGA_SPEC_v0.3.md), cuối cùng mới đến `docs/guide/`. Những chỗ đã lỗi thời:

| Ở đâu | Tài liệu viết | Code thực tế |
|---|---|---|
| [guide 07](guide/07_rx_datapath.md) | Có module `chan_adjoint` | Là `chan_apply` với `adj = 1` |
| guide 07 | Bộ phát hiện chạy giữa FFT thu và demapper | Nó chạy **trước** FFT thu (`R_CP → R_SOLVE → R_XFORM`) |
| guide 07 | Bộ tích lũy tới 80 bit | `complex_mac` là 64 bit |
| [LEARNING_ROADMAP](LEARNING_ROADMAP.md) | USRP N210, `fft_engine_wrap.v`, `bit_error_counter` | Không có phần vô tuyến. Các module đó không tồn tại. Danh sách video vẫn hữu ích để học lý thuyết |

## 0. Chuẩn bị và bản đồ hệ thống

### 0.1 Công cụ

Python 3 có NumPy và Icarus Verilog là đủ cho mọi thứ trong tài liệu này. Không cần bo, Questa hay Quartus. Chạy các test Python:

```bash
python3 -m venv .venv && .venv/bin/pip install -r host/requirements.txt && .venv/bin/python -m pytest -q
```

Chạy một testbench (từ thư mục gốc của repo; đổi tên ở hai chỗ):

```bash
iverilog -g2001 -I tb -s tb_cp_insert -o /tmp/t.vvp tb/tb_cp_insert.v rtl/*/*.v && vvp -N /tmp/t.vvp
```

Chỉ in dòng `$finish`, hoặc có dòng `PASS`, nghĩa là đạt. `FAIL` kèm `$stop` là không đạt. Ngoại lệ là `tb_frame_ctrl_g5`: nó dùng `tb/stubs/otfs_core_tapstub.v` thay cho lõi thật (xem dòng đầu của file).

Muốn xem dạng sóng, thêm một module top thứ hai rồi mở file bằng GTKWave hoặc Surfer:

```bash
printf 'module dump; initial begin $dumpfile("/tmp/w.vcd"); $dumpvars(0, tb_cp_insert); end endmodule\n' > /tmp/dump.v
```

```bash
iverilog -g2001 -I tb -s tb_cp_insert -s dump -o /tmp/t.vvp tb/tb_cp_insert.v /tmp/dump.v rtl/*/*.v && vvp -N /tmp/t.vvp
```

### 0.2 Toàn bộ hệ thống trong một hình

![Tổng quan hệ thống: PC, đường UART và điều khiển, chuỗi phát và chuỗi thu OTFS](diagrams/study_system.png)

Ba chế độ thu: **R0** không bù kênh, **R1** bù bằng kênh thật do PC gửi xuống, **R2** FPGA tự đo kênh từ các xung training.

### 0.3 Các con số cần thuộc

| | Cấu hình nhỏ (P0) | Cấu hình lớn (P2) |
|---|---|---|
| M (hàng trễ) × N (cột Doppler) | 16 × 8 | 128 × 32 |
| Cyclic prefix LCP | 2 | 16 |
| Số mẫu dữ liệu N·(M+LCP) | 144 | 4.608 |
| Số bit mỗi frame 2·M·N | 256 | 8.192 |
| Số mẫu training (nếu dùng) | 4.096 | 4.096 |
| Cửa sổ RX | burst + 32 | burst + 32 |

Tốc độ lấy mẫu 2 MS/s (con số của mô hình: nó quyết định "trễ 1 mẫu" và "Doppler 500 Hz" có nghĩa là gì). Clock FPGA 50 MHz.

**Profile P0 / P2 là gì?** "Profile" là tên một bộ kích thước (M, N, LCP). **P0** là cấu hình nhỏ để làm cho đúng trước (đủ nhỏ để tính tay, so với bộ giải ma trận đầy đủ `detect_dense`, mô phỏng nhanh). **P2** là cấu hình lớn (4.096 ký hiệu, cùng số ô lưới với bài báo của Isik và cộng sự) để chứng tỏ cùng một thiết kế mở rộng được, chỉ đổi tham số. Trong code chỉ có `p0` và `p2`, không có `p1`. Báo cáo không dùng tên P0/P2 mà gọi là "small configuration" và "large configuration", nên khi bảo vệ cũng nên gọi như vậy. P2 đã qua Quartus nhưng theo ghi chú ngày 14/12 còn chờ log trên bo.

**Cửa sổ RX là gì?** Là đoạn mẫu I/Q mà PC gửi xuống và FPGA lưu trong `rx_ram` cho một frame. Nó dài hơn burst đã phát 32 mẫu, vì tín hiệu đến bộ thu bị muộn đi:

```text
rx_ram:  |<- offset (0..16) ->|<------------ burst ------------>|<- phần còn lại ->|
                              |<- đuôi vọng trễ d ≤ LCP ≤ 16 ->|
         tổng độ dài = burst + 32
```

32 = offset lớn nhất (16) + trễ lớn nhất (LCP của cấu hình lớn là 16), nên frame không bao giờ bị cụt đuôi. Ở cấu hình nhỏ: không training là 144 + 32 = **176 mẫu** (704 byte), có training là 4.240 + 32 = **4.272 mẫu**. Bộ thu chỉ xử lý phần dữ liệu bắt đầu tại `data_start = offset` (cộng 4.096 nếu có training); các mẫu thừa bị bỏ qua. `BEGIN_RX` bị từ chối nếu số mẫu khác `tx_len + 32`. Xem [channel.py](../model/channel.py) và [cp_remove.v](../rtl/rx/cp_remove.v).

### 0.4 Lộ trình đề xuất

| Chặng | Chủ đề | Báo cáo | Thời lượng ước chừng |
|---|---|---|---|
| 1 | Chuỗi tín hiệu bằng Python | R§1.2, 2.2, 2.4 | 1 buổi tối |
| 2 | Kênh, bộ phát hiện, bộ ước lượng bằng Python | R§2.5–2.7 | 1–2 buổi |
| 3 | Định dạng số và đúng từng bit | R§1.4.2 | 1 buổi |
| 4 | Phần cứng phát (TX) | R§3.4 | 1–2 buổi |
| 5 | Phần cứng thu (RX), R0 và bộ điều khiển lõi | R§3.4 | 1 buổi |
| 6 | Đường UART và điều khiển frame | R§2.3, 3.3 | 2 buổi |
| 7 | Mức bo mạch | R§3.2 | 1 buổi |
| 8 | Phần cứng đồng bộ và ước lượng kênh | R§3.5 | 1–2 buổi |
| 9 | Phần cứng bộ phát hiện | R§3.6 | 2 buổi |
| 10 | Phần mềm PC và kiểm chứng | R§2.7, 4.2 | 1 buổi |
| 11 | Kết quả, hạn chế, câu hỏi bảo vệ | R§4.3–4.7 | 1 buổi |

Thời lượng chỉ là phỏng đoán, hãy điều chỉnh theo nền tảng của bạn. Nếu gấp: học chặng 1, 2, 5, 11, rồi đến các module bạn phải trình bày.

---

## Chặng 1. Chuỗi tín hiệu bằng Python

**Mục tiêu:** giải thích được lưới delay-Doppler là gì và vì sao chỉ một phép IFFT theo hàng là đủ làm toàn bộ bộ phát.

Đọc theo thứ tự: [config.py](../model/config.py) → [prbs.py](../model/prbs.py) → [iq.py](../model/iq.py) → [otfs.py](../model/otfs.py).

| File | Cần nắm gì |
|---|---|
| `config.py` | `Profile(M, N, LCP, FS)`; `LDATA = N*(M+LCP)`; `lburst(train)`; `lrx(train) = lburst + 32` |
| `prbs.py` | LFSR 32 bit, mặt nạ đa thức `0x80200003`, đầu ra là bit thấp nhất. Seed 0 làm thanh ghi đứng yên nên bị từ chối |
| `iq.py` | QPSK: bit 0 → +0,5, bit 1 → −0,5; bit đầu của cặp là I. `quantize` tạo int16 Q2.14 và đếm số mẫu bị cắt |
| `otfs.py` | `tx_full`/`rx_full` là chuỗi theo sách; `tx_reduced`/`rx_reduced` là cái phần cứng thực hiện |

**Bên trong `config.py`** (46 dòng, mọi công cụ Python dùng chung):

| Thành phần | Ý nghĩa |
|---|---|
| `TRAIN_LENGTH = 4096`, `RX_PADDING = 32` | độ dài training và số mẫu dư của cửa sổ RX |
| `Profile(M, N, LCP, FS, profile_id)` | kích thước một cấu hình; `FS` mặc định 2 MS/s |
| `.MN`, `.LDATA` | số ký hiệu `M*N`; số mẫu dữ liệu `N*(M+LCP)` |
| `.lburst(train)`, `.lrx(train)` | độ dài burst phát; burst + 32 |
| `load_profile("p0" hoặc "p2")` | đọc `configs/p0.json` hoặc `p2.json`; tên khác thì báo lỗi |
| `load_channel_cases()`, `case_taps(case)` | đọc các ca kênh; đổi mỗi tap `[trễ, Hz, I, Q]` thành `(trễ, Hz, I + jQ)` |

**`train` là gì?** Một cờ 0/1: frame này có kèm 4.096 mẫu training ở đầu hay không (giá trị khác thì báo lỗi). `lburst(train) = LDATA + 4096*train`, `lrx(train) = lburst(train) + 32`. Ở cấu hình nhỏ: `train=0` → 144 và 176; `train=1` → 4.240 và 4.272. Training dùng để FPGA tự đồng bộ và tự đo kênh, nên R2 bắt buộc phải có; R0 và R1 không cần. Trong phần cứng cờ này là `tx_train`/`rx_train`.

Đổi số trong `configs/*.json` **không** đổi phần cứng: RTL chọn kích thước bằng `PROFILE_ID` trong `de2_115_top.v`, còn `host/bridge.py` có bảng `PROFILES` riêng. Muốn đổi cấu hình phải sửa đồng bộ cả ba chỗ.

**Bên trong `prbs.py`** (một hàm, `prbs_bits(seed, nbits)`): sinh dãy bit "giả ngẫu nhiên": trông ngẫu nhiên nhưng cùng seed luôn ra cùng dãy. Mỗi bit làm ba việc:

```python
bit = state & 1                                        # lấy bit thấp nhất làm đầu ra
state = (state >> 1) ^ (0x80200003 if bit else 0)      # dịch phải; nếu bit là 1 thì XOR với mặt nạ
```

Đây là LFSR 32 bit kiểu Galois. Seed phải trong khoảng 1..2³²−1; seed 0 bị từ chối vì trạng thái 0 sẽ sinh toàn bit 0 mãi mãi. Mỗi frame cần `2*MN` bit (256 ở P0); hai bit liên tiếp thành một ký hiệu QPSK (bit đầu là I). Nhờ tính lặp lại, PC tính được đúng dãy bit mà FPGA đã phát chỉ từ seed. Trong phần cứng, [prbs32.v](../rtl/tx/prbs32.v) tiến hai bước mỗi chu kỳ để ra một cặp bit.

**Bên trong `iq.py`** (đổi qua lại giữa bit, ký hiệu phức, số nguyên 16 bit và byte):

| Hàm | Việc làm |
|---|---|
| `qpsk_map(bits)` | mỗi cặp bit → một số phức; bit 0 → +0,5, bit 1 → −0,5; bit đầu là I, bit sau là Q |
| `qpsk_demap(sym)` | ngược lại, chỉ xét dấu: phần âm → bit 1 |
| `quantize(x)` | số phức float → int16 Q2.14 (nhân 16384, làm tròn nửa về chẵn, bão hòa); trả về mảng `(L, 2)` và số **thành phần** bị cắt |
| `pack_iq` / `unpack_iq` | mảng int16 ↔ byte little-endian, mỗi mẫu 4 byte: I rồi Q |
| `iq_to_complex(q)` | int16 → số phức (chia 16384) |

Ví dụ: cặp bit `0 1` → `+0,5 − 0,5j` → I = 8192, Q = −8192 → byte `00 20 00 e0`. Q2.14 biểu diễn được từ −2 đến gần +2. `IQ16_SCALE = 1 << 14 = 16384`.

**Ý tưởng cốt lõi.** Bộ phát OTFS theo sách làm ISFFT (IFFT theo trục Doppler, FFT theo trục delay) rồi IFFT kiểu OFDM theo trục delay. Với xung chữ nhật, FFT và IFFT theo trục delay triệt tiêu nhau. Chỉ còn `M` phép IFFT độ dài `N`, mỗi hàng một phép. Bộ thu là `M` phép FFT, mỗi hàng một phép (R§2.4).

**Bố cục bạn phải vẽ được.** Địa chỉ trong lưới là `m*N + k` (theo hàng). Mỗi **cột** của lưới trở thành một khối thời gian. Trước mỗi khối chèn bản sao `LCP` mẫu cuối của chính khối đó. Vậy chỉ số trong burst là `n*(M+LCP) + j`, với `j < LCP` là phần prefix.

**Bài tập 1: xem lưới biến thành mẫu.**

```bash
python3 - <<'EOF'
import numpy as np
from model.config import load_profile
from model.prbs import prbs_bits
from model.iq import qpsk_map
from model.otfs import grid_from_symbols, tx_full, tx_reduced, rx_reduced
p = load_profile("p0")
bits = prbs_bits(0x12345678, 2*p.MN)
print(bits[:8], qpsk_map(bits[:8]))
x = grid_from_symbols(qpsk_map(bits), p)
print("full vs reduced:", np.abs(tx_full(x, p) - tx_reduced(x, p)).max())
print("loopback:", np.abs(rx_reduced(tx_reduced(x, p), p, 0) - x).max())
EOF
```

Kết quả mong đợi: các bit đầu là `0 0 0 1 0 0 1 1`, và cả hai sai lệch cỡ `1e-16`.

**Tự kiểm tra**

1. Vì sao frame 128 ký hiệu lại tạo ra 144 mẫu?
2. Nếu tuần tự hóa theo hàng thay vì theo cột thì cyclic prefix bảo vệ được gì?
3. Vì sao FFT phải "unitary" (nhân 1/√N ở cả hai chiều)?

<details><summary>Đáp án</summary>

1. Có 8 khối, mỗi khối 16 mẫu cộng 2 mẫu prefix.
2. Chẳng bảo vệ được gì hữu ích: trễ không còn quay vòng trong một cột, nên tính chất dịch vòng trong mô hình kênh bị phá vỡ.
3. Năng lượng được bảo toàn ở cả hai chiều, nên dải số fixed-point dễ dự đoán và nghiệm bình phương tối thiểu của bộ phát hiện giống nhau dù tính trước hay sau FFT.

</details>

---

## Chặng 2. Kênh, bộ phát hiện và bộ ước lượng bằng Python

### 2.1 Kênh: [channel.py](../model/channel.py) (R§2.7.1)

Với mỗi đường truyền `(trễ d, Doppler f, hệ số phức g)`:

```text
y[offset + d + n] += g · x[n] · exp(j·2π·f·(n + d)/Fs)
```

sau đó cộng nhiễu trắng theo SNR yêu cầu, rồi làm tròn về int16. Năm ca thử nằm trong [channel_cases.json](../configs/channel_cases.json): `identity`, `awgn_20`, `static_two_tap`, `doppler_three_tap`, `doppler_four_tap_p2`.

**Bài tập 2: trễ và Doppler làm gì với một ký hiệu.**

```bash
python3 - <<'EOF'
import numpy as np
from model.config import load_profile
from model.detector import channel_op
for name in ("p0", "p2"):
    p = load_profile(name)
    x = np.zeros((p.M, p.N), complex); x[3, 2] = 1
    for tap in ((1, 0, 1), (0, 1000, 1)):
        y = np.abs(channel_op(x, [tap], p))
        print(name, "(delay, Hz, gain) =", tap, "peak", tuple(map(int, np.unravel_index(y.argmax(), y.shape))), round(float(y.max()), 3))
EOF
```

Trễ 1 mẫu đẩy ký hiệu từ hàng 3 sang hàng 4. Doppler 1.000 Hz gần như không làm nó dịch trong lưới nhỏ (đỉnh đứng yên, cao 0,992) nhưng đẩy khoảng 2 cột trong lưới lớn.

**Vì sao (rất có thể bị hỏi khi bảo vệ).** Một cột Doppler rộng `Fs / (N·(M+LCP))`: khoảng **13,9 kHz** với lưới nhỏ và **434 Hz** với lưới lớn. Doppler thử nghiệm (500–1.000 Hz) chỉ bằng một phần nhỏ của một cột ở cấu hình nhỏ, nên chủ yếu nó chỉ làm xoay pha. Đó là lý do R0 thường không sai bit nào trên kênh sạch, và lợi ích của bù kênh chỉ lộ ra khi có nhiễu hoặc ở lưới lớn (R§4.4).

### 2.2 Bộ phát hiện: [detector.py](../model/detector.py) (R§2.6)

Đọc `channel_op` (H), `channel_adj` (Hᴴ), `detect_dense` (chỉ lưới nhỏ, là chuẩn đối chiếu) và `detect_cg` (cái phần cứng làm).

Nó giải `(HᴴH + λI)·x = Hᴴy` bằng phương pháp gradient liên hợp (CG) mà không bao giờ dựng ma trận H (cỡ 4.096×4.096 ở cấu hình lớn). `λ` là phương sai nhiễu chia cho năng lượng ký hiệu 0,5, tức `λ = 2σ²`; PC gửi `round(λ·65536)`, tối thiểu là 1.

### 2.3 Bộ ước lượng: [estimator.py](../model/estimator.py) (R§2.5)

Training gồm 16 xung biên độ 0,5, cách nhau 256 mẫu. Gọi `E(d)` là năng lượng tại vị trí `d` cộng qua 16 xung, `W` là tổng tương tự trên các vị trí 64..95 (chỉ có nhiễu):

| Câu hỏi | Quy tắc | Cờ lỗi |
|---|---|---|
| Frame bắt đầu ở đâu | `d` đầu tiên trong 0..16 thỏa `16·E(d) > 3·W` | `SYNC_FAIL` |
| Trễ của các đường | mọi `d` trong 0..LCP qua được phép thử đó, lấy 4 đường mạnh nhất | `CSI_FAIL` (không có), `TAP_TRUNCATED` (>4) |
| Doppler | góc của `Σ conj(z_k)·z_(k+1)` = độ quay pha sau mỗi 256 mẫu | `CSI_FAIL` nếu tổng quá yếu |
| Hệ số (gain) | khử quay pha 16 xung, lấy trung bình, chia 0,5 | `CSI_FAIL` nếu không vừa 16 bit |

Dải Doppler đo được không nhập nhằng là `±Fs/(2·256) = ±3.906 Hz`.

**Bài tập 3: chạy cả ba chế độ và thấy điểm yếu của R2.**

```bash
python3 - <<'EOF'
import numpy as np
from model.config import load_profile, load_channel_cases, case_taps
from model.iq import iq_to_complex
from model.channel import apply_channel
from model.fixed import *
p, cases = load_profile("p0"), load_channel_cases()
tx = fixed_tx(0x12345678, p)
burst = np.concatenate((iq_to_complex(fixed_training(p)), iq_to_complex(tx["tx_iq16"])))
for name in ("static_two_tap", "doppler_three_tap"):
    for snr in (None, 15):
        taps = case_taps(cases[name])
        iq, var, _ = apply_channel(burst, taps, snr, 41, 8, p)
        r0 = fixed_rx(iq, p, 8, tx["bits"], 1)
        print(f"\n{name} snr={snr}: sync={fixed_sync(iq, p)[0]} R0 errors={r0['bit_errors']}")
        for mode, tq in (("R1", quantize_taps(taps, p)), ("R2", fixed_taps(iq, 8, p)[0])):
            cg = fixed_cg(r0["grid_rx"], tq, max(1, round(var*2*65536)), 8, p, 4096)
            err = np.count_nonzero((cg["x_hat"] < 0).ravel() != tx["bits"])
            print(f"  {mode}: errors={err} iterations={cg['iters']} paths(delay, phase_inc, I, Q)={tq}")
EOF
```

Cần quan sát: khi không có nhiễu, các đường R2 đo được khớp với R1 chỉ lệch vài đơn vị. Ở 15 dB, R2 **chỉ tìm thấy một đường** (các đường yếu nằm dưới ngưỡng), hội tụ sau một vòng lặp, và sai nhiều bit hơn cả R0. Đó chính là điểm yếu báo cáo phân tích ở R§4.4.1. Ba cách sửa nêu ở đó mới chỉ thử trên một bản sao của mô hình, **chưa** đưa vào phần cứng.

**Tự kiểm tra**

1. Vì sao đo nhiễu ở vị trí 64..95?
2. Vì sao dùng 16 xung chứ không phải một?
3. Vì sao gốc thời gian của Doppler phải là đầu burst, không phải đầu bộ đệm RX?

<details><summary>Đáp án</summary>

1. Tiếng vọng đến muộn nhất là LCP ≤ 16 cộng offset ≤ 16 mẫu sau mỗi xung, nên vùng đó chỉ còn nhiễu.
2. Nhiễu ở mỗi xung khác nhau nên được trung bình hóa; và Doppler chỉ lộ ra qua sự thay đổi pha giữa các xung.
3. Mô hình kênh bắt đầu tính pha Doppler từ đầu burst. Offset chỉ làm dịch vị trí mẫu trong bộ đệm, không đổi pha mà mẫu mang theo.

</details>

---

## Chặng 3. Định dạng số và đúng từng bit

| Tên | Định dạng | Dùng cho |
|---|---|---|
| `iq16` | Q2.14 mỗi thành phần, từ `{Q,I}` 32 bit | UART, `tx_ram`, `rx_ram`, hệ số kênh |
| `iq24` | Q6.18 mỗi thành phần, từ `{Q,I}` 48 bit | tính toán trên lưới và trong bộ phát hiện |
| twiddle, cos/sin | W18 F16 | FFT, NCO |
| `alpha`, `beta`, `lambda` | Q16.16 không dấu | bộ phát hiện |
| tích vô hướng | 64 bit, F36 | bộ phát hiện |
| `phase_inc` | 32 bit có dấu, 2³² = một vòng | NCO; `f = phase_inc·Fs/2³²` |

QPSK ±0,5 ở iq24 là ±131072. `iq16 → iq24` là dịch trái 4 bit; `iq24 → iq16` làm tròn nửa về số chẵn và bão hòa.

Đọc [fixed.py](../model/fixed.py) với một điều trong đầu: nó **không phải** xấp xỉ của RTL, nó là cùng một phép tính. Mỗi điểm làm tròn ghi trong chú thích đầu file Verilog ("Arithmetic that model/fixed.py must copy bit for bit") đều có bản song sinh trong Python. Sửa một bên thì phải sửa bên kia và sinh lại vector.

| Python | Bản Verilog tương ứng |
|---|---|
| `rs`, `fft_row_fixed` | `fft_row_core` |
| `fixed_tx` | `prbs32` … `iq_quant` |
| `fixed_rx` | `cp_remove`, `otfs_rx`, `qpsk_demapper` |
| `_oscillator` | `phase_nco` |
| `_fixed_channel` | `chan_apply` |
| `_axpy`, `_ratio` | `vec_alu`, `fixed_div` |
| `fixed_cg` | `cg_solver` |
| `fixed_sync`, `_angle`, `fixed_taps` | `frame_sync`, `vec_angle`, `channel_estimator` |

**Vector kiểm tra.** [make_vectors.py](../model/make_vectors.py) ghi các file `.hex` để testbench nạp bằng `$readmemh`; `manifest.json` đi kèm ghi định dạng và giá trị mong đợi. Bộ đã commit nằm ở `tb/vectors/p0` và `p2`. Muốn thử nghiệm thì ghi ra chỗ khác:

```bash
python3 -m model.make_vectors --profile p0 --out /tmp/vec
```

**Tự kiểm tra:** làm tròn nửa-về-chẵn của 2,5, 3,5 và −2,5 là bao nhiêu, và vì sao không làm tròn thông thường? (Đáp án: 2, 4, −2. Luôn làm tròn nửa lên sẽ tạo độ lệch nhỏ, cộng dồn qua rất nhiều phép tính.)

---

## Chặng 4. Phần cứng phát (TX)

**Học trước các thói quen chung** (gặp lại ở hầu hết module):

- `valid`/`ready`: một từ chỉ được chuyển ở cạnh clock mà cả hai bằng 1.
- Đọc RAM trễ 1 chu kỳ. Vì vậy nhiều máy trạng thái luân phiên `ADDR → SEND`.
- `start` là xung một chu kỳ, `busy` là mức, `done` là xung một chu kỳ.

Đọc theo chiều dữ liệu đi.

### 4.1 `frame_ram` — [rtl/common/frame_ram.v](../rtl/common/frame_ram.v)

Một khuôn bộ nhớ dùng cho mọi bộ đệm: cổng A đọc/ghi, cổng B chỉ đọc, trễ 1 chu kỳ, không reset (để Quartus ánh xạ vào block RAM M9K). Quy tắc: không bao giờ đọc ở cổng B đúng địa chỉ đang ghi ở cổng A. Test: `tb_frame_ram`.

### 4.2 `prbs32` — [rtl/tx/prbs32.v](../rtl/tx/prbs32.v)

Phát `M·N` cặp bit, LFSR tiến **hai bước cho mỗi cặp được nhận**: `m_data = {s1[0], s[0]}` là `{bQ, bI}`. Các cặp này cũng được ghi vào `ref_bit_ram` để đếm lỗi, nên bên thu không cần bộ sinh thứ hai. Test: `tb_prbs32`.

### 4.3 `qpsk_mapper` — [rtl/tx/qpsk_mapper.v](../rtl/tx/qpsk_mapper.v)

Một tầng thanh ghi: bit → `24'h020000` (+0,5) hoặc `24'hFE0000` (−0,5). Mang theo chỉ số trong lưới. Test: `tb_qpsk_mapper`.

### 4.4 `fft_row_core` — [rtl/common/fft_row_core.v](../rtl/common/fft_row_core.v)

Khối tính toán được dùng lại nhiều nhất. N = 4..32, chọn FFT hay IFFT bằng `inverse` (chốt tại `s_sof`).

```text
LOAD (nạp N từ vào địa chỉ đảo bit)
→ nếu log2 N lẻ: nhân mọi từ với 46341/65536 (1/√2)
→ log2 N tầng, mỗi tầng N/2 butterfly, mỗi butterfly RD → MUL → ADD (3 chu kỳ)
→ OUT (xuất N từ)
```

⌊log2 N / 2⌋ tầng đầu còn dịch phải 1 bit. Cộng với bước nhân trước, tổng hệ số đúng bằng 1/√N. Với N = 8: 1/√2 × 1/2 = 1/√8. Twiddle là bảng cosine 9 phần tử, gấp theo đối xứng. Một hàng mất 76 chu kỳ khi N = 8 và 400 chu kỳ khi N = 32 nếu dữ liệu vào mỗi chu kỳ. Test: `tb_fft_row_core` (chạy thêm với `-Ptb_fft_row_core.N=32`). `sat_pulse` đưa vào bộ đếm clip.

### 4.5 `otfs_tx` — [rtl/tx/otfs_tx.v](../rtl/tx/otfs_tx.v)

Đây là bộ duyệt hàng, không phải FFT: đọc hàng `m` từ `grid_ram`, đẩy vào FFT, ghi kết quả **tại chỗ**, sang hàng kế. Địa chỉ `{row, col}` bằng `row*N + col` vì N là lũy thừa của 2. Tham số `INVERSE` = 1 cho TX. Test: `tb_otfs_tx`.

### 4.6 `training_gen` — [rtl/tx/training_gen.v](../rtl/tx/training_gen.v)

4.096 mẫu, toàn 0 trừ giá trị `0x2000` (0,5) khi `t[7:0] == 0`. Chỉ chạy khi frame yêu cầu training. Dữ liệu của nó ghi thẳng vào `tx_ram`, trước phần dữ liệu. Test: `tb_training_gen`.

### 4.7 `cp_insert` — [rtl/tx/cp_insert.v](../rtl/tx/cp_insert.v)

Đọc lưới theo từng cột: với `j = 0..M+LCP−1`, hàng là `(j − LCP) mod M`, nên `LCP` hàng cuối được đọc trước. Chú ý địa chỉ là `{row, n}` trong khi vòng duyệt là `n` ngoài, `j` trong. Hai chu kỳ mỗi mẫu. Test: `tb_cp_insert`, hàm `want()` của nó mô tả thứ tự rõ nhất.

### 4.8 `iq_quant` — [rtl/common/iq_quant.v](../rtl/common/iq_quant.v)

Bỏ 4 bit thấp với làm tròn nửa-về-chẵn, bão hòa về int16, phát `clip_pulse`. Một tầng thanh ghi. Test: `tb_iq_quant` có các ca biên tính tay, nên đọc.

**Bài tập 4:** xuất dạng sóng của `tb_otfs_tx`. Tìm một hàng rời `grid_ram`, lúc FFT bận, và lúc kết quả được ghi lại. Đếm số chu kỳ cho một hàng.

**Tự kiểm tra**

1. Vì sao IFFT phát ghi tại chỗ được, còn bộ phát hiện phải thêm bốn RAM?
2. Bỏ trạng thái `ADDR` trong `cp_insert` thì hỏng gì?

<details><summary>Đáp án</summary>

1. Một hàng được nạp trọn vào bộ nhớ riêng của FFT trước khi có kết quả trả về. CG cần r, p, q, t cùng lúc (còn u nằm trong `grid_ram`).
2. `g_rdata` vẫn là dữ liệu của địa chỉ trước: mọi mẫu bị lệch một vị trí.

</details>

---

## Chặng 5. Phần cứng thu (R0) và bộ điều khiển lõi

### 5.1 `cp_remove` — [rtl/rx/cp_remove.v](../rtl/rx/cp_remove.v)

Ngược của `cp_insert`: bắt đầu tại `data_start + LCP`, đọc `M` mẫu, bỏ `LCP` mẫu, lặp cho `N` cột. Mở rộng dấu và dịch `iq16 → iq24` rồi ghi vào `grid_ram[m*N+n]`. Test: `tb_cp_remove`.

### 5.2 `otfs_rx` — [rtl/rx/otfs_rx.v](../rtl/rx/otfs_rx.v)

Ý nghĩa chỉ có ba dòng: một instance của `otfs_tx` với `INVERSE = 0`.

### 5.3 `fft_arbiter` — [rtl/common/fft_arbiter.v](../rtl/common/fft_arbiter.v)

Bộ ghép kênh thuần túy, giao một lõi FFT duy nhất cho TX (`sel = 0`) hoặc RX (`sel = rx_busy`). Không có logic phân xử vì TX và RX không bao giờ chạy chồng nhau.

### 5.4 `qpsk_demapper` — [rtl/rx/qpsk_demapper.v](../rtl/rx/qpsk_demapper.v)

Quyết định = hai bit dấu, `{g_rdata[47], g_rdata[23]}`. Đúng bằng 0 thì quyết định bit 0. Test: `tb_qpsk_demapper`.

### 5.5 `ber_counter` — [rtl/rx/ber_counter.v](../rtl/rx/ber_counter.v)

XOR với `ref_bit_ram`, cộng số bit 1; các bộ đếm bão hòa. Nếu `frame_ok` bằng 0 (lỗi sync, CSI hoặc CG) thì cả hai đầu ra đọc ra **0**, nên frame hỏng không bao giờ trông như "256 bit kiểm tra, không lỗi". `inject_err` dùng để cố tình đảo một bit khi thử; trong bản build này nó được nối 0. Test: `tb_ber_counter`.

### 5.6 `perf_counters` — [rtl/rx/perf_counters.v](../rtl/rx/perf_counters.v)

Đếm chu kỳ khi `tx_busy`/`rx_busy`, và số lần clip. Xóa tại `tx_start`. Không có testbench riêng; được kiểm qua `tb_otfs_core`.

### 5.7 `otfs_core` — [rtl/common/otfs_core.v](../rtl/common/otfs_core.v)

Module tích hợp. Đọc nó **cuối cùng** trong chặng này, theo thứ tự: hai khối `case` ở cuối file (các FSM), rồi các bộ ghép kênh RAM, rồi các điều kiện lỗi ở đầu file.

```text
TX: T_IDLE → T_FILL → T_XFORM → [T_TRAIN] → T_SEND → T_DONE
RX: R_IDLE → [R_SYNC] → [R_EST] → R_CP → [R_SOLVE] → R_XFORM → R_DECIDE → R_DONE
                 gặp lỗi thì nhảy thẳng tới R_DONE
```

| Điểm cần để ý | Vì sao quan trọng |
|---|---|
| `grid_ram` mỗi lúc chỉ có một chủ, chọn theo trạng thái | Toàn bộ việc chia sẻ bộ nhớ của thiết kế nằm ở bộ ghép kênh này |
| `rx_bad` (sai mode, sai offset, thiếu tap) đi `R_IDLE → R_DONE` | Yêu cầu sai kết thúc kèm cờ lỗi thay vì treo |
| `tap_bad` đánh dấu tap chưa nạp hoặc trễ > LCP | Bảo vệ giả thiết dịch vòng |
| CG nhận `data_start` = 0 hoặc 4096, không bao giờ là sync offset | Thời gian Doppler tính từ đầu burst |
| Các bit `flags`: 0 SYNC, 1 CSI, 2 CG, 3 TAP_TRUNCATED | Bit 0–2 là lỗi chí mạng; bit 3 chỉ cảnh báo |
| `core_abort` được OR vào reset của mọi khối con | Một lệnh là thoát được mọi tình huống |

Test: `tb_otfs_core` (khoảng 1,5 phút với Icarus). Số chu kỳ ở lưới nhỏ: TX 1.764 (5.861 nếu có training); RX 1.860 ở R0, khoảng 13.400 ở R1 và 14.900 ở R2 với ba đường.

**Tự kiểm tra:** lần theo một frame R1 có tap trễ 3 ở bản build nhỏ. (Đáp án: `tap_bad` bật vì 3 > LCP = 2, `rx_csi_bad` đúng, RX đi thẳng tới `R_DONE` với `CSI_FAIL`, và bộ đếm BER đọc ra 0.)

---

## Chặng 6. Đường UART và điều khiển frame

### 6.1 Gói tin (R§2.3)

```text
[version=1][opcode][seq 2][frame_id 4][length 2][reserved 2] payload(0..520) [CRC32 4]
   └────────────────── mã hóa COBS ──────────────────────────────────────────┘ 0x00
```

Little-endian. COBS loại bỏ mọi byte 0 nên `0x00` luôn đánh dấu kết thúc gói. Gói trả lời dùng `opcode | 0x80`, cùng `seq` và `frame_id`, byte đầu payload là trạng thái.

**Bài tập 5: giải mã tay một gói.**

```bash
python3 -c 'from host.protocol import *; w = encode(Op.HELLO, 0, 0, b""); print(w.hex(" ")); print(decode(w))'
```

Kết quả bắt đầu bằng `03 01 01 01 …` và kết thúc bằng `c0 55 fe 21 00`. Hãy giải thích từng byte: `03` nghĩa là "theo sau là hai byte, rồi một số 0"; mỗi `01` đại diện cho một số 0.

Đọc [protocol.py](../host/protocol.py) trước: cùng logic với phần cứng, chỉ 89 dòng.

### 6.2 `uart_rx` / `uart_tx` — [rtl/transport/](../rtl/transport/)

`DIV = 50 MHz / 115200 = 434` chu kỳ mỗi bit. RX đồng bộ chân vào qua hai flip-flop, kiểm lại start bit ở giữa bit (loại nhiễu xung), lấy mẫu 8 bit dữ liệu (LSB trước) và stop bit; stop bit ở mức thấp thì báo `frame_err`. TX dịch `{stop, data, start}` và phát liền nhau được. Test: `tb_uart_rx`, `tb_uart_tx`.

### 6.3 `byte_fifo` — [rtl/transport/byte_fifo.v](../rtl/transport/byte_fifo.v)

1.024 byte, kiểu first-word-fall-through dựng trên block RAM đồng bộ nhờ một thanh ghi nạp trước, có đường đi tắt khi FIFO rỗng. Con trỏ thêm một bit để phân biệt đầy và rỗng. Test: `tb_byte_fifo`.

### 6.4 `cobs_dec` / `cobs_enc` — [rtl/transport/cobs_codec.v](../rtl/transport/cobs_codec.v)

Bộ giải mã là một máy đếm nhỏ (`cnt` = số byte còn lại của khối; mã nhỏ hơn `0xFF` thì "nợ" một số 0). Bộ mã hóa phải đệm tới 254 byte vì mã độ dài đứng *trước* dữ liệu. Test: `tb_cobs`; hãy nghiên cứu các ca biên 254 byte.

### 6.5 `crc32` — [rtl/transport/crc32.v](../rtl/transport/crc32.v)

CRC-32 phản xạ chuẩn (`0xEDB88320`), 8 bit mỗi chu kỳ trong một vòng lặp tổ hợp. Mẹo ở bên thu: chạy CRC qua cả dữ liệu **và** CRC nhận được; gói đúng luôn cho ra hằng số `0x2144DF1C`. Test: `tb_crc32`.

### 6.6 `packet_endpoint` — [rtl/transport/packet_endpoint.v](../rtl/transport/packet_endpoint.v)

Chiều thu: giải mã vào `rbuf`, chốt các trường header, phán xét gói khi gặp byte kết thúc. Thứ tự ưu tiên lỗi: COBS > tràn > độ dài > CRC > version/reserved; gói bị ngưng quá 500.000 chu kỳ (10 ms) bị bỏ. Gói hỏng **không được trả lời**, chỉ phát xung báo lỗi. Chiều trả lời: header, payload từ `frame_ctrl`, CRC, mã hóa COBS. Test: `tb_packet_endpoint`.

### 6.7 `frame_ctrl` — [rtl/board/frame_ctrl.v](../rtl/board/frame_ctrl.v)

File dài nhất. Nó có **hai** máy trạng thái, đừng lẫn lộn.

| Trạng thái frame (`fsm_state`) | Chấp nhận lệnh | Rời đi khi |
|---|---|---|
| 0 IDLE | `START_TX` | sang MAKE_TX |
| 1 MAKE_TX | (đang bận) | lõi báo `tx_done` |
| 2 TX_READY | `READ_TX`, `BEGIN_RX` | `BEGIN_RX` |
| 3 LOAD_RX | `WRITE_RX`, `COMMIT_RX` | `COMMIT_RX`, chỉ khi đã nhận đủ byte |
| 4 RX_READY | `SET_CSI`, `START_RX` | `START_RX` |
| 5 RUN_RX | (đang bận) | lõi báo `rx_done` |
| 7 DONE | `READ_RESULT`, `READ_TAPS`, `RELEASE` | `RELEASE` về IDLE |

`HELLO`, `GET_STATUS` và `ABORT` được chấp nhận ở mọi trạng thái.

| Pha xử lý yêu cầu (`ph`) | Làm gì |
|---|---|
| `P_LOAD` | lấy 6 byte payload đầu vào `pb` |
| `P_EVAL` | chọn mã trạng thái, kiểm theo thứ tự opcode → frame id → trạng thái → tham số → offset |
| `P_ACCEPT` | nơi duy nhất thanh ghi thay đổi; phát xung `tx_start`, `rx_start`, `core_abort` |
| `P_WRITE` / `P_CSI` / `P_TAPS` | ghép byte thành từ RX / thành tap 80 bit / đọc tap |
| `P_RESPOND`, `P_STREAM` | dựng gói trả lời từng byte qua một bộ ghép kênh |

Lệnh bị từ chối không ghi gì cả. Mã trạng thái: 0 OK, 1 BAD_STATE, 2 BAD_ARG, 3 BAD_FRAME_ID, 4 BAD_OFFSET, 5 BUSY, 6 INTERNAL (PC có định nghĩa; bộ điều khiển này không bao giờ gửi).

Các bit `CAPS`: bit 0 training và tự đồng bộ, bit 1 bộ ước lượng (R2), bit 2 bộ phát hiện (R1, R2).

Test: `tb_frame_ctrl_g0` (bắt đầu từ đây), `tb_frame_ctrl`, `tb_frame_ctrl_g5`.

**Tự kiểm tra**

1. PC không nhận được trả lời cho `START_TX`. Có được gửi lại không?
2. Vì sao `WRITE_RX` bắt offset phải bằng số byte đã ghi?

<details><summary>Đáp án</summary>

1. Không. PC không biết gói yêu cầu hay gói trả lời bị mất. `run_frame` trong `bridge.py` hỏi `GET_STATUS` và chỉ gửi `ABORT` nếu bo đang giữ đúng frame id của *nó*.
2. Đoạn bị mất, lặp hoặc sai thứ tự sẽ bị từ chối bằng `BAD_OFFSET` thay vì âm thầm làm hỏng bộ đệm.

</details>

---

## Chặng 7. Mức bo mạch

### 7.1 `reset_sync` — [rtl/board/reset_sync.v](../rtl/board/reset_sync.v)

Reset kích hoạt ngay (bất đồng bộ) và nhả theo cạnh clock (đồng bộ), để mọi flip-flop thoát reset cùng lúc. Test: `tb_reset_sync`.

### 7.2 `de2_115_top` — [rtl/board/de2_115_top.v](../rtl/board/de2_115_top.v)

Nối dây và LED. `generate` chọn đường UART (`SELFTEST=0`) hoặc tự kiểm tra (`SELFTEST=1`). Các tham số `PROFILE_ID`, `TRAIN_EN`, `CAPS` chọn bản build.

| LED | Ý nghĩa |
|---|---|
| `LEDG[0]` | nhịp tim, 1 Hz |
| `LEDG[3:1]` | trạng thái frame (0 khi tự kiểm tra) |
| `LEDG[4]` | lõi đang bận |
| `LEDG[5]` | tự kiểm tra đạt |
| `LEDR[0]` | đã có lỗi đường truyền kể từ reset |
| `LEDR[1]` | frame vừa rồi có lỗi bit |
| `LEDR[2]` | frame vừa rồi bị clip |

`KEY[0]` là reset, `KEY[1]` bắt đầu tự kiểm tra. Test: `tb_top_g0`, `tb_top_selftest`, `tb_top_g4` (trọn một frame qua chân UART, khoảng 1,5 phút).

### 7.3 `loopback_selftest` — [rtl/board/loopback_selftest.v](../rtl/board/loopback_selftest.v)

Chạy 4.000 frame không cần PC: TX, chép `tx_ram` sang `rx_ram` (kênh lý tưởng), RX ở R0, cộng dồn. Đạt = 4.000 frame, 1.024.000 bit, 0 lỗi. Test: `tb_loopback_selftest`; `tb_p0_long` chạy đủ số frame và mất hơn 8 phút với Icarus.

### 7.4 Project Quartus — [fpga/de2_115/](../fpga/de2_115/)

`de2_115.qsf` (chip EP4CE115F29C7, chân, tham số), `de2_115.sdc` (clock 20 ns; false path cho nút, LED, chân UART), `prepare.ps1` (tạo revision `p2` và `selftest` trong một bản sao tạm). Các bước build và làm ở lab: [guide 11](guide/11_host_pc_quartus.md) và [guide 12](guide/12_board_bringup.md).

---

## Chặng 8. Phần cứng đồng bộ và ước lượng kênh

Đọc lại mục 2.3 trước; phần cứng chính là bảng đó viết bằng số nguyên.

### 8.1 `frame_sync` — [rtl/rx/frame_sync.v](../rtl/rx/frame_sync.v)

Một bộ tích lũy duy nhất: đầu tiên cộng nhiễu `W` (512 lần đọc), rồi `E(d)` với d = 0, 1, … (mỗi giá trị 16 lần đọc) cho đến khi `16·E(d) > 3·W` và `E(d) > 256`, hoặc d = 16. Địa chỉ đọc là `{k, d}`: số thứ tự xung nằm ở các bit cao vì các xung cách nhau 256. Test: `tb_frame_sync`.

### 8.2 `complex_mac` — [rtl/common/complex_mac.v](../rtl/common/complex_mac.v)

Tính tổng `a·b` hoặc `conj(a)·b`, chính xác trong 64 bit, mỗi chu kỳ một cặp, kết quả ra sau cặp cuối 2 chu kỳ. Khối dùng chung, được instance trong bộ ước lượng, `chan_apply` và phép tích vô hướng của CG. Test: `tb_complex_mac`.

### 8.3 `vec_angle` — [rtl/common/vec_angle.v](../rtl/common/vec_angle.v)

CORDIC chế độ vectoring: xoay vector về trục x qua 24 bước dịch-và-cộng và cộng dồn các góc đã xoay. Nó cũng trả về độ dài × 1,646760 (hệ số khuếch đại CORDIC), bộ ước lượng gộp hệ số này vào hằng số ngưỡng. Xong sau `start` 25 chu kỳ. Test: `tb_vec_angle`.

### 8.4 `phase_nco` — [rtl/rx/phase_nco.v](../rtl/rx/phase_nco.v)

`phase = phase_inc · t mod 2³²`, rồi lấy cos và sin từ bảng một phần tư sóng gồm 16 đoạn có nội suy tuyến tính. Nhận `t` làm đầu vào thay vì cộng dồn pha, nên có thể duyệt mẫu theo thứ tự bất kỳ. Pipeline 4 chu kỳ. Test: `tb_phase_nco`.

### 8.5 `channel_estimator` — [rtl/rx/channel_estimator.v](../rtl/rx/channel_estimator.v)

```text
NOISE → ENERGY (d = 0..LCP, giữ 4 đường mạnh nhất, xếp theo trễ)
      → mỗi đường: CORR → ANGLE → GAIN → WRITE → đường kế → DONE
```

`phase_inc` = góc / 256 (làm tròn). Gain là tổng đã khử quay pha chia 8 theo định dạng Q, dùng `phase_nco` để xoay. Kết quả ghi vào `tap_ram` theo dạng `{Q, I, phase_inc, delay}`. Test: `tb_channel_estimator` (từng loại lỗi và giới hạn của nó).

**Tự kiểm tra:** vì sao Doppler đúng nửa vòng mỗi xung thì báo lỗi? (Đáp án: +3.906 và −3.906 Hz cho cùng một tương quan, nên không biết dấu.)

---

## Chặng 9. Phần cứng bộ phát hiện

### 9.1 `chan_apply` — [rtl/rx/chan_apply.v](../rtl/rx/chan_apply.v)

Tính `H·x` (`adj = 0`) hoặc `Hᴴ·x` (`adj = 1`) trên lưới delay-time:

```text
thuận:     y[m,n] = Σ_p  w_p(m,n)          · x[(m − d_p) mod M, n]
liên hợp:  y[m,n] = Σ_p  conj(w_p(m+d_p,n)) · x[(m + d_p) mod M, n]
w_p = gain_p · e^(j·phase_inc_p·t),   t = data_start + n·(M+LCP) + LCP + m
```

Nhờ cyclic prefix, mỗi độ trễ là một phép dịch vòng trong cột của nó, nên không phải lưu mẫu prefix. Khối là một pipeline xử lý mỗi chu kỳ một đường: mỗi lượt mất `M·N·P + 12` chu kỳ (396 với lưới nhỏ, 3 đường). Test: `tb_chan_apply` kiểm cả hai chiều.

### 9.2 `vec_alu` — [rtl/common/vec_alu.v](../rtl/common/vec_alu.v)

`a ± k·b` với `k` thực Q16.16, mỗi chu kỳ một từ, trễ 2 chu kỳ. Test: `tb_vec_alu`.

### 9.3 `fixed_div` — [rtl/common/fixed_div.v](../rtl/common/fixed_div.v)

Phép chia dài có phục hồi, `q = ⌊num·65536 / den⌋`, mỗi chu kỳ một bit thương. Báo `err` nếu `den ≤ 0` hoặc kết quả không vừa 32 bit. Test: `tb_fixed_div`.

### 9.4 `cg_solver` — [rtl/rx/cg_solver.v](../rtl/rx/cg_solver.v)

Mở bảng này cạnh code khi đọc. `y` ban đầu nằm trong `grid_ram`; `u` ghi đè lên nó.

| Trạng thái | Phép tính | Khối | Ghi vào |
|---|---|---|---|
| B | `r = Hᴴy` | `chan_apply` | `r_ram` |
| INIT, RHO0 | `p = r`, `u = 0`, `ρ₀ = ‖r‖²` | `vec_alu`, MAC | `p_ram`, `grid_ram` |
| FWD | `t = Hp` | `chan_apply` | `t_ram` |
| ADJ | `q = Hᴴt` | `chan_apply` | `q_ram` |
| LAM | `q += λp`, `pᴴq` | `vec_alu`, MAC | `q_ram` |
| DIVA | `α = ρ/pᴴq` | `fixed_div` | |
| UPU | `u += αp` | `vec_alu` | `grid_ram` |
| UPR, TEST | `r −= αq`, `ρ' = ‖r‖²`; dừng nếu `ρ' ≤ ρ₀ >> 20` hoặc hết số vòng | | `r_ram` |
| DIVB | `β = ρ'/ρ` | `fixed_div` | |
| UPP | `p = r + βp`, quay lại FWD | `vec_alu` | `p_ram` |

Bất kỳ lỗi bão hòa hay lỗi chia nào cũng bật `fail` (`CG_FAIL`). Test: `tb_cg_solver` (khoảng 15 giây); `tb_vectors_cg` chạy qua `tests/test_vectors_rtl.py` so từng bit với `fixed_cg`.

**Bài tập 6:** trong Python, gọi `fixed_cg` với `max_iters` bằng 1, 2, 4, 8 cho ca ba đường ở 15 dB (dùng lại Bài tập 3) và vẽ số lỗi theo số vòng lặp. Sau đó giải thích vì sao các demo trong báo cáo dùng 4 hoặc 8.

**Tự kiểm tra**

1. Vì sao được phép giải trước khi làm FFT?
2. λ lớn thì có tác dụng gì? Nếu λ bằng 0 mà kênh có điểm null thì sao?
3. Phần lớn chu kỳ của R1 nằm ở đâu, và FFT nhanh hơn có giúp không?

<details><summary>Đáp án</summary>

1. FFT unitary giữ nguyên độ dài vector, nên nghiệm khớp nhất trước FFT cũng là nghiệm khớp nhất sau FFT.
2. λ lớn kéo nghiệm về 0 và bỏ qua các hướng nhạy với nhiễu. Khi λ bằng 0, điểm null làm nhiễu bùng lên hoặc làm mẫu số bằng 0.
3. Trong bộ phát hiện: khoảng 11.557 trên 13.417 chu kỳ (R§4.3). FFT nhanh hơn gần như không giúp gì.

</details>

---

## Chặng 10. Phần mềm PC và kiểm chứng

### 10.1 Host — [host/](../host/)

| File | Vai trò | Đọc để hiểu |
|---|---|---|
| `protocol.py` | COBS, CRC, header | định dạng trên dây |
| `serial_link.py` | một yêu cầu, một trả lời, có hạn chờ, không bao giờ phát lại | vì sao có `seq` |
| `bridge.py` | `run_frame`: HELLO → START_TX → hỏi trạng thái → READ_TX → kênh → WRITE_RX → SET_CSI (R1) → START_RX → hỏi trạng thái → READ_RESULT → READ_TAPS → RELEASE | **cái nhìn toàn hệ thống rõ nhất** |
| `report.py` | `frames.csv`, `summary.json`; frame hỏng không được tính bit | cách tổng hợp BER |
| `compare.py` | R0/R1/R2 trên cùng mẫu RX giống từng byte | so sánh công bằng |

### 10.2 Công cụ mô hình

[sweep.py](../model/sweep.py) chạy R0/R1/R2 trên một dải SNR và có thể phát lại các lần chạy đã lưu:

```bash
python3 -m model.sweep --profile p0 --cases doppler_three_tap --snr 10:5:20 --frames 20 --out /tmp/sweep
```

Phải so cả BER **và** `failed_frames`: chế độ nào loại bỏ những frame tệ nhất có thể trông tốt hơn thực tế.

### 10.3 Thang kiểm chứng (R§4.2)

```text
mô hình float  ⇄  mô hình fixed   (độ chính xác số)
mô hình fixed  ⇄  RTL             (đúng từng bit, tb/vectors)
host + RTL UART                   (giao thức, tb/host_uart.py, cần Questa)
bo + host                         (chạy thật)
```

| Mốc | Chứng minh | Script Questa |
|---|---|---|
| G0 | UART, COBS, CRC, gói tin, HELLO | `tb/g0.do` |
| G2 | TX và lõi khớp vector | `tb/g2.do` |
| G3 | RX, loopback, tự kiểm tra | `tb/g3.do`, `tb/g3_board.do` |
| G4 | điều khiển frame và UART đầu-cuối | `tb/g4.do`, `tb/g4_board.do` |
| G5 | bộ phát hiện | `tb/g5.do` |
| G6 | đồng bộ và ước lượng | `tb/g6.do` |

Với Icarus, `python3 tb/run_icarus.py g0` (và `g3`, `g4`, `g5`) làm việc tương tự cho các mốc đó.

---

## Chặng 11. Kết quả, hạn chế và bảo vệ

**Số liệu cần nhớ** (từ R§4.3 và [bản ghi Quartus ngày 14/12](../runs/20261214_quartus/README.md); nếu RTL đã đổi thì phải chạy lại Quartus):

| Bản build | Logic element | Bit RAM | Bộ nhân 9 bit | Setup slack |
|---|---|---|---|---|
| Nhỏ | 13.984 | 334.128 | 124 | +1,335 ns |
| Lớn | 18.830 | 1.580.133 | 124 | +0,273 ns |

Số bộ nhân không tăng theo cỡ lưới: cùng khối số học được dùng lại cho từng ô, cái giá phải trả là số chu kỳ. Nút thắt cổ chai là UART chứ không phải FPGA: thời gian truyền lâu gấp khoảng 650 đến 9.100 lần thời gian xử lý.

**Hạn chế nên tự nêu trước khi bị hỏi**

| Hạn chế | Nói cho trung thực |
|---|---|
| Kênh | Được mô phỏng trên PC; không có phần vô tuyến |
| R2 | Ở một số mức nhiễu còn tệ hơn không bù; các cách sửa mới thử bằng phần mềm |
| Lưới nhỏ | Doppler thử nghiệm nhỏ hơn nhiều so với một cột Doppler |
| Training | Chiếm 97 % frame ở cấu hình nhỏ |
| Bản build lớn | Dư địa timing chỉ 1,4 % chu kỳ clock |
| Bằng chứng trên bo | R§4.5 nêu kết quả chạy trên bo. Repo có hai ảnh chụp màn hình trong `reports/latex/figures/board/` nhưng không có log chạy bo trong `runs/`. **Phải tìm các log đó trước khi bảo vệ** |

**Các câu cần trả lời được mà không nhìn tài liệu**

1. Vì sao dùng OTFS thay vì OFDM khi có Doppler? (R§1.2)
2. Vì sao bỏ được các phép biến đổi theo trục delay, và với giả thiết nào? (chặng 1)
3. Vì sao dùng gradient liên hợp mà không nghịch đảo ma trận? (chặng 9)
4. Làm sao biết phần cứng đúng? (vector đúng từng bit, chặng 10)
5. Kết quả nào là mô phỏng, kết quả nào là báo cáo Quartus, kết quả nào đo trên bo?
6. Mất một byte trên UART thì chuyện gì xảy ra? (chặng 6)
7. Nếu làm tiếp thì làm gì? (R§4.7)

**Bài kiểm tra cuối:** đóng tài liệu, vẽ trên giấy đường đi của cặp bit số 5 từ `prbs32` đến `ber_counter`, ghi tên từng module, địa chỉ RAM và định dạng số trên đường đi.

---

## Phụ lục: bảng tra module

| Module | Mục | Testbench |
|---|---|---|
| `de2_115_top` | 7.2 | `tb_top_g0`, `tb_top_g4`, `tb_top_selftest` |
| `reset_sync` | 7.1 | `tb_reset_sync` |
| `loopback_selftest` | 7.3 | `tb_loopback_selftest`, `tb_p0_long` |
| `frame_ctrl` | 6.7 | `tb_frame_ctrl_g0`, `tb_frame_ctrl`, `tb_frame_ctrl_g5` |
| `uart_rx`, `uart_tx` | 6.2 | `tb_uart_rx`, `tb_uart_tx` |
| `byte_fifo` | 6.3 | `tb_byte_fifo` |
| `cobs_dec`, `cobs_enc` | 6.4 | `tb_cobs` |
| `crc32` | 6.5 | `tb_crc32` |
| `packet_endpoint` | 6.6 | `tb_packet_endpoint` |
| `otfs_core` | 5.7 | `tb_otfs_core`, `tb_vectors_p0` |
| `frame_ram` | 4.1 | `tb_frame_ram` |
| `prbs32` | 4.2 | `tb_prbs32` |
| `qpsk_mapper` | 4.3 | `tb_qpsk_mapper` |
| `fft_row_core` | 4.4 | `tb_fft_row_core` |
| `otfs_tx` | 4.5 | `tb_otfs_tx` |
| `training_gen` | 4.6 | `tb_training_gen` |
| `cp_insert` | 4.7 | `tb_cp_insert` |
| `iq_quant` | 4.8 | `tb_iq_quant` |
| `cp_remove` | 5.1 | `tb_cp_remove` |
| `otfs_rx` | 5.2 | `tb_otfs_tx` với `-Ptb_otfs_tx.RX=1` |
| `fft_arbiter` | 5.3 | qua `tb_otfs_core` |
| `qpsk_demapper` | 5.4 | `tb_qpsk_demapper` |
| `ber_counter` | 5.5 | `tb_ber_counter` |
| `perf_counters` | 5.6 | qua `tb_otfs_core` |
| `frame_sync` | 8.1 | `tb_frame_sync` |
| `complex_mac` | 8.2 | `tb_complex_mac` |
| `vec_angle` | 8.3 | `tb_vec_angle` |
| `phase_nco` | 8.4 | `tb_phase_nco` |
| `channel_estimator` | 8.5 | `tb_channel_estimator` |
| `chan_apply` | 9.1 | `tb_chan_apply` |
| `vec_alu` | 9.2 | `tb_vec_alu` |
| `fixed_div` | 9.3 | `tb_fixed_div` |
| `cg_solver` | 9.4 | `tb_cg_solver`, `tb_vectors_cg` |
