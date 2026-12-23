# Đặc tả OTFS trên FPGA — v0.3 (một DE2-115, một PC)

Ngày: 03/12/2026. Trạng thái: đặc tả thiết kế, chưa có kết quả tổng hợp RTL hoặc đo trên board.

Bản này thay đặc tả v0.1 (`OTFS_FPGA_SPEC_v0.1.md`, còn trong lịch sử Git) theo flow mới trong [PLAN](PLAN_OTFS_DE2_115.md). Phân công nguồn chuẩn:

- **Spec này** quy định port, định dạng dữ liệu và hành vi của từng khối (mục 8–9).
- **PLAN** quy định bảng giao thức UART chi tiết (PLAN mục 6.1), fixture kênh (PLAN mục 7.3), thứ tự triển khai và tiêu chí từng mốc.

Mục nào ghi "(đề xuất)" là quyết định của người viết spec, chưa được nhóm xác nhận.

## 1. Quyết định chính

- Một DE2-115 chạy cả TX và RX OTFS băng gốc trong cùng một bitstream `.sof`.
- Một PC làm ba việc: nạp FPGA qua USB-Blaster/JTAG, trao đổi lệnh và I/Q qua một cổng COM (USB–RS-232, UART 115200 8N1), và chạy mô hình kênh ngay trên máy.
- Không còn PC B, TCP/LAN, USRP hay đường RF trong phạm vi demo.
- Cấu hình nghiệm thu tối thiểu là **P0**: SISO, QPSK, lưới 16 × 8, CP 2 mẫu mỗi subsymbol. **P2** (128 × 32, CP 16) là mở rộng có điều kiện.
- Clock RTL **50 MHz**. Mô hình kênh dùng **Fs = 2.000.000 mẫu phức/s**. UART chuyển frame theo tốc độ riêng, không phải thời gian thực.
- Thứ tự làm: TX/RX transform và loopback trước (R0), rồi detector với CSI từ PC (R1), rồi FPGA tự ước lượng CSI (R2).

Đây là nguyên mẫu nghiên cứu OTFS hướng tới kịch bản high mobility. Không gọi là thiết bị tuân thủ chuẩn 6G.

## 2. Kiến trúc và kết nối

```text
PC -- USB-Blaster / JTAG: .sof --> DE2-115
DE2-115 TX -- UART / RS-232: TX I/Q --> PC (mô hình kênh cục bộ)
DE2-115 RX <-- UART / RS-232: RX I/Q -- PC
DE2-115    -- UART / RS-232: trạng thái và bộ đếm BER --> PC

TX: PRBS -> QPSK -> lưới DD -> IFFT theo Doppler -> serialize -> chèn CP -> (training) -> TX RAM
RX: RX RAM -> (đồng bộ) -> bỏ CP, reshape -> (ước lượng kênh, detector) -> FFT theo Doppler -> QPSK demap -> bộ đếm BER
```

| Kết nối | Dây | Mang gì |
|---|---|---|
| Nguồn → DE2-115 | Adapter DC theo nhãn board | Nguồn |
| PC → DE2-115 | USB vào cổng **USB Blaster**, `SW19` ở `RUN` | Nạp `.sof`, debug. Không mang I/Q |
| PC ↔ DE2-115 | Adapter **USB–RS-232 thật** có đầu DB9, cắm cổng **RS-232** của board | Lệnh, I/Q hai chiều, kết quả, trên cùng một COM |

Phía FPGA: `UART_RXD = PIN_G12`, `UART_TXD = PIN_G9`, `CLOCK_50 = PIN_Y2`, reset `KEY[0] = PIN_M23` (active-low). Không dùng adapter USB–TTL hoặc dây GPIO cho cổng DB9 vì mức điện không tương thích. COM đặt `115200, 8N1`, tắt RTS/CTS và XON/XOFF. Xác nhận chiều TX/RX bằng bản tin `HELLO`.

## 3. Thông số PHY

| Hạng mục | P0 (nghiệm thu) | P2 (mở rộng) |
|---|---:|---:|
| Biến thể | OTFS trên CP-OFDM, xung chữ nhật, CP mỗi subsymbol | như P0 |
| `M` delay × `N` Doppler | 16 × 8 | 128 × 32 |
| CP mỗi subsymbol | 2 mẫu | 16 mẫu |
| Ký hiệu QPSK / bit mỗi frame | 128 / 256 | 4.096 / 8.192 |
| Mẫu TX dữ liệu có CP | 144 | 4.608 |
| Cửa sổ RX (`Lburst + 32`) | 176 | 4.640 |
| Khoảng cách sóng mang `Δf = Fs/M` | 125 kHz | 15,625 kHz |
| Thời gian subsymbol có CP | 9 µs | 72 µs |
| Thời gian frame dữ liệu (mô hình) | 72 µs | 2,304 ms |
| Độ phân giải delay `1/Fs` | 0,5 µs | 0,5 µs |
| Độ phân giải Doppler `1/(N·Ts)` | ≈ 13,9 kHz | ≈ 434 Hz |
| Training (tùy chọn) | 4.096 mẫu | 4.096 mẫu |

Với P0, Doppler của các ca thử (vài trăm Hz đến 1 kHz) nhỏ hơn nhiều so với một bin. Detector phải xử lý Doppler phân số thay vì giả định Doppler rơi đúng bin.

### 3.1. Định dạng số

- I/Q trên dây: mỗi thành phần signed 16 bit two's complement, 14 bit phần lẻ (Q2.14). Dải biểu diễn `[-2, 2 − 2⁻¹⁴]`.
- Byte theo thứ tự `I_lo, I_hi, Q_lo, Q_hi`, 4 byte/mẫu. Trong RTL `data[15:0]=I`, `data[31:16]=Q`.
- QPSK: `I = bI ? −8192 : +8192`, `Q = bQ ? −8192 : +8192` (±0,5). Bit đầu của mỗi cặp là `bI`.
- Đổi từ số thực: làm tròn về gần nhất, điểm giữa về số chẵn, rồi bão hòa. Không cho wraparound. Đếm clipping theo từng công đoạn.
- Lõi FFT khởi đầu: dữ liệu W=24, F=18; hệ số W=18, F=16. Chốt tại G2 bằng reference fixed-point.

### 3.2. Thời gian truyền UART

115200 baud 8N1 cho tối đa khoảng 11.520 byte/s, chưa tính header, COBS và CRC.

| Cấu hình | TX → PC | PC → RX | Tối thiểu mỗi frame |
|---|---:|---:|---:|
| P0, không training | 576 byte | 704 byte | ≈ 0,11 s |
| P2, không training | 18.432 byte | 18.560 byte | ≈ 3,21 s |
| P2, có training | 34.816 byte | 34.944 byte | ≈ 6,06 s |

Vì vậy P0 là ca demo chính. Sweep SNR lớn chạy trên mô hình Python, board chỉ xác nhận vài điểm tiêu biểu.

## 4. Yêu cầu chức năng

| ID | Yêu cầu | Điều kiện nghiệm thu | Mức |
|---|---|---|---|
| F1 | TX/RX SISO QPSK, CP mỗi subsymbol trên một DE2-115 | P0: 144 mẫu TX, 256 bit/frame. Board tự sinh bit và tự khôi phục bit | Tối thiểu, G0–G4 |
| F2 | Điều phối frame và kênh qua một PC | Demo thấy `START_TX → READ_TX → mô hình kênh cục bộ → BEGIN_RX/WRITE_RX/COMMIT_RX → START_RX → READ_RESULT` trên cùng COM. Có ca identity và AWGN ở R0 | Tối thiểu, G4 |
| F3 | Thu qua kênh đa đường tĩnh và có Doppler bằng detector LMMSE-CG trên FPGA | R1 nạp CSI từ PC, chạy fixture SNR cao đã khóa, so với bypass và reference | Đầy đủ, G5 |
| F4 | FPGA tự đồng bộ và ước lượng tap từ training | R2 dùng 4.096 mẫu training, tìm offset, ước lượng delay/Doppler/gain, đọc lại bảng tap. PC không gửi CSI thật | Đầy đủ, G6 |
| F5 | Hiển thị và xuất kết quả theo frame | PC hiện đường đi, giao thức, I/Q trước/sau kênh, bit lỗi/tổng bit, trạng thái, thời gian. Xuất CSV/JSON theo phiên | Tối thiểu cho R0, thêm R1/R2 khi đạt G5/G6 |
| F6 | Tăng lưới lên P2 | 128 × 32, CP 16, 4.608 mẫu TX, 8.192 bit/frame. Kiểm fit, timing, chạy board | Mở rộng có điều kiện, G7 |

## 5. Yêu cầu phi chức năng

| ID | Chỉ tiêu | Mức đạt hoặc cách đo |
|---|---|---|
| N1 | Độ đúng thuật toán | Golden model float64 đường đầy đủ và rút gọn lệch RMS chuẩn hóa ≤ 10⁻¹⁰ trên vector có năng lượng. TX RTL P0 khớp từng mẫu reference fixed-point |
| N2 | Độ đúng end-to-end | G4: **10 frame identity P0 liên tiếp** qua đường FPGA TX → PC → FPGA RX trên cùng COM, **0 lỗi quan sát trên 2.560 bit**, đủ 10 ID, không mất/lặp frame. G3: loopback nội bộ ≥ 10⁶ bit không lỗi quan sát, có ca bơm lỗi kiểm bộ đếm |
| N3 | Độ tin cậy giao thức | Kiểm CRC sai, sai ID, thiếu/sai offset chunk, PC đọc từng phần gói UART, timeout giữa gói, reset. FPGA chỉ chạy RX khi đủ burst hợp lệ. Sau `ABORT` hoặc reset, frame hợp lệ kế tiếp phải xong |
| N4 | Chất lượng thu và ước lượng | So BER R0/R1/R2 trên cùng I/Q cho từng ca phù hợp. G6 thử offset 0, 8, 16 và tap khác delay. Đúng offset/delay trên fixture sạch. Dung sai Doppler/gain chốt bằng reference fixed-point trước khi đo board |
| N5 | Timing, tài nguyên, hiệu năng | Báo cáo Quartus post-fit ở **50 MHz**: LE, RAM, bộ nhân, slack. Ghi riêng chu kỳ TX/RX của FPGA, thời gian UART mỗi chiều, thời gian chạy mô hình kênh trên PC và tổng thời gian/frame |
| N6 | Tái lập | Lưu profile, seed, SNR, tap, `frame_id`, phiên bản code/bitstream, trạng thái, bộ đếm. BER = tổng lỗi / tổng bit hợp lệ. Đếm riêng frame lỗi transport, sync, CSI, CG. Không có bit hợp lệ thì BER hiển thị **Không có dữ liệu** |
| N7 | Dễ hiểu khi trình bày | Từ màn hình demo, người xem biết ai sinh bit (FPGA), ai mô phỏng kênh (PC), ai khôi phục bit (FPGA), đường JTAG và hai chiều dữ liệu trên cùng COM. Đối chiếu một frame từ màn hình tới CSV/JSON bằng ID |

## 6. Thuật toán

### 6.1. Biến đổi

Quy ước `Xdd[m,k]`: `m` là delay, `k` là Doppler. Mô hình float dùng biến đổi unitary và viết cả hai đường:

- Đầy đủ: TX = ISFFT rồi IFFT `M` điểm mỗi cột; RX = FFT `M` điểm rồi SFFT.
- Rút gọn: với xung chữ nhật và không xử lý gì trong miền TF, TX chỉ cần `M` phép IFFT `N` điểm theo trục Doppler; RX dùng `M` phép FFT `N` điểm.

RTL dùng đường rút gọn với một `fft_row_core` chung cho TX và RX. Chỉ chọn đường rút gọn sau khi G1 chứng minh hai đường khớp nhau. Không thêm mask hay xử lý TF rồi vẫn giữ đường rút gọn khi chưa kiểm lại.

### 6.2. Mô hình kênh trên PC

`model/channel.py` chạy trên cùng PC, được `host/bridge.py` gọi sau mỗi `READ_TX`.

```text
y[t] = Σp hp · exp(j·2π·fp·t/Fs) · x[t − dp] + w[t]
```

- Tối đa 4 tap, `delay_samples` nguyên, `max(dp) ≤ Lcp` trong các ca chuẩn. Doppler không cần trùng bin.
- SNR đo trên phần dữ liệu sạch sau kênh, có CP, trước khi cộng nhiễu.
- Cửa sổ RX luôn dài `Lburst + 32`, burst lệch `s` mẫu với `0 ≤ s ≤ 16`.
- Thứ tự ca thử: identity → AWGN → đa đường tĩnh → đa đường có Doppler. Các fixture chuẩn nằm trong PLAN mục 7.3.

### 6.3. Detector và ước lượng kênh

| Chế độ | Nguồn CSI | Mục đích |
|---|---|---|
| R0 | Không có, bypass detector | Kiểm transform, CP, slicer, BER với identity/AWGN |
| R1 | PC gửi tap thật qua `SET_CSI` | Kiểm detector LMMSE-CG trên đa đường |
| R2 | `channel_estimator` trên FPGA từ training | Board tự đồng bộ và ước lượng, PC không gửi tap |

- Detector giải `(HᴴH + λI) x̂ = Hᴴ y_DD` bằng Conjugate Gradient, áp dụng `H` và `Hᴴ` dưới dạng toán tử từ danh sách tap. Không lưu ma trận kênh đặc trong FPGA.
- Training là 16 xung thực biên độ 0,5 cách nhau 256 mẫu trong 4.096 mẫu. Từ đó ước lượng timing, delay, Doppler (`|f| < 3.906,25 Hz`) và gain.
- Giới hạn estimator hiện tại: mỗi delay nguyên có tối đa một tap, tap gần như không đổi trong burst.

FFT + slicer một mình chưa phải receiver OTFS đầy đủ cho kênh Doppler lớn. Vì vậy R0 chỉ dùng cho identity/AWGN.

## 7. Giao thức PC ↔ FPGA

- Khung: `COBS(header || payload || crc32_le) || 0x00`. CRC-32/ISO-HDLC, vector kiểm `123456789 → 0xCBF43926`.
- Header 12 byte `<BBHIHH`: `version, opcode, seq, frame_id, payload_len, reserved`. Payload tối đa 520 byte, chunk I/Q tối đa 512 byte.
- Opcode: `HELLO, START_TX, GET_STATUS, READ_TX, BEGIN_RX, WRITE_RX, COMMIT_RX, SET_CSI, START_RX, READ_RESULT, RELEASE, ABORT, READ_TAPS`.
- FSM: `IDLE → MAKE_TX → TX_READY → LOAD_RX → RX_READY → RUN_RX → DONE → IDLE`. Một frame tại một thời điểm.
- Gói lỗi CRC, sai ID hoặc sai offset không đổi trạng thái. PC không tự gửi lại lệnh đổi trạng thái khi chưa rõ lệnh trước đã chạy chưa; dùng `GET_STATUS` hoặc `ABORT`.

Bảng trường, mã trạng thái và payload từng opcode: PLAN mục 6.1.

## 8. Đặc tả từng khối RTL

Khối của G0–G4 có port đầy đủ. Khối của G5–G6 chỉ quy định dữ liệu vào/ra (mục 8.8); port chi tiết chốt tại mốc đó.

### 8.1. Quy ước chung

- **Clock:** một miền `clk` 50 MHz cho mọi khối. UART dùng bộ đếm chia, không dùng clock riêng.
- **Reset:** `rst` đồng bộ, mức 1, từ `reset_sync`. Sau reset: mọi `m_valid=0`, bộ đếm về 0, FSM về trạng thái nghỉ.
- **Stream:** đầu vào `s_valid, s_ready, s_data, s_sof, s_eof`; đầu ra `m_*` cùng tên. Truyền một từ khi `valid && ready`. Khi `valid=1, ready=0`, giữ nguyên `valid`, `data`, `sof`, `eof`. `m_valid` không được phụ thuộc tổ hợp vào `m_ready`. `sof` ở từ đầu frame (hoặc đầu hàng với FFT), `eof` ở từ cuối.
- **Lệnh:** `start` là xung 1 chu kỳ, chỉ có hiệu lực khi `busy=0`. `busy=1` từ chu kỳ sau `start` đến chu kỳ có xung `done`.
- **RAM:** đồng bộ, đọc trễ đúng 1 chu kỳ. Không đọc và ghi cùng địa chỉ trong một chu kỳ.
- **Bộ đếm** lỗi, clipping, chu kỳ: 32 bit không dấu, bão hòa ở `0xFFFFFFFF`.

| Kiểu từ | Bit | Bố cục | Định dạng |
|---|---:|---|---|
| `iq16` | 32 | `{Q[15:0], I[15:0]}` | signed Q2.14, giống trên dây |
| `iq24` | 48 | `{Q[23:0], I[23:0]}` | signed W24 F18 (Q6.18), dùng trong lưới và FFT |
| `bitpair` | 2 | `{bQ, bI}` | `bI` là bit PRBS ra trước |

Đổi `iq16 → iq24`: mở rộng dấu rồi dịch trái 4 bit, không mất thông tin. Đổi `iq24 → iq16`: chỉ trong `iq_quant` (mục 8.5).

Tham số tổng hợp: `M`, `N`, `LCP`, `TRAIN_EN` (0/1), `TRAIN_LEN=4096`. Đại lượng suy ra:

| Đại lượng | Công thức | P0 | P0 + training | P2 | P2 + training |
|---|---|---:|---:|---:|---:|
| `MN` | `M*N` | 128 | 128 | 4.096 | 4.096 |
| `LDATA` | `N*(M+LCP)` | 144 | 144 | 4.608 | 4.608 |
| `LBURST` | `train*TRAIN_LEN + LDATA` | 144 | 4.240 | 4.608 | 8.704 |
| `LRX` | `LBURST + 32` | 176 | 4.272 | 4.640 | 8.736 |

`train` là cờ `START_TX.flags[0]` của frame đang chạy. RAM được cấp theo trường hợp lớn nhất mà `TRAIN_EN` cho phép. Build G4 dùng `TRAIN_EN=0`. Độ rộng địa chỉ là `$clog2(depth)`.

Chỉ số dùng chung, khớp PLAN mục 3:

- Ký hiệu thứ `i` (0..`MN−1`) nằm ở ô `m = i / N`, `k = i % N`, địa chỉ lưới `m*N + k`.
- Sau IFFT, mẫu thời gian `(m, n)` nằm tại cùng địa chỉ `m*N + n`.
- Mẫu burst dữ liệu thứ `t`: `t = n*(M+LCP) + j`. Với `j < LCP`, `m = M−LCP+j` (CP); còn lại `m = j−LCP`.

### 8.2. Cây module

```text
de2_115_top
├─ reset_sync
├─ uart_rx → byte_fifo (RX) → packet_endpoint ─┐   (cobs_dec, cobs_enc, crc32 bên trong)
├─ uart_tx ← byte_fifo (TX) ← packet_endpoint  │
├─ frame_ctrl (build G4+) ◄────────────────────┘   hoặc loopback_selftest (build G3)
├─ dac_playback (nghe bus đọc tx_ram và bus ghi rx_ram → DAC R2R trên JP5)
└─ otfs_core
   ├─ TX: prbs32 ─┬→ qpsk_mapper → grid_ram ⇄ otfs_tx ⇄ fft_row_core
   │              └→ ref_bit_ram
   │      [training_gen] + cp_insert → iq_quant → tx_ram
   ├─ RX: rx_ram → cp_remove → grid_ram ⇄ [cg_solver, G5]
   │      → otfs_rx ⇄ fft_row_core → qpsk_demapper → ber_counter (← ref_bit_ram)
   ├─ fft_arbiter, perf_counters
   └─ [G6] frame_sync, channel_estimator, tap_ram
```

Vì chỉ một frame chạy tại một thời điểm và TX xong trước khi RX bắt đầu, `grid_ram` và `fft_row_core` dùng chung cho TX và RX (đề xuất). `tx_ram`, `rx_ram`, `ref_bit_ram` tách riêng để PC còn đọc TX và BER còn so với bit gốc. Cả bốn RAM là các instance của module chung `frame_ram.v` (tham số độ sâu, độ rộng). `otfs_core.v` và `iq_quant.v` là file mới so với PLAN mục 5.

### 8.3. Board và reset

#### `de2_115_top`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `CLOCK_50` | in | 1 | 50 MHz, `PIN_Y2` |
| `KEY[0]` | in | 1 | reset, mức 0, `PIN_M23` |
| `KEY[1]` | in | 1 | build G3: bắt đầu self-test, mức 0. Chân theo QSF Terasic |
| `UART_RXD` | in | 1 | `PIN_G12` |
| `UART_TXD` | out | 1 | `PIN_G9` |
| `LEDG[8:0]`, `LEDR[17:0]` | out | 27 | trạng thái, bảng dưới |
| `GPIO[3:0]` | out | 4 | điểm đo scope trên JP5, 3,3 V: `[0]` `core_tx_busy` (`PIN_AB22`), `[1]` `core_rx_busy` (`PIN_AC15`), `[2]` bản sao `UART_TXD` (`PIN_AB21`), `[3]` bản sao `UART_RXD` (`PIN_Y17`) |
| `SW[0]` | in | 1 | chọn sóng cho DAC: 0 = trước kênh, 1 = sau kênh, `PIN_AB28` |
| `DAC[7:0]` | out | 8 | mã DAC R2R 8 bit trên JP5 chân 13–20 (`GPIO[17:10]`), bit 0 ở chân 13: `PIN_AC19`, `AF16`, `AD19`, `AF15`, `AF24`, `AE21`, `AF25`, `AC22` |
| `DAC_SYNC` | out | 1 | trigger scope, JP5 chân 5 (`GPIO[4]`), `PIN_AC21` |

Tham số: `PROFILE_ID` (0 hoặc 2), `SELFTEST` (1 = build G3 dùng `loopback_selftest` thay `frame_ctrl` và UART). Không dùng RTS/CTS.

| LED | Ý nghĩa (đề xuất) |
|---|---|
| `LEDG[0]` | nhịp tim 1 Hz, chứng tỏ clock và reset chạy |
| `LEDG[3:1]` | mã trạng thái `frame_ctrl` (0–7) |
| `LEDG[4]` | `otfs_core` đang bận |
| `LEDG[5]` | build G3: self-test xong và đạt |
| `LEDR[0]` | đã có lỗi đường truyền từ lúc reset (giữ đến reset) |
| `LEDR[1]` | frame gần nhất có `bit_errors ≠ 0` |
| `LEDR[2]` | frame gần nhất có clipping TX hoặc RX |

#### `dac_playback`

Phát lặp thành phần I của frame gần nhất ra DAC để xem trên oscilloscope. Khối chỉ nghe các bus có sẵn ở top, không điều khiển tín hiệu nào của đường xử lý. Tham số `LDATA = N*(M+LCP)`, `TXAW`, `RXAW`, `STEP = 25` (2 MS/s), `GAP = 16`.

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `sel_async` | in | 1 | `SW[0]`, bất đồng bộ, qua 2 flip-flop |
| `state` | in | 3 | trạng thái `frame_ctrl`, bằng 0 ở build `SELFTEST=1` |
| `tx_len` | in | 16 | số mẫu của burst TX |
| `txr_addr`, `txr_rdata` | in | `TXAW`/32 | bus đọc `tx_ram`, dữ liệu trễ 1 chu kỳ |
| `rxw_we`, `rxw_addr`, `rxw_wdata` | in | 1/`RXAW`/32 | bus ghi `rx_ram` |
| `dac` | out | 8 | `{~I[15], I[14:8]}`, mức 0 là mã 128 |
| `sync` | out | 1 | mức 1 trong `LDATA` mẫu dữ liệu, sườn lên ở mẫu đầu |

- Chép sóng "trước" khi PC đọc TX (`TX_READY`), sóng "sau" khi PC ghi RX (`LOAD_RX`). Cửa sổ chép là `[tx_len − LDATA, tx_len)`, không gồm training và 32 mẫu đuôi của RX.
- Cửa sổ "sau" không bù offset của kênh. Đo với offset 0.
- Mỗi vòng gồm `LDATA` mẫu dữ liệu và `GAP` mẫu mã 128. P0: 4.000 chu kỳ, 80 µs.
- Từ reset đến khi nhận đủ frame RX đầu tiên, và ở build `SELFTEST=1`: phát răng cưa 0–255, mỗi mã `STEP` chu kỳ, `sync = 1` ở mã 0–127.

#### `reset_sync`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `clk` | in | 1 | 50 MHz |
| `rst_n_async` | in | 1 | `KEY[0]` |
| `rst` | out | 1 | mức 1. Bật ngay khi `rst_n_async=0`, nhả sau 2 cạnh lên của `clk` |

### 8.4. Đường truyền UART

#### `uart_rx`

Tham số `CLK_HZ=50_000_000`, `BAUD=115200`, suy ra `DIV=434` chu kỳ/bit.

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `rxd` | in | 1 | chân `UART_RXD`, bất đồng bộ |
| `m_valid` | out | 1 | xung 1 chu kỳ khi nhận xong 1 byte |
| `m_data` | out | 8 | byte nhận, bit 0 đến trước |
| `frame_err` | out | 1 | xung khi stop bit bằng 0; byte đó bị bỏ |

- `rxd` qua 2 flip-flop đồng bộ. Phát hiện cạnh xuống, kiểm lại start bit ở giữa bit (217 chu kỳ), lấy mẫu từng bit ở giữa bit.
- Không có `m_ready`: phía nhận phải nhận mọi byte (`byte_fifo`).
- Kiểm: chuỗi `00 FF 55 AA` ở baud lệch ±2%, byte liền nhau không khoảng nghỉ, stop bit sai.

#### `uart_tx`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `s_valid`, `s_ready`, `s_data[7:0]` | in/out/in | 1/1/8 | byte cần phát. `s_ready=1` khi rảnh |
| `txd` | out | 1 | chân `UART_TXD`, nghỉ ở mức 1 |

Khung 8N1: start 0, 8 bit dữ liệu bit 0 trước, stop 1. Byte kế tiếp được phát ngay sau stop bit.

#### `byte_fifo`

Tham số `DEPTH=1024` cho cả hai chiều.

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `s_valid`, `s_ready`, `s_data[7:0]` | in/out/in | | ghi. `s_ready=0` khi đầy |
| `m_valid`, `m_ready`, `m_data[7:0]` | out/in/out | | đọc, kiểu first-word-fall-through |
| `overflow` | out | 1 | xung khi `s_valid=1` lúc đầy; byte bị bỏ |
| `level` | out | 11 | số byte đang chứa |

PC chỉ gửi request tiếp sau khi nhận response, nên một gói tối đa khoảng 540 byte sau COBS luôn vừa FIFO RX.

#### `crc32`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `clear` | in | 1 | đặt trạng thái `0xFFFFFFFF` |
| `en`, `data[7:0]` | in | 1/8 | nạp 1 byte |
| `crc` | out | 32 | CRC của các byte đã nạp, hợp lệ ở chu kỳ sau `en` |

CRC-32/ISO-HDLC: đa thức đảo `0xEDB88320`, init `0xFFFFFFFF`, xorout `0xFFFFFFFF`, xử lý bit 0 trước. Kiểm: ASCII `123456789 → 0xCBF43926`.

#### `cobs_dec` (trong `cobs_codec.v`)

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `s_valid`, `s_ready`, `s_data[7:0]` | in/out/in | | byte đã mã hóa, gồm delimiter `0x00` |
| `m_valid`, `m_ready`, `m_data[7:0]` | out/in/out | | byte đã giải mã |
| `end_valid` | out | 1 | xung khi gặp delimiter kết thúc một khung không rỗng |
| `end_err` | out | 1 | cùng chu kỳ `end_valid`: khung sai cấu trúc COBS |

Hai `0x00` liền nhau tạo khung rỗng; bỏ qua, không phát `end_valid`.

#### `cobs_enc` (trong `cobs_codec.v`)

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `s_valid`, `s_ready`, `s_data[7:0]`, `s_last` | in/out/in/in | | byte thô của một gói, `s_last` ở byte cuối |
| `m_valid`, `m_ready`, `m_data[7:0]` | out/in/out | | byte đã mã hóa, kết thúc bằng đúng một `0x00` |

Bộ đệm nội bộ 254 byte. Kiểm với vector từ `host/protocol.py`: `[]`, `[00]`, `[11 22 00 33]`, 254 và 255 byte khác 0.

#### `packet_endpoint`

Gồm `cobs_dec`, `crc32`, bộ đệm request 1.024 byte, bộ tạo header, `cobs_enc`. Tham số `MAX_PAYLOAD=520`, `TIMEOUT_CYC=500_000` (10 ms).

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `s_valid`, `s_ready`, `s_data[7:0]` | in/out/in | | byte từ FIFO RX |
| `m_valid`, `m_ready`, `m_data[7:0]` | out/in/out | | byte ra FIFO TX |
| `req_valid` | out | 1 | có request hợp lệ, giữ đến `req_ack` |
| `req_ack` | in | 1 | xung: `frame_ctrl` xử lý xong, giải phóng bộ đệm |
| `req_opcode` | out | 8 | |
| `req_seq` | out | 16 | |
| `req_frame_id` | out | 32 | |
| `req_len` | out | 16 | số byte payload |
| `pl_raddr` | in | 10 | địa chỉ byte trong payload, 0 là byte đầu |
| `pl_rdata` | out | 8 | trễ 1 chu kỳ |
| `rsp_start` | in | 1 | xung, chốt các trường `rsp_*` |
| `rsp_opcode` | in | 8 | `req_opcode | 0x80` |
| `rsp_seq`, `rsp_frame_id` | in | 16/32 | echo từ request |
| `rsp_len` | in | 16 | số byte payload response, gồm byte status |
| `rb_valid`, `rb_ready`, `rb_data[7:0]`, `rb_last` | in/out/in/in | | đúng `rsp_len` byte payload response |
| `rsp_busy` | out | 1 | 1 từ `rsp_start` đến khi `0x00` cuối vào FIFO TX |
| `err_pulse` | out | 1 | xung mỗi gói bị bỏ |
| `err_code` | out | 3 | 1 COBS, 2 độ dài, 3 CRC, 4 version/reserved, 5 timeout, 6 tràn bộ đệm |

Nhận gói khi đủ mọi điều kiện, nếu không thì bỏ gói, phát `err_pulse` và không phát `req_valid`:

1. Độ dài sau giải mã `L` thỏa `16 ≤ L ≤ 12 + 520 + 4`.
2. `payload_len == L − 16`.
3. CRC của `L − 4` byte đầu bằng 4 byte cuối (little-endian).
4. `version == 1` và `reserved == 0`.

Hành vi khác:

- Trong lúc `req_valid=1`, giữ `s_ready=0`. Byte mới chờ trong FIFO.
- Khung đang nhận dở mà không có byte mới trong `TIMEOUT_CYC` chu kỳ thì bị bỏ (đề xuất). Khi host timeout, host gửi một byte `0x00` để xóa khung dở rồi hỏi `GET_STATUS`.
- Response trên dây: header 12 byte `<BBHIHH` = `(1, rsp_opcode, rsp_seq, rsp_frame_id, rsp_len, 0)`, rồi `rsp_len` byte từ `rb_*`, rồi CRC little-endian, tất cả qua `cobs_enc`.

Kiểm: CRC sai, độ dài sai, version sai, khung cắt ngang rồi timeout. Mỗi ca không phát `req_valid`, phát đúng `err_code`, và gói hợp lệ ngay sau đó vẫn được nhận.

#### `frame_ctrl`

Chuyển request thành lệnh cho `otfs_core` và tạo response. Bảng payload từng opcode: PLAN mục 6.1.

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `req_*`, `pl_*`, `rsp_*`, `rb_*` | | | đối xứng với `packet_endpoint` |
| port điều khiển `otfs_core` | | | đối xứng với bảng `otfs_core` (mục 8.5) |
| `link_err_in` | in | 1 | OR của `packet_endpoint.err_pulse`, `byte_fifo.overflow`, `uart_rx.frame_err` |
| `state` | out | 3 | `IDLE=0, MAKE_TX=1, TX_READY=2, LOAD_RX=3, RX_READY=4, RUN_RX=5, DONE=7` |
| `link_errors` | out | 32 | số lần `link_err_in`, xóa khi reset |

Thanh ghi: `active_frame_id`, `train` (từ `START_TX.flags[0]`), `tx_bytes`, `rx_count` (số mẫu từ `BEGIN_RX`), `rx_written` (byte), `timing`, `csi_loaded`.

Thứ tự kiểm mỗi request (đề xuất). Lỗi đầu tiên gặp quyết định status, và request lỗi không đổi thanh ghi nào:

1. Opcode lạ → `BAD_ARG`.
2. Quy tắc `frame_id` sai → `BAD_FRAME_ID`. `HELLO`, `GET_STATUS`, `ABORT` cần `frame_id=0`. `START_TX` cần `frame_id≠0`. Các lệnh còn lại cần `frame_id == active_frame_id`.
3. Lõi đang chạy (`MAKE_TX`, `RUN_RX`) và lệnh cần trạng thái khác → `BUSY`. Sai trạng thái trong các trường hợp khác → `BAD_STATE`.
4. Tham số sai → `BAD_ARG` hoặc `BAD_OFFSET` theo bảng dưới.

| Opcode | Trạng thái cần | Kiểm tham số | Hành động |
|---|---|---|---|
| `HELLO` | bất kỳ | — | trả `PROFILE_ID, caps, M, N, LCP, 2000000` |
| `START_TX` | `IDLE` | `seed≠0`; `flags[7:1]=0`; `flags[0]=1` cần `TRAIN_EN=1` | lưu ID, `tx_start`, sang `MAKE_TX`, trả OK ngay. Khi `tx_done` sang `TX_READY`, `tx_bytes=4*tx_len` |
| `GET_STATUS` | bất kỳ | — | trả trạng thái, ID, `tx_bytes`, `rx_written`, `link_errors` |
| `READ_TX` | `TX_READY` | `offset%4=0`, `length%4=0`, `4≤length≤512`, `offset+length≤tx_bytes`, sai → `BAD_OFFSET` | đọc `tx_ram` từ mẫu `offset/4`, gửi `I_lo,I_hi,Q_lo,Q_hi` |
| `BEGIN_RX` | `TX_READY` | `sample_count == tx_len+32`; `timing≤16`, hoặc `0xFFFF` khi `train=1` và `caps[0]=1` | lưu, `rx_written=0`, sang `LOAD_RX` |
| `WRITE_RX` | `LOAD_RX` | `offset == rx_written`; `4≤len≤512`, `len%4=0`; `offset+len≤4*sample_count`, sai → `BAD_OFFSET` | ghi `rx_ram` từ mẫu `offset/4`, cộng `rx_written`, trả `next_offset` |
| `COMMIT_RX` | `LOAD_RX` | `rx_written == 4*sample_count`, sai → `BAD_STATE` (đề xuất) | sang `RX_READY` |
| `SET_CSI` | `RX_READY` | `caps[2]=1`; `count=1..4`; `req_len == 1+12*count` | ghi `tap_ram`, `csi_loaded=1` |
| `START_RX` | `RX_READY` | mode có trong `caps` (mode 0 luôn có); mode 1 cần `csi_loaded`; mode 2 cần `train=1`; mode ≥1 cần `λ>0`, `max_iters=1..16` | `rx_start`, sang `RUN_RX`. Khi `rx_done` sang `DONE` |
| `READ_RESULT` | `DONE` | — | trả bộ kết quả của `otfs_core` |
| `READ_TAPS` | `DONE` | — | trả `tap_count` và bảng tap; mode 0 trả `count=0` |
| `RELEASE` | `DONE` | — | `active_frame_id=0`, sang `IDLE` |
| `ABORT` | bất kỳ | — | `core_abort`, xóa thanh ghi frame, sang `IDLE` |

Response lỗi có `rsp_len=1`, chỉ chứa status. `caps` của build G4 bằng 0.

Kiểm: mỗi ô "kiểm tham số" có một ca sai. Sau mỗi ca, `state` và `active_frame_id` không đổi. Có ca hai frame liên tiếp, và ca `ABORT` giữa `LOAD_RX` rồi chạy frame mới.

#### `loopback_selftest` (build G3)

Thay `frame_ctrl` để kiểm TX → RX không qua UART. Tham số `FRAMES=4000` (≥ 3.907 frame P0 = 10⁶ bit), `SEED0=0x12345678`.

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `go` | in | 1 | cạnh xuống của `KEY[1]` |
| port điều khiển `otfs_core` | | | như `frame_ctrl` |
| `busy`, `pass` | out | 1 | `pass = (frames_done==FRAMES && errors_total==0)` |
| `frames_done`, `bits_total`, `errors_total` | out | 32 | cộng dồn, đọc bằng SignalTap hoặc In-System Sources & Probes |

Mỗi frame `j`:

1. `tx_start` với seed `SEED0 + j`, bỏ qua seed 0.
2. Chép `tx_len` mẫu từ `tx_ram` sang `rx_ram` cùng địa chỉ, rồi ghi thêm 32 mẫu 0.
3. `rx_start` với mode 0, timing 0.
4. Cộng `bits_checked` và `bit_errors` vào tổng.

### 8.5. Lõi xử lý `otfs_core`

Tham số `M, N, LCP, TRAIN_EN`. Đây là ranh giới giữa bộ điều khiển (`frame_ctrl` hoặc `loopback_selftest`) và đường tín hiệu.

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `core_abort` | in | 1 | xung: dừng mọi khối con, về nghỉ trong ≤ 4 chu kỳ |
| `tx_start`, `tx_seed`, `tx_train` | in | 1/32/1 | bắt đầu TX |
| `tx_busy`, `tx_done` | out | 1 | |
| `tx_len` | out | 16 | số mẫu đã ghi vào `tx_ram` (`LBURST`) |
| `txr_addr`, `txr_rdata` | in/out | AW/32 | cổng đọc `tx_ram` (`iq16`), chỉ dùng khi `tx_busy=0` |
| `rxw_we`, `rxw_addr`, `rxw_wdata` | in | 1/AW/32 | cổng ghi `rx_ram` (`iq16`) |
| `rx_start`, `rx_mode`, `rx_timing`, `rx_train` | in | 1/2/16/1 | bắt đầu RX. `rx_mode` 0 bypass, 1 CSI host, 2 CSI FPGA |
| `rx_max_iters`, `rx_lambda_q16` | in | 8/32 | cho mode 1/2 |
| `rx_busy`, `rx_done` | out | 1 | |
| `csi_we`, `csi_idx`, `csi_wdata` | in | 1/2/80 | ghi tap: `{Q[15:0], I[15:0], phase_inc[31:0], delay[15:0]}` |
| `csi_count` | in | 3 | số tap host đã nạp |
| `tap_raddr`, `tap_rdata`, `tap_count` | in/out/out | 2/80/8 | đọc bảng tap đã dùng, cho `READ_TAPS` |
| `bits_checked`, `bit_errors` | out | 32 | của frame vừa chạy |
| `tx_cycles`, `rx_cycles` | out | 32 | |
| `clip_tx`, `clip_rx` | out | 32 | |
| `flags` | out | 32 | bit 0 `SYNC_FAIL`, 1 `CSI_FAIL`, 2 `CG_FAIL`, 3 `TAP_TRUNCATED` |
| `cg_iters` | out | 8 | |
| `sync_offset` | out | 16 | offset dùng, `0xFFFF` nếu sync lỗi |
| `inject_err` | in | 1 | debug: đảo `bI` của ký hiệu 0 tại đầu vào `ber_counter` |

Mọi đầu ra kết quả giữ nguyên từ `rx_done` đến `tx_start` hoặc `core_abort` kế tiếp.

**Trình tự TX** khi `tx_start`:

1. Xóa bộ đếm của frame.
2. `prbs32 → qpsk_mapper` ghi `MN` ký hiệu vào `grid_ram`, đồng thời ghi `ref_bit_ram`.
3. `otfs_tx` biến đổi tại chỗ.
4. Nếu `tx_train=1`, `training_gen` ghi 4.096 mẫu đầu `tx_ram`.
5. `cp_insert → iq_quant` ghi `LDATA` mẫu tiếp theo.
6. Phát `tx_done`.

**Trình tự RX** khi `rx_start`:

1. Nếu `rx_timing=0xFFFF`: `frame_sync` tìm offset. Nếu mode 2: `channel_estimator` ghi `tap_ram`. Lỗi thì đặt cờ và nhảy tới bước 6.
2. `cp_remove` từ `data_start = timing (hoặc sync_offset) + rx_train*4096`.
3. Mode 1/2: `cg_solver` giải trên lưới delay-time và ghi nghiệm vào lưới. Lỗi thì đặt `CG_FAIL` và nhảy tới bước 6.
4. `otfs_rx` biến đổi tại chỗ. Ở mode 1/2 kết quả là `x̂`.
5. `qpsk_demapper → ber_counter`.
6. Phát `rx_done`.

Frame có cờ lỗi trả `bits_checked = bit_errors = 0`.

Mode 1 đặt `CSI_FAIL` ngay khi `rx_start` nếu `csi_count` ngoài 1..4, có tap chưa nạp, hoặc có tap `delay > LCP`. `rx_mode`, `rx_max_iters`, `rx_lambda_q16` giữ nguyên đến `rx_done`.

#### `prbs32`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `start`, `seed` | in | 1/32 | nạp seed khác 0 |
| `busy`, `done` | out | 1 | |
| `m_valid`, `m_ready`, `m_data[1:0]`, `m_sof`, `m_eof` | out/in/out/out/out | | `bitpair`, đúng `MN` từ |
| `m_index` | out | `$clog2(MN)` | chỉ số ký hiệu `i` |

Mỗi lần truyền: `bI = s[0]`, `s = step(s)`, `bQ = s[0]`, `s = step(s)`, với `step(s) = (s >> 1) ^ (s[0] ? 0x80200003 : 0)`. Trạng thái chỉ đổi khi truyền thành công. Kiểm: 8 cặp đầu với seed `0x12345678` khớp `model/prbs.py`.

#### `ref_bit_ram`

Độ sâu `MN`, rộng 2 bit. Cổng ghi (`we`, `waddr`, `wdata`) nhận `(m_index, m_data)` mỗi lần `prbs32` truyền. Cổng đọc (`raddr`, `rdata`) phục vụ `ber_counter`. Nội dung giữ đến `tx_start` kế tiếp.

#### `qpsk_mapper`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `s_valid`, `s_ready`, `s_data[1:0]`, `s_index` | in/out/in/in | | `bitpair` và chỉ số từ `prbs32` |
| `m_valid`, `m_ready`, `m_data[47:0]`, `m_index` | out/in/out/out | | `iq24` |

`I = bI ? −131072 : +131072`, `Q = bQ ? −131072 : +131072` (±0,5 ở F18, tương đương ±8192 ở Q2.14). Trễ 1 chu kỳ. Đầu ra ghi `grid_ram[m_index]`. Kiểm: đủ 4 cặp `00, 01, 10, 11`.

#### `grid_ram`

Độ sâu `MN`, rộng 48 bit (`iq24`), hai cổng: cổng A đọc/ghi, cổng B đọc. Chủ sở hữu theo thứ tự thời gian: mapper → `otfs_tx` → `cp_insert` → `cp_remove` → (`cg_solver`) → `otfs_rx` → `qpsk_demapper`. Do bộ điều khiển trong `otfs_core` chọn mux; không có hai khối dùng cùng lúc.

#### `fft_row_core`

Tham số `N`, dữ liệu W24 F18, hệ số twiddle W18 F16.

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `inverse` | in | 1 | chốt tại từ có `s_sof`. 1 = IFFT |
| `s_valid`, `s_ready`, `s_data[47:0]`, `s_sof`, `s_eof` | in/out/in/in/in | | đúng `N` mẫu một hàng, thứ tự tự nhiên |
| `m_valid`, `m_ready`, `m_data[47:0]`, `m_sof`, `m_eof` | out/in/out/out/out | | `N` mẫu kết quả, thứ tự tự nhiên |
| `sat_pulse` | out | 1 | xung mỗi lần bão hòa nội bộ |

- `Y[k] = (1/√N) · Σn x[n] · exp(∓j·2π·k·n/N)`: dấu − cho FFT, + cho IFFT.
- Làm tròn half-even, bão hòa ở W24.
- Cách chia scale giữa các tầng do người viết core chọn, khóa trong `model/fixed.py` tại G2. Hợp đồng bên ngoài là unitary.
- Không có `fftshift`.
- Trễ mỗi hàng đo và ghi ở G2. Ngân sách P0: cả lượt TX (`M` hàng) ≤ 10.000 chu kỳ (đề xuất), rất nhỏ so với 50 ms UART.

Kiểm: impulse, DC, tone, dữ liệu ngẫu nhiên khớp từng bit với reference fixed, có stall ở `s_sof`/`s_eof` và giữa hàng.

#### `fft_arbiter`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `sel` | in | 1 | 0 = `otfs_tx`, 1 = `otfs_rx`. Chỉ đổi khi core rảnh |
| `c0_*`, `c1_*` | | | hai bộ stream của hai client |
| `f_*` | | | stream nối `fft_row_core` |

Mux thuần. Client không được chọn thấy `ready=0` và `valid=0`.

#### `otfs_tx`, `otfs_rx`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `start`, `busy`, `done` | | 1 | |
| cổng `grid_ram` | | | đọc hàng, ghi lại tại chỗ |
| stream tới/từ `fft_arbiter` | | 48 | |

Với `m = 0..M−1`: đọc `grid[m*N + 0..N−1]`, đưa qua core (`inverse=1` ở TX, 0 ở RX), ghi kết quả về đúng các địa chỉ đó. `dd_addr.v` chứa các hàm tổ hợp tính địa chỉ ở mục 8.1, dùng chung cho mọi khối.

#### `cp_insert`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `start`, `busy`, `done` | | 1 | |
| `g_raddr`, `g_rdata` | out/in | `$clog2(MN)`/48 | đọc `grid_ram` |
| `m_valid`, `m_ready`, `m_data[47:0]`, `m_sof`, `m_eof` | | | `LDATA` mẫu `iq24` |

Với `n = 0..N−1`: xuất `m = M−LCP..M−1` (CP), rồi `m = 0..M−1`. Địa chỉ đọc là `m*N + n`.

#### `iq_quant`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `s_*` | in | 48 | `iq24` |
| `m_*` | out | 32 | `iq16` |
| `clip_pulse` | out | 1 | xung khi I hoặc Q bị bão hòa |

Mỗi thành phần: bỏ 4 bit thấp với làm tròn half-even, rồi bão hòa về `[−32768, 32767]`. Trễ 1 chu kỳ. Kiểm: các giá trị biên ±2, ±(2 − 2⁻¹⁴), các điểm giữa `x.5` LSB.

#### `training_gen`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `start`, `busy`, `done` | | 1 | |
| `m_valid`, `m_ready`, `m_data[31:0]`, `m_sof`, `m_eof` | | | 4.096 mẫu `iq16` |

Mẫu `t = r*256` (`r = 0..15`) có `I = 8192` (0,5), `Q = 0`. Mọi mẫu khác bằng 0. Chỉ dùng khi `tx_train=1`.

#### `tx_ram`, `rx_ram`

| RAM | Độ sâu | Rộng | Cổng ghi | Cổng đọc |
|---|---|---:|---|---|
| `tx_ram` | `LBURST` lớn nhất | 32 | đường TX, địa chỉ tăng dần từ 0 | `frame_ctrl` (`READ_TX`) hoặc self-test |
| `rx_ram` | `LRX` lớn nhất | 32 | `frame_ctrl` (`WRITE_RX`) hoặc self-test | `cp_remove`, `frame_sync`, `channel_estimator` |

Cả hai chứa `iq16` theo thứ tự thời gian, địa chỉ = chỉ số mẫu.

#### `cp_remove`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `start`, `busy`, `done` | | 1 | |
| `data_start` | in | 16 | chỉ số mẫu đầu dữ liệu trong `rx_ram` |
| `r_raddr`, `r_rdata` | out/in | AW/32 | đọc `rx_ram` |
| `g_we`, `g_waddr`, `g_wdata` | out | 1/`$clog2(MN)`/48 | ghi `grid_ram` |

Với mỗi `n`, `m`: đọc `rx_ram[data_start + n*(M+LCP) + LCP + m]`, đổi sang `iq24`, ghi `grid[m*N + n]`. Bỏ qua mẫu CP. Điều kiện `data_start + LDATA ≤ LRX` luôn đúng khi `timing ≤ 16`.

#### `qpsk_demapper`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `start`, `busy`, `done` | | 1 | |
| `g_raddr`, `g_rdata` | out/in | `$clog2(MN)`/48 | đọc lưới (`Y_dd` ở mode 0, `x̂` ở mode 1/2) |
| `m_valid`, `m_ready`, `m_data[1:0]`, `m_index`, `m_sof`, `m_eof` | | | `bitpair` theo `i = 0..MN−1` |

`bI = (I < 0)`, `bQ = (Q < 0)`. Giá trị đúng bằng 0 cho bit 0.

#### `ber_counter`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `clear` | in | 1 | xóa tại `tx_start` |
| `s_valid`, `s_ready`, `s_data[1:0]`, `s_index` | in/out/in/in | | từ `qpsk_demapper` |
| `ref_raddr`, `ref_rdata` | out/in | `$clog2(MN)`/2 | đọc `ref_bit_ram` |
| `inject_err` | in | 1 | đảo `bI` của ký hiệu 0 |
| `frame_ok` | in | 1 | 0 khi frame có cờ lỗi: đầu ra ép về 0 |
| `bits_checked`, `bit_errors` | out | 32 | |

Mỗi ký hiệu: `bits_checked += 2`, `bit_errors += popcount(s_data ^ ref)`. Kiểm: identity → `(256, 0)`, `inject_err=1` → `(256, 1)` ở P0.

#### `perf_counters`

Đầu vào `clear`, `tx_busy`, `rx_busy`, xung clipping từ `iq_quant` và `fft_row_core`. Đầu ra `tx_cycles`, `rx_cycles` (đếm chu kỳ `busy=1`), `clip_tx`, `clip_rx`. Xóa tại `tx_start`. Không đếm thời gian chờ UART.

### 8.6. Ngân sách RAM P0

| RAM | Kích thước P0 (G4, `TRAIN_EN=0`) |
|---|---:|
| `grid_ram` | 128 × 48 bit |
| `tx_ram` | 144 × 32 bit |
| `rx_ram` | 176 × 32 bit |
| `ref_bit_ram` | 128 × 2 bit |
| RAM của `dac_playback` | 288 × 8 bit |
| Bộ đệm request + 2 FIFO | 3 × 1.024 × 8 bit |

Tổng dưới 40 Kbit, khoảng 1% RAM của EP4CE115. P2 xem mục 10.

### 8.7. Kiểm chứng theo khối

Mỗi khối có testbench riêng trong `tb/` trước khi ghép. Testbench dùng vector do `model/make_vectors.py` sinh, so từng từ, và trả mã thoát khác 0 khi assertion sai. Khối có stream phải qua thêm ca stall ngẫu nhiên ở cả hai phía.

### 8.8. Khối G5–G6 (mức giao diện)

Port chi tiết chốt tại G5/G6 sau khi khóa word length, số vòng CG và ngưỡng. Các khối này nằm trong `otfs_core` và không đổi port của `otfs_core` ở mục 8.5.

| Khối | Vào | Ra | Chốt tại |
|---|---|---|---|
| `tap_ram` | ghi từ `SET_CSI` hoặc estimator | ≤ 4 tap × 80 bit `{Q, I, phase_inc, delay}` | G5 |
| `phase_nco` | `phase_inc` u32, chỉ số mẫu `t` | `cos`, `sin` W18 F16 | G5 |
| `chan_apply` (gồm cả `chan_adjoint`, chọn bằng `adj`) | lưới delay-time `MN` phần tử, bảng tap | `C·x` hoặc `Cᴴ·x` trên lưới delay-time | G5 |
| `complex_mac`, `vec_alu`, `fixed_div` | vector, vô hướng | tích vô hướng, axpy, thương | G5 |
| `cg_solver` | lưới delay-time `y_t` sau `cp_remove`, bảng tap, `λ` (Q16.16), `max_iters` | nghiệm `u` vào lưới (`x̂ = FFT(u)`), `cg_iters`, `CG_FAIL` | G5 |
| `frame_sync` | `rx_ram` vùng training (ngưỡng tính trong khối) | `sync_offset` 0..16, `SYNC_FAIL` | G6 |
| `channel_estimator` | `rx_ram` vùng training, `sync_offset` | bảng tap ≤ 4, `tap_count`, `CSI_FAIL`, `TAP_TRUNCATED` | G6 |
| `vec_angle` (CORDIC) | `x`, `y` | góc `atan2(y, x)` u32 (2³² = một vòng), độ dài × 1,646760 | G6 |

Thuật toán: mục 6.3 và PLAN mục 4.3–4.4.

**Ngưỡng đồng bộ (`frame_sync`):** số nguyên, đơn vị LSB iq16, quyết định trùng với `sync()` trong `model/estimator.py`. Với `E(d) = Σ_k |y[256k+d]|²` (k = 0..15) và `W = Σ|y[256k+d]|²` (k = 0..15, d = 64..95), offset là `d` nhỏ nhất trong 0..16 có `16·E(d) > 3·W` và `E(d) > 256`. Không có `d` nào thì `SYNC_FAIL`. `rx_timing=0xFFFF` cần `rx_train=1` và `TRAIN_EN=1`, nếu không cũng `SYNC_FAIL`. Khi `SYNC_FAIL`, `sync_offset = 0xFFFF`.

**Ước lượng kênh (`channel_estimator`):** cùng cách với `estimate()` trong `model/estimator.py`. Với `z_k = y[offset+256k+d]` và `thr = max(3·W, 4096)`:

1. `d` trong 0..LCP là một tap nếu `16·E(d) > thr`. Nhiều hơn 4 thì giữ 4 tap mạnh nhất (bằng nhau thì giữ `d` nhỏ hơn), đặt `TAP_TRUNCATED`, frame vẫn được giải.
2. `c = Σ conj(z_k)·z_{k+1}` (k = 0..14), `phase_inc = round(góc(c)/256)`.
3. `gain = round(Σ z_k·exp(−j·phase_inc·(256k+d)) / 8)`, đơn vị F14.

`CSI_FAIL` khi không có tap, `256·|c| < 15·thr`, `c` đúng nửa vòng, hoặc `gain` không vừa iq16 (điều kiện cuối không có trong model). Khi đó `tap_count = 0`. Mode 2 cần `rx_train=1` và `TRAIN_EN=1`, nếu không cũng `CSI_FAIL`; `rx_timing` là 0..16 hoặc `0xFFFF`.

**Word length vector G5:** `x, r, p, q` dùng `iq24` (W24 F18) như lưới, để dùng chung FFT và `grid_ram`.

**Vị trí detector:** `cg_solver` chạy trước FFT của RX và không dùng FFT. FFT theo Doppler là unitary nên `(HᴴH + λI) x̂ = Hᴴ y_DD` tương đương `(CᴴC + λI) u = Cᴴ y_t` với `x̂ = FFT(u)`, cùng số vòng lặp và cùng nghiệm. Vì vậy `fft_arbiter` chỉ cần hai nguồn. `model/fixed.py` phải theo đúng thứ tự này.

#### `complex_mac`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `conj` | in | 1 | 0: cộng dồn `a·b`. 1: cộng dồn `conj(a)·b` |
| `s_valid`, `s_first`, `s_last` | in | 1 | một cặp mỗi chu kỳ, luôn sẵn sàng nhận. `s_first` mở tổng mới, `s_last` kết thúc |
| `a`, `b` | in | 48 | `{Q, I}`, mỗi thành phần 24 bit có dấu |
| `m_valid` | out | 1 | xung, 2 chu kỳ sau khi nhận `s_last` |
| `m_re`, `m_im` | out | 64 | tổng chính xác, hợp lệ khi `m_valid=1`, `F = F(a) + F(b)` |

Không làm tròn và không bão hòa trong khối. Khối dùng kết quả tự đổi scale. 64 bit chứa được 2^15 cặp bất kỳ.

#### `vec_alu`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `sub`, `k` | in | 1/32 | `m = a + k·b`, hoặc `a − k·b` khi `sub=1`. `k` thực, không dấu, Q16.16 |
| `s_valid`, `a`, `b` | in | 1/48/48 | một từ `iq24` mỗi chu kỳ, luôn sẵn sàng nhận |
| `m_valid`, `m_data` | out | 1/48 | sau 2 chu kỳ, làm tròn half-even một lần rồi bão hòa 24 bit |
| `sat_pulse` | out | 1 | từ vừa ra có bão hòa |

#### `fixed_div`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `start`, `busy`, `done` | in/out/out | 1 | tối đa 33 chu kỳ |
| `num`, `den` | in | 64 | có dấu, cùng scale, `num ≥ 0`. Được chốt khi `start` |
| `q` | out | 32 | `(num·65536) // den`, Q16.16 không dấu, làm tròn xuống |
| `err` | out | 1 | `den ≤ 0` hoặc thương không vừa 32 bit, khi đó `q = 0` |

#### `phase_nco`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `s_valid`, `phase_inc`, `t` | in | 1/32/16 | một góc mỗi chu kỳ, luôn sẵn sàng nhận. `t` tính từ đầu burst, gồm cả training |
| `m_valid`, `m_cos`, `m_sin` | out | 1/18/18 | `cos`, `sin` của `phase_inc·t mod 2^32`, W18 F16, sau 4 chu kỳ |

Bảng 17 điểm cho một phần tư vòng và nội suy tuyến tính, sai số tối đa 80/65536. Quy tắc số nguyên ghi ở đầu `rtl/rx/phase_nco.v`, `model/fixed.py` chép theo từng bit.

#### `chan_apply`

Áp kênh lên lưới delay-time, tức lưới nằm giữa IFFT của TX và FFT của RX. `H = FFT·C·IFFT`, `Hᴴ = FFT·Cᴴ·IFFT` theo hàng.

```text
adj=0: y[m,n] = Σp      w_p(m,n)      · x[(m−d_p) mod M, n]
adj=1: y[m,n] = Σp conj(w_p(m+d_p,n)) · x[(m+d_p) mod M, n]
w_p(m,n) = gain_p · exp(j·phase_inc_p·t),  t = data_start + n(M+LCP) + LCP + (m mod M)
```

CP làm mỗi độ trễ quay vòng trong đúng cột của nó nên không cần lưu mẫu CP. Điều kiện: `delay ≤ LCP`.

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `start`, `busy`, `done` | in/out/out | 1 | |
| `adj`, `data_start`, `tap_count` | in | 1/16/3 | giữ nguyên khi `busy=1`. `data_start` là 0 hoặc 4096, không cộng `sync_offset`. `tap_count=1..4` |
| `tap_raddr`, `tap_rdata` | out/in | 2/80 | đọc `tap_ram` |
| `x_raddr`, `x_rdata` | out/in | `$clog2(MN)`/48 | RAM nguồn `iq24`, khác RAM đích |
| `y_we`, `y_waddr`, `y_wdata` | out | 1/`$clog2(MN)`/48 | RAM đích `iq24` |
| `sat_pulse` | out | 1 | có bão hòa |

Thời gian: `MN·tap_count + 12` chu kỳ. Quy tắc số nguyên ghi ở đầu `rtl/rx/chan_apply.v`.

#### `cg_solver`

| Port | Chiều | Bit | Ý nghĩa |
|---|---|---:|---|
| `start`, `busy`, `done` | in/out/out | 1 | |
| `data_start`, `tap_count` | in | 16/3 | như `chan_apply` |
| `lambda`, `max_iters` | in | 32/8 | Q16.16 không dấu, `max_iters ≥ 1`. Giữ nguyên khi `busy=1` |
| `tap_raddr`, `tap_rdata` | out/in | 2/80 | đọc `tap_ram` |
| `g_raddr`, `g_rdata` | out/in | `$clog2(MN)`/48 | đọc `grid_ram`: `y_t` |
| `g_we`, `g_waddr`, `g_wdata` | out | 1/`$clog2(MN)`/48 | ghi nghiệm `u` đè lên `y_t` |
| `iters` | out | 8 | số vòng đã xong |
| `fail` | out | 1 | `CG_FAIL`: lỗi `fixed_div` hoặc có bão hòa |

Dừng khi `rho_new ≤ rho0 >> 20` (residual dưới khoảng 1/1000), đủ `max_iters`, hoặc lỗi. `rho0 = 0` trả `u = 0`, `iters = 0`, không đặt cờ. Khối chứa 4 RAM `MN × 48` bit (`r, p, q, t`); `u` nằm trong `grid_ram`.

## 9. Giao diện Python (mức hàm)

Mảng là `numpy`. `Profile` có các trường `M, N, LCP, FS=2_000_000` và các đại lượng suy ra ở mục 8.1. Tên hàm là đề xuất. Builder được đổi tên, nhưng không được đổi đầu vào/đầu ra.

| File | Hàm | Vào | Ra |
|---|---|---|---|
| `model/config.py` | `load_profile(name)` | `"p0"` hoặc `"p2"` | `Profile` |
| `model/prbs.py` | `prbs_bits(seed, nbits)` | seed u32 ≠ 0, số bit | `uint8[nbits]` |
| `model/iq.py` | `qpsk_map(bits)` | `uint8[2K]` | `complex128[K]`, ±0,5 |
| | `qpsk_demap(sym)` | `complex[K]` | `uint8[2K]` |
| | `quantize(x)` | `complex[L]` | `(int16[L,2], clip_count)` |
| | `pack_iq(q)` / `unpack_iq(b)` | `int16[L,2]` / `bytes` | `bytes` / `int16[L,2]` |
| `model/otfs.py` | `grid_from_symbols(sym, prof)` | `complex[MN]` | `complex[M,N]`, ô `i → (i//N, i%N)` |
| | `tx_full(xdd, prof)`, `tx_reduced(xdd, prof)` | `complex[M,N]` | `complex[LDATA]` có CP |
| | `rx_full(y, prof, start)`, `rx_reduced(y, prof, start)` | `complex[L]`, chỉ số đầu dữ liệu | `complex[M,N]` |
| `model/channel.py` | `apply_channel(x, taps, snr_db, noise_seed, offset, prof)` | burst `complex[LBURST]`, tap `(delay, doppler_hz, gain)` | `(int16[LBURST+32,2], noise_var, clip_count)` |
| `model/estimator.py` | `sync(y, prof)`, `estimate(y, offset, prof)` | cửa sổ RX | offset hoặc lỗi; bảng tap |
| `model/detector.py` | `detect_dense(ydd, taps, lam)`, `detect_cg(ydd, taps, lam, iters)` | `complex[M,N]` | `(complex[M,N], iters, flags)` |
| `model/fixed.py` | `fixed_tx(seed, prof)`, `fixed_rx(rx_iq, prof, timing)` | như RTL | dict giá trị từng stage, khớp bit với RTL |
| `model/make_vectors.py` | CLI `--profile --out` | profile, seed | file vector + `manifest.json` cho `tb/` |
| `host/protocol.py` | `encode(opcode, seq, frame_id, payload)`, `decode(raw)` | trường header, `bytes` | `bytes` có COBS và `0x00`; `Packet` hoặc ngoại lệ CRC/độ dài |
| `host/serial_link.py` | `SerialLink(port, baud, timeout).transact(opcode, frame_id, payload)` | | `(status, data)`. Timeout thì gửi `0x00` rồi báo lỗi |
| `host/bridge.py` | `chunks(total_bytes, max_len=512)` | tổng số byte | danh sách `(offset, length)` cho `READ_TX`/`WRITE_RX` |
| | `run_frame(link, prof, case, seed, frame_id)` | | `FrameResult` gồm bộ đếm, thời gian UART từng chiều, thời gian mô hình kênh |
| `host/report.py` | `write_run(run_dir, results)` | danh sách `FrameResult` | CSV, JSON, tổng BER |

`model/fixed.py` là reference duy nhất cho RTL. Mọi word length, scale và quy tắc làm tròn trong mục 8 phải có giá trị tương ứng trong file này.

## 10. Tài nguyên phần cứng

DE2-115 dùng Cyclone IV E EP4CE115: 114.480 LE, khoảng 3,9 Mbit RAM nhúng, 266 bộ nhân 18 × 18. Mục tiêu giữ LE, RAM và bộ nhân dưới khoảng 70% để còn chỗ routing. Đây là trần mục tiêu, chưa phải số đo.

| Bộ nhớ P2 (ước lượng) | Dung lượng |
|---|---:|
| Một lưới 4.096 mẫu phức 16+16 bit | 16 KiB |
| Burst dữ liệu có CP | 18 KiB |
| Hai burst TX/RX có training | ≈ 68,1 KiB |
| Bốn vector CG phức W=32 | 128 KiB |

Các số trên chưa gồm RAM của lõi FFT, FIFO, bảng hệ số và vùng tạm cho `H/Hᴴ`. Tài nguyên thật lấy từ báo cáo post-fit.

## 11. Mốc kiểm chứng

| Mốc | Nội dung | Specs liên quan |
|---|---|---|
| G0 | Nạp board, LED, UART echo, `HELLO` | F1 |
| G1 | Golden model float, đường đầy đủ = rút gọn | F1, N1 |
| G2 | Fixed-point, TX RTL khớp từng mẫu | F1, N1, N5 |
| G3 | RX RTL, loopback nội bộ ≥ 10⁶ bit | F1, N2 |
| G4 | Demo P0 qua một PC, 10 frame, 2.560 bit, 0 lỗi | F2, F5, N2, N3, N6, N7 |
| G5 | Detector R1 với CSI từ PC | F3, N4 |
| G6 | Training, đồng bộ, CSI trên FPGA (R2) | F4, N4 |
| G7 | P2, báo cáo fit/timing/board | F6, N5 |

Thứ tự: `G0 + G1 → G2 → G3 → G4 → G5 → G6 → G7`. Mỗi mốc phân biệt rõ mô phỏng Python, mô phỏng RTL, báo cáo Quartus và đo trên board. BER báo kèm số lỗi và số bit đã kiểm.

## 12. Ngoài phạm vi (non-specs)

- Phát RF qua anten, USRP, đo phổ/công suất RF, tích hợp mạng di động, chứng nhận chuẩn 6G.
- Streaming liên tục 2 MS/s qua UART, nhiều frame đồng thời, Ethernet/LAN vào FPGA hoặc giữa các PC, MAC/PHY riêng.
- MIMO, đa người dùng, 16/64-QAM, FEC/LDPC, điều chế thích nghi, pilot nhúng trên lưới DD, CFO riêng, delay phân số, nhiều tap cùng delay.
- Chứng minh OTFS luôn hơn OFDM hoặc đạt số liệu của bài báo. Đối chứng chính là **R0 ↔ R1 ↔ R2** trên cùng ca.
- Bắt buộc P2 fit hoặc chạy được thì mới chấp nhận P0.

## 13. Thay đổi so với v0.1

| Hạng mục | v0.1 | v0.2 |
|---|---|---|
| Thiết bị | DE2-115 + PC + USRP, có lựa chọn X310/ZC706 | Một DE2-115 + một PC |
| Kênh | RF thật qua USRP | Mô hình kênh số chạy trên PC |
| Đường I/Q | JTAG/UART offline, sau đó Gigabit Ethernet | UART 115200 qua USB–RS-232, một COM cho cả hai chiều |
| Cấu hình đầu tiên | 128 × 32, CP 16 | P0 16 × 8, CP 2; P2 128 × 32 là mở rộng |
| Clock | Mục tiêu 100 MHz | 50 MHz |
| Detector | Chạy trên PC trước, FPGA là mốc riêng | LMMSE-CG trên FPGA ở R1, CSI tự ước lượng ở R2 |
| Nghiệm thu end-to-end | ≥ 10⁶ bit qua loopback board | G3 ≥ 10⁶ bit nội bộ; G4 10 frame P0 qua PC |
| Đối chứng | So với OFDM | R0 ↔ R1 ↔ R2 trên cùng I/Q |

v0.3 (03/12/2026): thêm mục 8 (port và hành vi từng khối RTL) và mục 9 (giao diện Python).

## 14. Việc cần chốt trước v1.0

- Revision board, part number, phiên bản Quartus và Questa (ghi ở G0).
- Model adapter USB–RS-232 và cổng COM thực tế.
- Word length và scaling từng stage (chốt ở G2).
- Số vòng CG, λ và ngưỡng hội tụ (chốt ở G5).
- Ngưỡng đồng bộ và dung sai Doppler/gain (chốt ở G6).

## Nguồn

- [PLAN triển khai một DE2-115 và một PC](PLAN_OTFS_DE2_115.md)
- [Báo cáo survey, mục 6](../reports/BAO_CAO_SURVEY_CHON_DE_TAI_OTFS.md)
- [MathWorks: OTFS Modulation](https://www.mathworks.com/help/comm/ug/otfs-modulation.html)
- [Terasic DE2-115 User Manual](https://www.terasic.com.tw/attachment/archive/502/DE2_115_User_manual.pdf)
- [Terasic DE2-115 FAQ](https://www.terasic.com.tw/wiki/DE2-115_FAQ_English_version)
- [Altera Cyclone IV E](https://www.altera.com/products/fpga/cyclone-iv/e)
