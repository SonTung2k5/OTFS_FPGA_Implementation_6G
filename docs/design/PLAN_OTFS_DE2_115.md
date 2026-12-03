# Kế hoạch triển khai OTFS trên một DE2-115 và một PC

> **Cho agent triển khai:** Dùng `superpowers:subagent-driven-development` hoặc `superpowers:executing-plans` để thực hiện từng mốc. Chỉ đánh dấu checkbox khi có bằng chứng tương ứng.

**Mục tiêu** — Demo P0 chạy đủ vòng TX → kênh số → RX qua một PC, với FPGA sinh bit, khôi phục bit và đếm lỗi.

**Kiến trúc** — Một DE2-115 chạy cả TX và RX. Một PC nạp bitstream qua USB-Blaster/JTAG và dùng một cổng COM qua bộ chuyển USB–RS-232 để nhận I/Q từ FPGA, chạy mô hình kênh cục bộ, gửi lại I/Q cùng `frame_id` và hiển thị kết quả.

**Công cụ** — Verilog, Quartus, Questa, Python/NumPy và pyserial. G0 ghi phiên bản đã kiểm tra với đúng revision của board.

**Specs** — [Báo cáo survey, mục 6](../reports/BAO_CAO_SURVEY_CHON_DE_TAI_OTFS.md) quy định F1–F6 và N1–N7. Mục 1–6 bên dưới quy định hợp đồng triển khai. [Đặc tả v0.3](OTFS_FPGA_SPEC_v0.3.md) tóm tắt specs và thông số cho kiến trúc một PC. Với F2 và N2, đường nghiệm thu trong PLAN này là FPGA → PC → FPGA qua RS-232.

## Ràng buộc chung

- Một frame đang xử lý tại một thời điểm. SISO QPSK, xung chữ nhật, CP mỗi subsymbol và clock RTL **50 MHz** (chu kỳ 20 ns).
- I/Q trên dây là signed 16 bit cho từng thành phần, 14 bit phần lẻ. Mô hình kênh dùng **2.000.000 mẫu phức/s**. UART dùng **115200, 8N1** qua bộ chuyển USB–RS-232.
- **P0** là cấu hình nghiệm thu tối thiểu. **P2** là mục tiêu mở rộng có điều kiện. Các checkbox G0–G7 hiện chờ bằng chứng triển khai.
- Demo theo frame băng gốc. Các hướng RF/USRP, streaming liên tục, LAN và pilot DD nhúng nằm ngoài phạm vi demo này.

## Đường đến demo

```text
G0 (board + kết nối) ──────────────────┐
G1 (mô hình) → G2 (TX) → G3 (RX) ─────┴→ G4 (P0 qua UART)
                                               │
                                               └→ G5 (CSI host) → G6 (CSI FPGA) → G7 (P2)
```

| Mức bàn giao | Bằng chứng cần thấy |
|---|---|
| **G4 · Demo tối thiểu** | 10 frame identity P0 liên tiếp qua cổng COM, 0 lỗi quan sát trên 2.560 bit, đủ 10 ID riêng biệt. Có ca AWGN và log theo frame. |
| **G5–G6 · Thu đa đường** | R1 dùng CSI host để đối chiếu detector. R2 dùng CSI FPGA tự ước lượng từ training. |
| **G7 · Mở rộng P2** | Báo cáo post-fit, timing 50 MHz và log board cho cấu hình P2. |

## Trọng tâm review

| Tình huống | Hành vi cần xác nhận | Mốc |
|---|---|---|
| Packet CRC sai, chunk thiếu/sai offset hoặc ID cũ | Giữ nguyên trạng thái và offset khi từ chối. Frame hợp lệ tiếp theo chạy được sau `ABORT` hoặc reset. | G4 |
| PC đọc từng phần của một gói UART hoặc timeout giữa gói | Chỉ chấp nhận gói đủ byte, đúng CRC và đúng ID trước khi xử lý dữ liệu. | G4 |
| Reset giữa burst hoặc stall tại biên frame | Giữ dữ liệu và cờ trong lúc stall. Reset xóa công việc dở và frame kế tiếp khớp reference. | G2 |
| CG gặp residual ban đầu bằng 0 hoặc mẫu số không hợp lệ | Trả nghiệm 0 khi residual bằng 0. Trả `CG_FAIL` khi mẫu số hỏng. | G5 |
| Burst training toàn 0, timing nằm ngoài cửa sổ hoặc tự đồng bộ thiếu training | Báo `SYNC_FAIL` hoặc `BAD_ARG` theo trường hợp. Frame lỗi không đóng góp bit vào BER. | G6 |
| Lệnh đến khi lõi đang chạy (`MAKE_TX`, `RUN_RX`) | Trả `BUSY`, không đổi trạng thái, `active_frame_id` hay bộ đếm. | G4 |

---

## 1. Luồng dữ liệu và cách cắm dây

```text
Nạp board: PC → USB-Blaster/JTAG → FPGA (.sof)

Luồng dữ liệu P0 trên cùng DE2-115 và một PC:
FPGA: PRBS (256 bit) → QPSK (128 ký hiệu) → IFFT theo Doppler → chèn CP → TX RAM
      TX RAM → UART TX → DB9 → USB–RS-232 → PC đọc I/Q trên COM
PC:   chạy mô hình kênh trên burst vừa nhận, giữ nguyên frame_id
      PC ghi I/Q lên cùng COM → USB–RS-232 → DB9 → UART RX → RX RAM
FPGA: RX RAM → bỏ CP → FFT theo Doppler → QPSK demap → so bit → bộ đếm BER
      Bộ đếm và trạng thái → UART TX → PC hiển thị trên terminal
```

Đường xanh trong hình là TX nhìn từ FPGA (PC nhận). Đường cam là RX nhìn từ FPGA (PC gửi). `USB_I` và `USB_O` biểu diễn hai chiều dữ liệu của cùng một bộ chuyển USB–RS-232.

Mỗi mẫu I/Q trong RAM dài 32 bit (I 16 bit, Q 16 bit). UART chuyển mẫu thành 4 byte theo thứ tự ở mục 3. P0 có 128 mẫu hữu ích và 144 mẫu sau khi chèn CP.

FPGA Cyclone IV E đã hàn trên DE2-115. Đường từ FPGA đến transceiver RS-232 và đầu DB9 nằm trên PCB. TX và RX là hai khối Verilog trong cùng một bitstream `.sof`. Dùng chung một dây DB9 cho hai chiều và một dây USB khác để nạp FPGA.

| Kết nối | Dây và thao tác | Dùng để làm gì |
|---|---|---|
| Nguồn → DE2-115 | Cắm bộ nguồn phù hợp với nhãn trên board vào đầu DC, sau đó bật nguồn | Cấp nguồn cho board |
| PC → DE2-115 | Dây USB dữ liệu vào cổng ghi **USB Blaster**. Đặt `SW19` ở `RUN`, chọn USB-Blaster trong Quartus Programmer, nhận diện FPGA và nạp `.sof` qua JTAG | Nạp logic và debug. Cổng này không mang I/Q trong thiết kế này |
| PC ↔ DE2-115 | Adapter **USB–RS-232 có đầu DB9**, nối vào cổng **RS-232**. Chọn đầu cắm vừa thực tế. Nếu cần dây nối dài, dùng dây thẳng `2→2`, `3→3`, `5→5` theo sơ đồ serial của board và FAQ Terasic. Xác nhận TX/RX đúng chiều bằng bản tin `HELLO` | Chuyển lệnh, mẫu I/Q và kết quả hai chiều qua một COM |

Dùng adapter **RS-232 thật** cho DB9. Adapter USB–TTL và dây GPIO không tương thích mức điện với cổng RS-232. Tài liệu Terasic ghi `UART_RXD = PIN_G12`, `UART_TXD = PIN_G9` và `CLOCK_50 = PIN_Y2` tại phía FPGA, với I/O 3,3 V. Dùng `KEY[0] = PIN_M23` làm reset active-low theo bảng 4-2 và đối chiếu I/O standard theo vị trí JP7 của board. Xác nhận part number từ board hoặc project mẫu đúng revision. SDC đặt chu kỳ clock 20 ns. Thiết lập COM ban đầu `115200, 8N1`, tắt RTS/CTS và XON/XOFF. [DE2-115 User Manual, mục 4.1, 4.2, 4.5 và 4.12](https://www.terasic.com.tw/attachment/archive/502/DE2_115_User_manual.pdf) · [FAQ của Terasic về dây RS-232](https://www.terasic.com.tw/wiki/DE2-115_FAQ_English_version)

`115200 baud` với 8N1 đạt tối đa khoảng 11.520 byte/s. Một frame dữ liệu P2 có 18.432 byte I/Q, nên chiều board → PC mất ít nhất 1,60 s và chiều trả lại cũng khoảng 1,61 s trước overhead. Tốc độ lấy mẫu mô phỏng 2 MS/s quy định thời gian giữa hai mẫu trong mô hình kênh, còn UART chuyển file mẫu với tốc độ riêng. Khi thêm training 4.096 mẫu, mỗi vòng đi và về của burst P2 mất tổng cộng ít nhất khoảng 6,06 s trước overhead. Chạy sweep lớn trên mô hình Python, chọn vài điểm tiêu biểu để xác nhận trên board.

## 2. Một vòng chạy từ đầu đến cuối

1. PC lấy cấu hình thử nghiệm, tạo `frame_id` và chọn seed. FPGA dùng seed để phát PRBS, lưu bit gốc vào RAM tham chiếu, ánh xạ QPSK, biến đổi OTFS và thêm CP. Khi bật training, FPGA ghi burst training trước các mẫu dữ liệu.
2. PC đọc đủ các chunk từ TX RAM, ghi manifest rồi gọi `model/channel.py` ngay trên máy. Mô hình áp kênh lên các mẫu phức miền thời gian, thêm nhiễu theo cấu hình và lượng tử hóa burst RX. Với `identity`, PC giữ nguyên I/Q của phần phát và thêm 32 mẫu đệm theo mục 4.2.
3. PC ghi burst RX vào RAM của board. Board chỉ bắt đầu thu sau khi nhận đủ burst hợp lệ. Mốc đầu biết trước đầu frame. Mốc đồng bộ tự tìm đầu burst từ training trong cửa sổ đã quy định.
4. FPGA bỏ CP, chạy biến đổi OTFS ngược, dùng CSI từ mô hình ở mốc đầu hoặc từ khối ước lượng ở mốc hoàn chỉnh. Detector khôi phục ký hiệu QPSK từ lưới DD nhận. Demapper tạo bit thu theo thứ tự phát.
5. `ber_counter` so từng bit thu với RAM tham chiếu của đúng frame. PC đọc `bits_checked`, `bit_errors`, cờ clipping, lỗi đồng bộ, số vòng lặp và số chu kỳ. Tổng hợp `BER = sum(bit_errors) / sum(bits_checked)` chỉ trên frame hoàn tất. Thống kê riêng frame lỗi, bị loại và lỗi đường truyền. Khi tổng `bits_checked=0`, hiển thị **Không có dữ liệu** cho BER.

```text
IDLE ──START_TX──→ MAKE_TX ──TX xong──→ TX_READY (READ_TX)
TX_READY ──BEGIN_RX──→ LOAD_RX (WRITE_RX) ──COMMIT_RX──→ RX_READY
RX_READY ──START_RX──→ RUN_RX ──RX kết thúc──→ DONE (READ_RESULT, READ_TAPS)
DONE ──RELEASE──→ IDLE
```

Một frame đang xử lý tại một thời điểm. Giữ bit tham chiếu và kết quả cho đến `RELEASE` hoặc `ABORT`. Số chu kỳ xử lý FPGA đo riêng khỏi thời gian chờ UART và thời gian mô phỏng kênh trên PC. Chỉ báo hoàn tất thành công khi RX xuất đủ bit của frame đang sở hữu. Khi RX gặp lỗi kết thúc sớm, chuyển `DONE` với cờ lỗi và bộ đếm bit bằng 0 theo mục 6.1. Request sai ID không đổi trạng thái.

## 3. Quy ước mà Python, Verilog và testbench phải dùng chung

| Thông số | P0 để debug | P2 mục tiêu |
|---|---:|---:|
| `profile_id` | 0 | 2 |
| `M` delay × `N` Doppler | 16 × 8 | 128 × 32 |
| CP mỗi subsymbol | 2 mẫu | 16 mẫu |
| Số ký hiệu QPSK dữ liệu | 128 | 4.096 |
| Số bit dữ liệu | 256 | 8.192 |
| Số mẫu data có CP | 144 | 4.608 |
| `Fs` của mô hình | 2.000.000 mẫu phức/s | 2.000.000 mẫu phức/s |

- Hai cấu hình Quartus riêng ở giai đoạn đầu, với `M`, `N`, `Lcp` là tham số tổng hợp. Host đọc profile của bitstream bằng `HELLO`. P1 `64 × 64` có thể thêm sau cho đối chiếu bài báo.
- `Xdd[m,k]` với `m` là delay, `k` là Doppler. Địa chỉ RAM DD `m*N+k`. Mẫu hữu ích theo thời gian là `n*M+m`. Với từng `n`, xuất đuôi `Lcp` mẫu trước rồi xuất đủ `M` mẫu của cột `n`. RX thực hiện ngược lại.
- Lấy bit theo cặp `(bI,bQ)`, bit đầu là `bI`. Ánh xạ `I = bI ? -8192 : +8192`, `Q = bQ ? -8192 : +8192`. Bảng chuẩn là `00→(+,+)`, `01→(+,-)`, `11→(-,-)`, `10→(-,+)`. Bảng này theo quy ước trong kế hoạch cũ và khác thứ tự gán nhãn minh họa ở phần giải thích QPSK trước. Demapper quyết định dấu, giá trị đúng 0 cho bit 0.
- PRBS dùng LFSR 32 bit, seed khác 0. Lấy bit ra từ bit 0 của trạng thái hiện tại, rồi cập nhật `s = (s >> 1) ^ (bit ? 0x80200003 : 0)`. Chỉ bước khi bit được chấp nhận. `prbs32` ghi từng cặp đã dùng vào `ref_bit_ram` để BER so với dữ liệu TX thực tế.
- Mẫu giao tiếp là I và Q signed two's complement 16 bit, 14 bit phần lẻ. Byte theo thứ tự `I_lo, I_hi, Q_lo, Q_hi`. Tại RTL, `data[15:0]=I`, `data[31:16]=Q`. Định dạng biểu diễn được giá trị `[-2, 2 − 2⁻¹⁴]`. Khi đổi từ số thực, làm tròn về gần nhất, điểm giữa chọn số chẵn rồi bão hòa. Ghi clipping theo từng công đoạn.
- Giao diện luồng chung `valid`, `ready`, `data`, `sof`, `eof`. Chỉ cập nhật địa chỉ và bộ đếm khi `valid && ready`. Khi bị stall, giữ nguyên `valid`, dữ liệu và cờ. Tất cả RTL lõi chạy clock 50 MHz ban đầu, có reset đồng bộ sau bộ đồng bộ reset. UART RX đi qua đồng bộ hai flip-flop trước bộ lấy mẫu. RAM đồng bộ có độ trễ đọc tường minh.
- Các FFT ở giao diện trả thứ tự tự nhiên và không dùng `fftshift`. Mô hình float dùng biến đổi unitary. Nếu dùng FFT IP thì wrapper phải quy định scaling, thứ tự đầu ra, rounding và độ trễ. Kiểm tra `RTL == fixed reference` theo từng sample của đúng kiến trúc. So sánh full/reduced float bằng sai số số học, không yêu cầu hai đường fixed khác nhau cho cùng bit I/Q.

## 4. Mô hình Python và thuật toán TX/RX

### 4.1. Đường biến đổi tham chiếu và đường RTL

Mô hình float viết cả hai đường sau. `axis=0` là `m`, `axis=1` là `k` hoặc `n`.

```python
# TX đầy đủ: ISFFT rồi OFDM IFFT
x_dt_full = ifft(fft(ifft(x_dd, axis=1, norm="ortho"),
                     axis=0, norm="ortho"), axis=0, norm="ortho")
# TX rút gọn cho xung chữ nhật, không xử lý xen giữa trong miền TF
x_dt = ifft(x_dd, axis=1, norm="ortho")
# Serialize theo cột, thêm CP cho từng cột trước khi ghép burst.

# RX đầy đủ: OFDM FFT rồi SFFT, sau khi đã bỏ CP và reshape
y_dd_full = fft(ifft(fft(y_dt, axis=0, norm="ortho"),
                     axis=0, norm="ortho"), axis=1, norm="ortho")
# RX rút gọn
y_dd = fft(y_dt, axis=1, norm="ortho")
```

Ở RTL, dùng một `fft_row_core` cho TX và RX theo lượt. Một lượt TX gồm `M` phép IFFT `N` điểm, một lượt RX gồm `M` phép FFT `N` điểm. Nếu dùng detector DD ở mục 4.4, tái sử dụng core này cho phép nhân với kênh và liên hợp chuyển vị. Trước khi đưa IP vào project, kiểm chứng với impulse, DC, tone, index không vuông và stall. [MathWorks, biến đổi OTFS và đường rút gọn](https://www.mathworks.com/help/comm/ug/otfs-modulation.html)

Nếu viết core radix-2 riêng, bắt đầu bằng butterfly tuần tự và bảng twiddle sinh từ Python. Chốt word length tại G2. Giá trị khởi đầu đề xuất cho lõi biến đổi là signed W=24, F=18 cho I/Q nội bộ và W=18, F=16 cho hệ số, tích trung gian giữ đủ bit. Dùng bảng twiddle và quy tắc làm tròn giống hệt trong Verilog và mô hình fixed-point. Lưu hệ số chuẩn hóa `1/sqrt(N)` hoặc scaling tương đương theo thiết kế của core.

### 4.2. PC mô phỏng kênh

Mỗi tap có `delay_samples` nguyên không âm, `doppler_hz` và `gain = gain_i + j*gain_q`. Định nghĩa mẫu đầu tiên của burst phát là `t=0`.

```text
y[t] = Σp hp · exp(j·2π·fp·t/Fs) · x[t − dp] + w[t]
x[t] = 0 bên ngoài burst
```

- Chế độ `identity` dùng một tap `(0, 0 Hz, 1+0j)`, không có nhiễu. Các chế độ kế tiếp là AWGN, gain/phase cố định, đa đường tĩnh và đa đường có Doppler. Cho phép `fp` không trùng Doppler bin. `max(dp) ≤ Lcp` trong các phép thử chuẩn.
- SNR là `10*log10(Psignal/Pnoise)`. Đo `Psignal` ở phần dữ liệu sạch **sau khi áp kênh, có CP, trước khi cộng nhiễu**, không tính khoảng training/padding. Mỗi nhánh I/Q của AWGN có phương sai `Pnoise/2`. Trả `noise_variance = Pnoise`, seed và kết quả clipping. Trường hợp không nhiễu cấu hình tường minh và cho phép dùng `Pnoise=0`.
- PC luôn tạo cửa sổ nhận `Lburst+32` mẫu, đặt burst sạch đã qua kênh lệch `s` mẫu với `0≤s≤16`, rồi cộng nhiễu. `s` chỉ thay vị trí trong cửa sổ. Pha Doppler vẫn tính từ `t=0` của burst, trước khi cộng offset transport. Ghi tiếp đuôi kênh trong cửa sổ nếu còn chỗ. Mốc biết timing dùng `s=0`, hoặc truyền `s` cho board khi cần kiểm tra riêng RX.
- Mốc dữ liệu không training dùng `Lburst=N*(M+Lcp)`. Khi bật training, `Lburst=4096+N*(M+Lcp)`. Không đổi số mẫu theo SNR, tap hay độ trễ UART. Kết quả lượng tử hóa một lần theo định dạng trên dây.

### 4.3. Training, đồng bộ và ước lượng kênh trên FPGA

Dùng training riêng dạng chuỗi xung để đặc tả bước đầu rõ ràng. `training_gen` phát 16 xung thực có biên độ 0,5 ở `t=r*256`, với `r=0..15`. Các vị trí còn lại của 4.096 mẫu training bằng 0. Sau training là dữ liệu OTFS có CP. Khoảng cách xung lớn hơn trễ cực đại nên các bản sao của hai xung liền kề không chồng lên nhau trong bộ kịch bản chuẩn. Đây là phương án sounding cho lab, độc lập với thiết kế pilot DD nhúng.

1. **Timing.** Ở chế độ tự đồng bộ, tính `E[l]=mean_r(|y_window[r*256+l]|²)` với `l=0..16+Lcp`. Ước lượng nền nhiễu bằng trung bình năng lượng tại các offset 64..95 giữa các xung. Chọn chỉ số sớm nhất qua ngưỡng. Đặt ngưỡng ban đầu `max(6*noise_floor, (4*2^-14)^2)` và cho phép cấu hình. Bộ kịch bản này yêu cầu có tap tại `d=0` đủ mạnh để phát hiện. Nếu không tìm được offset hợp lệ `0..16`, gắn cờ `SYNC_FAIL` và dừng frame. Khi biết timing, bypass khối tìm đầu frame và dùng `s` đã cho.
2. **Delay.** Sau khi căn đầu burst, quét `d=0..Lcp`. Dùng năng lượng qua 16 xung để tìm các tap vượt ngưỡng. Giữ tối đa 4 tap mạnh nhất, sắp thứ tự theo delay để dễ đối chiếu. Gắn cờ nếu cắt tap hoặc không có tap nào.
3. **Doppler.** Với `z_r=y_aligned[r*256+d]`, tính `C=Σ(r=0..14) z_(r+1) * conj(z_r)`. Ước lượng `f=arg(C)*Fs/(2π*256)`. Biên không nhập nhằng của phép đo này là `|f|<3906,25 Hz` ở Fs 2 MS/s. Dùng CORDIC hoặc LUT có đối chiếu fixed-point. Dừng ước lượng nếu `|C|` thấp hơn ngưỡng tin cậy đã khóa trong mô hình.
4. **Gain.** Khử quay pha trên từng `z_r` rồi lấy trung bình `h=(1/(16*0,5))*Σ z_r*exp(-j*2π*f*(r*256+d)/Fs)`. Báo bảng `(delay, phase_inc, gain_i, gain_q)` cho detector. Quy ước `phase_inc=round_even(f/Fs*2^32)` theo two's complement 32 bit, phase tính modulo `2^32`.

Mốc này giả định mỗi độ trễ nguyên có tối đa một tap Doppler và tap gần như giữ nguyên tham số suốt burst. Kịch bản chuẩn bắt đầu từ 2 tap khác delay ở SNR cao rồi tăng đến 4 tap. Nhiều Doppler tại cùng delay hoặc delay phân số cần estimator khác. Đồng bộ frame này dùng để đo offset thời gian trong emulator. Mô phỏng CFO riêng là phần mở rộng.

### 4.4. Detector trên FPGA

Triển khai theo thứ tự. **R0:** bypass detector với identity hoặc AWGN, kiểm tra transform và slicer. **R1:** dùng CSI chính xác từ PC, kiểm tra thuật toán với đa đường. **R2:** dùng CSI do `channel_estimator` trên FPGA tạo. PC không gửi bit thu, ký hiệu đã cân bằng hoặc tap thật cho R2.

Detector tham chiếu là LMMSE bằng Conjugate Gradient (CG). Viết Python bản ma trận đặc cho P0 để đối chiếu và bản áp dụng toán tử cho P0/P2. Mục tiêu RTL là cùng thuật toán áp dụng toán tử, với số vòng lặp và sai số fixed-point đo được.

```text
H(x)   = U_rx( P( C( T(x) ) ) )
Hᴴ(y)  = Tᴴ( Cᴴ( Pᴴ( U_rxᴴ(y) ) ) )
Giải  (HᴴH + λI) x̂ = Hᴴ y_DD
```

`T` là biến đổi TX rút gọn + serialize + thêm CP, chỉ trên phần data. `C` là phép kênh không nhiễu trên phần data, tính pha tại `t=data_start+n` và dùng zero ngoài frame. `P` giữ các mẫu hữu ích sau CP. `U_rx` reshape và FFT theo Doppler. Khi có training, `data_start=4096`; nếu tắt training, `data_start=0`. Training đã kết thúc đủ xa để đuôi training không lọt vào data trong kịch bản này. Với chuỗi nhiều frame, PC vẫn mô phỏng độc lập theo burst. Đối với chuẩn LMMSE ban đầu, `λ=max(noise_variance/0,5, 2^-16)`, vì công suất ký hiệu QPSK là 0,5.

Chi tiết để code đúng liên hợp chuyển vị:

- `U_rxᴴ` là IFFT unitary theo Doppler rồi serialize. `Pᴴ` chèn số 0 đúng vị trí CP trong từng subsymbol.
- Nếu `C(x)[n]=Σp hp exp(jωp(data_start+n)) x[n-dp]`, thì `Cᴴ(z)[m]=Σp conj(hp exp(jωp(data_start+m+dp))) z[m+dp]`, với index ngoài frame bằng 0. Có thể lập lịch gather theo mẫu đầu ra để đơn giản cổng RAM.
- `Tᴴ` cộng mẫu ở vùng CP vào đúng mẫu đuôi đã được nhân bản, rồi đảo serialize và dùng FFT unitary. Chỉ bỏ CP ở bước này sẽ làm sai adjoint. Test `<Hu,v> ≈ <u,Hᴴv>` bằng vector phức ngẫu nhiên và so với ma trận dựng từ các vector cơ sở ở P0.

CG bắt đầu `b=Hᴴy`, `x=0`, `r=b`, `p=r`, `rho=Re(rᴴr)`. Mỗi vòng tính `q=Hᴴ(Hp)+λp`, `den=Re(pᴴq)`, `α=rho/den`, rồi cập nhật `x+=αp`, `r-=αq`. Đặt `rho_new=Re(rᴴr)`, cập nhật `p=r+(rho_new/rho)*p`, `rho=rho_new`. Trả nghiệm hiện tại nếu đạt số vòng lặp hoặc `rho_new ≤ tol²*rho_initial`. Nếu residual ban đầu đã bằng 0 thì trả `x=0`. Báo cờ khi mẫu số không dương, quá nhỏ hoặc phép tính bão hòa. Python thử 4, 8, 16 vòng. Chọn budget RTL sau khi đo BER, bộ nhớ và chu kỳ trên P0 rồi P2.

`channel_op` dùng danh sách tối đa 4 tap, nhân phức và bộ sinh pha. Không lưu `H` kích thước `4096 × 4096` trong FPGA. Tái sử dụng FFT, nhân phức, RAM trung gian theo lịch FSM. `cg_solver` cần RAM cho `x`, `r`, `p`, `q`; accumulator dot-product phải đủ bit theo W và chiều dài vector. Chẳng hạn W=32 ở hai thành phần cần khoảng 77 bit cho tổng tích thô phức ở P2, dùng 80 bit trước khi đổi scale. Chốt định dạng vector, hệ số và ngưỡng dừng qua reference fixed và report. Dùng tuần tự divider hoặc core có giao diện đã kiểm chứng. Ưu tiên hiện thực tuần tự ở P0 để có kết quả board trước khi tối ưu P2.

## 5. Danh sách module triển khai

Port, định dạng từ dữ liệu và hành vi chi tiết của từng khối nằm trong [đặc tả v0.3, mục 8–9](OTFS_FPGA_SPEC_v0.3.md). Bảng dưới chỉ là danh sách file và điểm kiểm chứng. Khi lệch nhau, theo đặc tả.

| File | Module | Spec | Mốc tạo hoặc sửa |
|---|---|---|---|
| `rtl/board/de2_115_top.v`, `rtl/board/reset_sync.v` | `de2_115_top`, `reset_sync` | 8.3 | G0. Thêm tham số `SELFTEST` ở G3 |
| `rtl/transport/uart_rx.v`, `rtl/transport/uart_tx.v` | `uart_rx`, `uart_tx` | 8.4 | G0 |
| `rtl/transport/byte_fifo.v`, `rtl/transport/crc32.v` | `byte_fifo`, `crc32` | 8.4 | G0 |
| `rtl/transport/cobs_codec.v` | `cobs_dec`, `cobs_enc` | 8.4 | G0 |
| `rtl/transport/packet_endpoint.v` | `packet_endpoint` | 8.4 | G0 |
| `rtl/board/frame_ctrl.v` | `frame_ctrl` | 8.4 | G0 chỉ `HELLO`, `GET_STATUS`. Đủ opcode P0 ở G4. `SET_CSI` và mode 1 ở G5, mode 2 ở G6 |
| `rtl/board/loopback_selftest.v` | `loopback_selftest` | 8.4 | G3 |
| `rtl/common/otfs_core.v` | `otfs_core` | 8.5 | G2 phần TX, G3 phần RX, mở rộng ở G5–G6 |
| `rtl/common/frame_ram.v` | `frame_ram`, dùng cho `grid_ram`, `tx_ram`, `rx_ram`, `ref_bit_ram` | 8.5 | G2 |
| `rtl/common/dd_addr.v` | function địa chỉ của spec mục 8.1, dùng qua `` `include `` | 8.1 | G2 |
| `rtl/common/fft_row_core.v`, `rtl/common/fft_arbiter.v` | `fft_row_core`, `fft_arbiter` | 8.5 | G2 |
| `rtl/common/iq_quant.v` | `iq_quant` | 8.5 | G2 |
| `rtl/tx/prbs32.v`, `rtl/tx/qpsk_mapper.v` | `prbs32`, `qpsk_mapper` | 8.5 | G2 |
| `rtl/tx/otfs_tx.v`, `rtl/tx/cp_insert.v` | `otfs_tx`, `cp_insert` | 8.5 | G2 |
| `rtl/rx/cp_remove.v`, `rtl/rx/otfs_rx.v` | `cp_remove`, `otfs_rx` | 8.5 | G3 |
| `rtl/rx/qpsk_demapper.v`, `rtl/rx/ber_counter.v`, `rtl/rx/perf_counters.v` | `qpsk_demapper`, `ber_counter`, `perf_counters` | 8.5 | G3 |
| `rtl/rx/{tap_ram,phase_nco,chan_apply,chan_adjoint,cg_solver}.v` | cùng tên file | 8.8 | G5 |
| `rtl/common/{complex_mac,vec_alu,fixed_div}.v` | cùng tên file | 8.8 | G5 |
| `rtl/tx/training_gen.v` | `training_gen` | 8.5 | G6 |
| `rtl/rx/frame_sync.v`, `rtl/rx/channel_estimator.v` | `frame_sync`, `channel_estimator` | 8.8 | G6 |

Port của khối G5–G6 chốt ở bước đầu của mốc đó và ghi vào spec mục 8.8 trước khi viết RTL.

Các file Python, hàm theo [spec mục 9](OTFS_FPGA_SPEC_v0.3.md):

| File | Hàm chính | Mốc |
|---|---|---|
| `host/protocol.py`, `host/serial_link.py` | `encode`, `decode`, `cobs_encode`, `cobs_decode`; `SerialLink.transact` | G0 |
| `model/config.py`, `model/prbs.py`, `model/iq.py` | `load_profile`; `prbs_bits`; `qpsk_map`, `qpsk_demap`, `quantize`, `pack_iq`, `unpack_iq` | G1 |
| `model/otfs.py`, `model/channel.py` | `grid_from_symbols`, `tx_full`, `tx_reduced`, `rx_full`, `rx_reduced`; `apply_channel` | G1 |
| `model/make_vectors.py` | CLI `--profile --out`, xuất vector và `manifest.json` | G1, thêm stage fixed ở G2 |
| `model/fixed.py` | `fixed_tx` (G2), `fixed_rx` (G3), stage detector/estimator (G5–G6) | G2 |
| `host/bridge.py`, `host/report.py` | `chunks`, `run_frame`, CLI mục 6.3; `write_run` | G4 |
| `model/detector.py` | `detect_dense`, `detect_cg` | G5 |
| `model/estimator.py` | `sync`, `estimate` | G6 |

## 6. Giao thức UART và điều phối frame trên PC

### 6.1. PC ↔ FPGA qua UART

Mỗi bản tin trên dây là `COBS(header || payload || crc32_le) || 0x00`. Bỏ khung lỗi đến delimiter tiếp theo. CRC-32/ISO-HDLC trên header và payload trước COBS. Đối chiếu `zlib.crc32` với vector ASCII `123456789 → 0xCBF43926`. Header dài 12 byte, tương đương `struct '<BBHIHH'` của Python.

| Trường | Kiểu | Quy ước |
|---|---|---|
| `version`, `opcode` | `u8`, `u8` | Version 1. Response dùng `opcode | 0x80` |
| `seq` | `u16` | PC tăng cho mỗi request. FPGA echo, wrap được vì chỉ một request đang chờ |
| `frame_id` | `u32` | `0` dành cho lệnh không gắn frame. Mọi chunk/result dùng frame ID đã mở |
| `payload_len`, `reserved` | `u16`, `u16` | Payload tối đa 520 byte. Reserved bằng 0 |

Mọi số multi-byte là little-endian. Response bắt đầu bằng `status:u8`: `0 OK`, `1 BAD_STATE`, `2 BAD_ARG`, `3 BAD_FRAME_ID`, `4 BAD_OFFSET`, `5 BUSY`, `6 INTERNAL`. Khi status khác 0 không kèm data. Bản tin không decode được hoặc CRC sai không được phép đổi trạng thái. FPGA tăng bộ đếm lỗi nếu có thể và bỏ packet. PC timeout, xác định trạng thái hoặc `ABORT` rồi chạy lại frame với ID mới. Tránh tự gửi lại lệnh làm thay đổi trạng thái khi chưa biết lệnh trước đã thực thi hay chưa.

| Opcode | Request payload | Response sau byte status và hiệu lực |
|---|---|---|
| `01 HELLO` | Rỗng, frame ID 0 | `profile:u8, caps:u8, M:u16, N:u16, Lcp:u16, Fs:u32`. `caps` bit 0 training/sync, bit 1 estimator, bit 2 CG |
| `02 START_TX` | `seed:u32, flags:u8` | Rỗng. `flags` bit 0 bật training, bit còn lại bằng 0. Bắt đầu từ IDLE với ID khác 0 |
| `03 GET_STATUS` | Rỗng, frame ID 0 | `state:u8, active_frame_id:u32, tx_bytes:u32, rx_written:u32, link_errors:u32`. State trên dây: IDLE=0, MAKE_TX=1, TX_READY=2, LOAD_RX=3, RX_READY=4, RUN_RX=5, DONE=7. Giá trị 6 dành riêng. `tx_bytes=0` trước TX_READY |
| `04 READ_TX` | `offset:u32, length:u16` | `offset:u32, iq_bytes`. Offset/length tính bằng byte và chia hết cho 4. Tối đa 512 byte/chunk. Chỉ đọc khi TX_READY |
| `05 BEGIN_RX` | `sample_count:u32, timing:u16` | Rỗng. `sample_count=Lburst+32`. `timing=0..16` chỉ timing biết trước, `0xFFFF` bật tự tìm và yêu cầu có training |
| `06 WRITE_RX` | `offset:u32, iq_bytes` | `next_offset:u32`. 4–512 byte I/Q, chỉ chấp nhận offset đúng kế tiếp và nằm trong buffer. ACK sau khi chunk được commit |
| `07 COMMIT_RX` | Rỗng | Rỗng. Chỉ thành công khi đủ mẫu. Chuyển LOAD_RX sang RX_READY |
| `08 SET_CSI` | `count:u8` rồi `count` tap | Rỗng. `count=1..4`. Mỗi tap `delay:u16, reserved:u16, phase_inc:i32, I:i16, Q:i16`. Dùng trong RX_READY cho R1 |
| `09 START_RX` | `mode:u8, max_iters:u8, lambda_q16:u32` | Rỗng. `mode=0` bypass, `1` dùng CSI host, `2` dùng estimator FPGA. Giá trị λ là unsigned với 16 bit phần lẻ. Các mode có CG yêu cầu λ>0 và 1–16 vòng |
| `0A READ_RESULT` | Rỗng | `bits_checked:u32, bit_errors:u32, tx_cycles:u32, rx_cycles:u32, clip_tx:u32, clip_rx:u32, flags:u32, cg_iters:u8, tap_count:u8, sync_offset:u16`. Flags bit 0 `SYNC_FAIL`, bit 1 `CSI_FAIL`, bit 2 `CG_FAIL`, bit 3 `TAP_TRUNCATED`. Offset `0xFFFF` nếu sync fail. Một frame lỗi trả bộ đếm bit bằng 0 |
| `0B RELEASE` | Rỗng | Rỗng. Xóa quyền sở hữu frame sau DONE và về IDLE |
| `0C ABORT` | Rỗng, frame ID 0 | Rỗng. Hủy frame hiện tại, xóa trạng thái làm việc và về IDLE |
| `0D READ_TAPS` | Rỗng, đúng frame ID | `count:u8` và danh sách tap theo định dạng `SET_CSI`. Đọc ở DONE để đối chiếu bảng CSI board đã dùng. Bypass trả `count=0` |

`HELLO` và `GET_STATUS` có thể đọc ở mọi trạng thái. Các lệnh theo frame chỉ hoạt động tại trạng thái đã định. Khi xử lý lỗi không thể tiếp tục ở RX, chuyển sang DONE với cờ lỗi để host lấy được kết quả. Mốc triển khai một phần phải báo feature chưa hỗ trợ qua `caps`, và trả `BAD_ARG` khi yêu cầu mode tương ứng. Phân biệt timeout nhận gói UART với thời hạn xử lý TX/RX. Ban đầu có thể đặt 2 s cho một command/response và 30 s cho một lần đợi state. Ghi lại thời gian để chỉnh sau khi chạy board.

### 6.2. Trao đổi dữ liệu với mô hình kênh cục bộ

Sau `READ_TX`, chương trình trên PC kiểm tra đủ `Lburst` mẫu, rồi gọi mô hình kênh với I/Q, profile, tap, SNR, seed nhiễu và timing offset của frame hiện tại. Kết quả gồm `Lburst+32` mẫu RX, phương sai nhiễu và số lần clipping. Host kiểm tra số mẫu và độ dài `4*(Lburst+32)` byte trước khi gửi `BEGIN_RX`, các chunk `WRITE_RX` và `COMMIT_RX` với cùng `frame_id`.

### 6.3. Cách chạy dự kiến sau khi có phần mềm

```powershell
# Chạy trên PC nối với board. Thay COM5 bằng cổng của bộ chuyển USB–RS-232.
python -m host.bridge --serial COM5 --baud 115200 --profile p0 --case identity --frames 10
```

Lệnh trên là CLI dự kiến cho G4. Chương trình chạy mô hình kênh ngay trên PC và hiển thị I/Q, trạng thái và BER trên terminal. Thư mục `runs/<run_id>/` lưu cấu hình, seed, phiên bản code/bitstream, danh sách `frame_id`, bộ đếm và tùy chọn dump `.iq`.

## 7. Kế hoạch làm từng mốc và điều kiện nghiệm thu

### 7.1. Tổng quan các mốc

| Mốc | Làm và bàn giao | Điều kiện qua mốc |
|---|---|---|
| **G0. Nạp và nói chuyện với board** | Kiểm tra part/revision, Quartus và Questa; dựng QSF/SDC 50 MHz; nạp LED blink; UART echo và `HELLO` | Programmer nhận đúng FPGA; LED đổi trạng thái; `HELLO` trả đúng profile; truyền các byte `00`, `FF` và burst byte qua UART không sai |
| **G1. Golden model float** | Python PRBS/QPSK/CP/OTFS full và reduced, channel, fixture và manifest; tập trung P0 rồi P2 | Identity khôi phục đúng bit, size đúng bảng. So sánh full/reduced bằng sai số RMS chuẩn hóa ≤ `1e-10` với float64 trên vector có năng lượng. Kiểm tra impulse, tone, data random, lưới không vuông |
| **G2. Khóa fixed-point và RTL TX** | Core FFT/IFFT, RAM, mapper, TX, CP, reference fixed; document scaling/rounding theo stage; testbench Questa | Mẫu TX P0 khớp reference fixed theo từng I/Q, kể cả stalls và reset. Theo dõi clipping, không nhầm thứ tự `m/k/n`. Có báo cáo tài nguyên ban đầu |
| **G3. RTL RX + loopback nội bộ** | Bỏ CP, FFT RX, slicer, bit RAM và BER. Mode bypass với identity và timing đã biết | `bits_checked=2MN`, `bit_errors=0` ở identity. Bơm bit lỗi có chủ đích để xác minh bộ đếm. Mục tiêu chạy ≥ `10^6` bit không lỗi quan sát ở loopback nội bộ, không tính UART vào phép đo cycles |
| **G4. Loopback qua một PC** | `packet_endpoint`, RAM chunk, host nối COM, mô hình kênh cục bộ, identity/AWGN. CSV/log từ board | 10 frame identity P0 liên tiếp qua đúng đường FPGA TX → PC → FPGA RX qua cùng cổng COM, không mất/lặp frame và 0 lỗi quan sát trên tổng 2.560 bit. Thử CRC lỗi, thiếu chunk, sai ID và reset. So với mô hình trên cùng I/Q sau kênh |
| **G5. Detector có CSI đúng** | Python dense P0, Python CG P0/P2, RTL `H/Hᴴ`, solver và tap host. Chạy đa đường tĩnh rồi Doppler khác bin | Float vượt bài test adjoint và khớp dense P0 trong điều kiện hội tụ. RTL khớp fixed reference trên tap và vector xác định. Với vài fixture SNR cao đã khóa, detector khôi phục đúng dữ liệu; so BER bypass/detector trên cùng tập frame |
| **G6. FPGA tự đồng bộ và ước lượng** | `training_gen`, `frame_sync`, `channel_estimator`. Dùng CSI ước lượng cho detector trên FPGA. Host mô phỏng và thu log | Fixture không nhiễu tìm đúng offset và delay, Doppler/gain khớp trong dung sai lượng tử đã đo. Thử offset 0, 8, 16 với 2–3 tap khác delay ở P0, tối đa 4 ở P2. Báo riêng lỗi sync/CSI. Không nạp tap thật trong run R2 |
| **G7. P2 và báo cáo** | Synthesis P2, tối ưu RAM hoặc tái dùng core nếu cần, so model với board trên các kịch bản đã chọn | Lưu Quartus post-fit, timing 50 MHz, RAM/DSP/LE, cycles và BER. Nếu P2 chưa fit hoặc chưa đạt timing, báo P0 chạy được và chỉ rõ tài nguyên/đường timing cản P2. Xem P2 là mục tiêu cho tới khi có báo cáo và log board |

Thứ tự: `G0 + G1 → G2 → G3 → G4 → G5 → G6 → G7`. Có thể viết giao thức và mô hình kênh song song với RTL. Sweep đề xuất theo `identity → AWGN → đa đường tĩnh → đa đường có Doppler`, sử dụng seed tái lập. Với BER thấp, báo tổng số bit đã kiểm tra và số lỗi quan sát. Frame bị lỗi sync/CSI/transport được báo riêng để tránh làm sai lệch BER.

### 7.2. Checklist triển khai và review

Mỗi mốc lưu lệnh tái chạy, phiên bản công cụ, cấu hình và log pass/fail. Chạy test trước khi viết khối tương ứng để xác nhận baseline chưa đạt, sau đó chạy lại cùng test. Khi có RTL testbench, chạy từ thư mục gốc bằng `vsim -c -do tb/<mốc>.do`; script phải compile, chạy test và trả mã thoát khác 0 khi có assertion fail. Đường dẫn script và test dưới đây là file cần tạo. Tạo một commit cho mỗi mốc sau khi review bằng chứng.

#### G0 — Nạp board và kiểm tra UART

**Files** — `fpga/de2_115/{de2_115.qpf,de2_115.qsf,de2_115.sdc}`, `rtl/board/{de2_115_top,reset_sync,frame_ctrl}.v`, `rtl/transport/{uart_rx,uart_tx,byte_fifo,crc32,cobs_codec,packet_endpoint}.v`, `host/{protocol,serial_link}.py`, `tests/test_g0_protocol.py`, `tb/g0.do`.

**Interfaces** — Tạo các khối theo spec mục 8.3–8.4. `frame_ctrl` ở G0 chỉ xử lý `HELLO` và `GET_STATUS`; opcode khác trả `BAD_ARG`. Python: `encode(opcode, seq, frame_id, payload) -> bytes` (có COBS và `0x00`), `decode(raw) -> Packet` (ngoại lệ khi CRC hoặc độ dài sai), `cobs_encode(b) -> bytes`, `cobs_decode(b) -> bytes`, `SerialLink(port, baud, timeout).transact(opcode, frame_id, payload) -> (status, data)`.

- [ ] Viết `tests/test_g0_protocol.py`: `zlib.crc32(b"123456789") == 0xCBF43926`; `cobs_decode(cobs_encode(x)) == x` và output không chứa `0x00` với `x` là `b""`, `b"\x00"`, `b"\x11\x22\x00\x33"`, 254 và 255 byte khác 0; `cobs_encode(b"\x11\x22\x00\x33") == b"\x03\x11\x22\x02\x33"`; `decode(encode(1, 7, 0, b""))` trả `version=1, opcode=1, seq=7, frame_id=0, payload=b""`; đảo 1 bit CRC thì `decode` ném ngoại lệ; header dài 12 byte.
- [ ] Chạy `python -m pytest -q tests/test_g0_protocol.py`: FAIL vì chưa có module. Hiện thực `host/protocol.py`, chạy lại: PASS.
- [ ] Viết `tb/g0.do`, nhúng trực tiếp các vector COBS trên. Các ca:
  - `uart_rx` nhận `00 FF 55 AA` ở baud danh định và lệch ±2%, ra đúng `m_data`. Stop bit bằng 0 thì có `frame_err`, không có `m_valid`.
  - `crc32` cho `0xCBF43926`.
  - `cobs_enc` và `cobs_dec` khớp vector.
  - `packet_endpoint` với `TIMEOUT_CYC=1000`: CRC sai → `err_code=3`, độ dài sai → 2, version sai → 4, khung dở quá timeout → 5. Sau mỗi ca, một gói `HELLO` hợp lệ vẫn ra `req_valid`.
  - Gói `HELLO` đi qua `uart_rx → … → uart_tx` nhận về payload `00 00 00 10 00 08 00 02 00 80 84 1E 00`.

  Chạy `vsim -c -do tb/g0.do`: FAIL trước khi có RTL.
- [ ] Hiện thực các khối theo spec mục 8.3–8.4 và `frame_ctrl` bản G0. Chạy lại `vsim -c -do tb/g0.do`: PASS.
- [ ] Dựng QSF/SDC theo chân ở spec mục 8.3, clock 20 ns, rồi nạp `.sof`. Kiểm:
  - `LEDG[0]` nháy 1 Hz.
  - `SerialLink("COM5", 115200, 2).transact(0x01, 0, b"")` trả `(0, bytes.fromhex("000010000800020080841e00"))`.
  - `GET_STATUS` trả state 0.

  Lưu log Programmer, part, revision, phiên bản Quartus/Questa vào `runs/g0/`.
- [ ] Commit.

#### G1 — Golden model float

**Files** — `configs/{p0,p2,channel_cases}.json`, `model/{config,prbs,iq,otfs,channel,make_vectors}.py`, `tests/test_g1_model.py`.

**Interfaces** — Tạo các hàm ở spec mục 9, hàng `config`, `prbs`, `iq`, `otfs`, `channel`. `make_vectors.py` ở G1 xuất bit, lưới DD, I/Q float, I/Q `iq16` và `manifest.json` (profile, seed, số mẫu, ordering) vào `tb/vectors/<profile>/`.

- [ ] Viết `tests/test_g1_model.py`:
  - `prbs_bits(0x12345678, 16)` khớp LFSR viết lại trong test với `0x80200003`.
  - `qpsk_map([0,0, 0,1, 1,1, 1,0])` bằng `[.5+.5j, .5-.5j, -.5-.5j, -.5+.5j]`.
  - Kích thước: P0 có 144 mẫu TX, 176 mẫu RX, 256 bit. P2 có 4.608, 4.640 và 8.192.
  - `norm(tx_full - tx_reduced) / norm(tx_full) <= 1e-10` với impulse, tone, random, ở cả P0 và P2.
  - Ca `identity`, offset 0 và 5: `qpsk_demap(rx_reduced(...))` bằng bit phát.
  - `quantize` cho `2.0 → 32767`, `-2.0 → -32768`, `0.5 → 8192`. `0.5·2⁻¹⁴ → 0` và `1.5·2⁻¹⁴ → 2` (half-even). `clip_count` bằng số giá trị bị bão hòa.
  - `pack_iq` ra byte theo thứ tự `I_lo, I_hi, Q_lo, Q_hi`, và `unpack_iq(pack_iq(q)) == q`.
- [ ] Chạy `python -m pytest -q tests/test_g1_model.py`: FAIL. Hiện thực theo mục 3–4 và spec mục 9.
- [ ] Chạy lại: PASS. Chạy `python -m model.make_vectors --profile p0 --out tb/vectors/p0`, rồi tương tự với P2. Manifest P0 là đầu vào G2.
- [ ] Commit.

#### G2 — Fixed-point và TX RTL

**Files** — `model/{fixed,make_vectors}.py`, `rtl/common/{otfs_core,frame_ram,dd_addr,fft_row_core,fft_arbiter,iq_quant}.v`, `rtl/tx/{prbs32,qpsk_mapper,otfs_tx,cp_insert}.v`, `tests/test_g2_fixed.py`, `tb/g2.do`.

**Interfaces** — Dùng `prbs_bits`, `qpsk_map`, `grid_from_symbols`, `tx_reduced` của G1. Tạo `fixed_tx(seed, prof) -> dict` với khóa `bits`, `grid_dd`, `grid_dt`, `tx_iq16`, `clip_tx`. Vector `tb/vectors/p0/{tx_bits,grid_dd,grid_dt,tx_iq}.hex`. Phần TX của `otfs_core`: `tx_start, tx_seed, tx_train, tx_busy, tx_done, tx_len, txr_addr, txr_rdata, core_abort, clip_tx, tx_cycles` (spec mục 8.5).

- [ ] Viết `tests/test_g2_fixed.py`:
  - `fixed_tx(0x12345678, p0)["bits"]` bằng `prbs_bits(0x12345678, 256)`.
  - `max|tx_iq16/2¹⁴ − tx_reduced| ≤ 4·2⁻¹⁴` (đề xuất, có thể khóa lại khi chốt word length).
  - `clip_tx == 0` với seed fixture.
  - Manifest ghi đủ width, scale và rounding từng stage.
- [ ] Viết `tb/g2.do` với các ca:
  - `prbs32`: 8 cặp đầu khớp `tx_bits.hex`.
  - `qpsk_mapper`: 4 cặp ra đúng ±131072.
  - `iq_quant`: các giá trị biên theo spec mục 8.5.
  - `fft_row_core`: impulse, DC, tone và từng hàng của `grid_dt.hex` khớp từng bit, có stall ở `s_sof`, `s_eof` và giữa hàng.
  - `otfs_core` TX: 144 từ đọc qua `txr_*` khớp `tx_iq.hex`, `tx_len == 144`, `tx_cycles ≤ 10000`, có stall ngẫu nhiên.
  - `core_abort` giữa TX, rồi frame mới vẫn khớp.

  Chạy `python -m pytest -q tests/test_g2_fixed.py` và `vsim -c -do tb/g2.do`: FAIL.
- [ ] Khóa width, scale, rounding, saturation theo stage trong `model/fixed.py` và manifest. Hiện thực RTL theo spec mục 8.5.
- [ ] Chạy lại hai lệnh: PASS. Tổng hợp P0 bằng Quartus, lưu báo cáo tài nguyên ban đầu.
- [ ] Commit.

#### G3 — RX bypass và loopback nội bộ

**Files** — `rtl/rx/{cp_remove,otfs_rx,qpsk_demapper,ber_counter,perf_counters}.v`, `rtl/board/loopback_selftest.v`. Sửa `rtl/common/otfs_core.v`, `rtl/board/de2_115_top.v` (`SELFTEST=1`), `model/fixed.py`. Thêm `tb/g3.do`.

**Interfaces** — Dùng phần TX của `otfs_core` và `fixed_tx`. Tạo phần RX của `otfs_core`: `rxw_we, rxw_addr, rxw_wdata, rx_start, rx_mode, rx_timing, rx_train, rx_busy, rx_done, bits_checked, bit_errors, rx_cycles, clip_rx, flags, inject_err`. Tạo `fixed_rx(rx_iq, prof, timing) -> dict` với khóa `grid_dd`, `bits`, `bits_checked`, `bit_errors`.

- [ ] Viết `tb/g3.do` với các ca:
  - Identity, timing 0: `(bits_checked, bit_errors) == (256, 0)`.
  - `inject_err=1`: `(256, 1)`.
  - Vector dời 5 mẫu, timing 5: `(256, 0)`.
  - `grid_dd` sau `otfs_rx` khớp `fixed_rx` từng bit.
  - Kết quả giữ nguyên đến `tx_start` kế tiếp.
  - `loopback_selftest` với `FRAMES=3`: `pass=1`, `frames_done=3`, `bits_total=768`.

  Chạy `vsim -c -do tb/g3.do`: FAIL.
- [ ] Hiện thực RX và self-test theo spec mục 8.4–8.5. Chạy lại: PASS.
- [ ] Nạp build `SELFTEST=1` và nhấn `KEY[1]`. Đọc bằng SignalTap hoặc In-System Sources & Probes: `frames_done=4000`, `bits_total=1024000`, `errors_total=0`, `LEDG[5]` sáng. Ghi `tx_cycles`, `rx_cycles` của một frame.
- [ ] Commit.

#### G4 — Demo P0 qua một PC và một cổng COM

**Files** — Sửa `rtl/board/{frame_ctrl,de2_115_top}.v`. Thêm `host/{bridge,report}.py`, `tests/test_g4_transport.py`, `tb/g4.do`.

**Interfaces** — Dùng port `otfs_core` (spec mục 8.5), `SerialLink.transact` và `apply_channel`. Tạo:
- `chunks(total_bytes, max_len=512) -> list[tuple[int, int]]`.
- `run_frame(link, prof, case, seed, frame_id) -> FrameResult`, với các trường `frame_id, bits_checked, bit_errors, flags, tx_cycles, rx_cycles, t_uart_tx_s, t_uart_rx_s, t_channel_s, t_total_s`.
- `write_run(run_dir, results)`.
- CLI ở mục 6.3.

- [ ] Viết `tests/test_g4_transport.py`:
  - `chunks(576) == [(0, 512), (512, 64)]` và `chunks(704) == [(0, 512), (512, 192)]`.
  - `SerialLink` trên serial giả trả mỗi lần 1 byte vẫn decode đúng gói.
  - Serial giả dừng giữa gói thì timeout: `SerialLink` gửi `b"\x00"` rồi ném lỗi.
  - `write_run` với tổng `bits_checked == 0` ghi BER là `Không có dữ liệu`.
- [ ] Viết `tb/g4.do`, đóng vai PC bằng các gói đã mã hóa:
  - Mỗi ô "kiểm tham số" trong bảng `frame_ctrl` (spec mục 8.4) có một ca sai, trả đúng status. `state` và `active_frame_id` giữ nguyên.
  - Chuỗi `START_TX → READ_TX ×2 → BEGIN_RX → WRITE_RX ×2 → COMMIT_RX → START_RX(mode 0) → READ_RESULT` với identity trả `bits_checked=256`, `bit_errors=0`.
  - Hai frame liền nhau.
  - `ABORT` giữa `LOAD_RX`, rồi frame mới chạy xong.
  - Lệnh gửi trong `MAKE_TX` trả `BUSY`. `COMMIT_RX` khi thiếu mẫu trả `BAD_STATE`. `SET_CSI` trả `BAD_ARG` vì `caps=0`.
- [ ] Chạy `python -m pytest -q tests/test_g4_transport.py` và `vsim -c -do tb/g4.do`: FAIL. Hiện thực đủ opcode P0 trong `frame_ctrl`, cùng `bridge.py` và `report.py`.
- [ ] Chạy lại hai lệnh: PASS.
- [ ] Nạp board và chạy CLI ở mục 6.3 với 10 frame identity. Kiểm:
  - Có 10 ID riêng biệt, đúng thứ tự.
  - `sum(bits_checked) == 2560` và `sum(bit_errors) == 0`.
  - Màn hình hiện vai trò thiết bị, I/Q trước/sau kênh, trạng thái, bit lỗi/tổng bit và thời gian.

  Chạy thêm `awgn_20` và so BER board với `fixed_rx` trên cùng RX I/Q.
- [ ] Lưu cấu hình, SNR, tap, seed, ID, phiên bản code/bitstream, bộ đếm, `t_uart_tx_s`, `t_uart_rx_s`, `t_channel_s` và cycles vào `runs/<run_id>/`. Commit.

#### G5 — Detector R1 với CSI host

**Files** — `model/{detector,fixed}.py`, `rtl/rx/{tap_ram,phase_nco,chan_apply,chan_adjoint,cg_solver}.v`, `rtl/common/{complex_mac,vec_alu,fixed_div}.v`. Sửa `rtl/common/otfs_core.v` và `rtl/board/frame_ctrl.v` (`SET_CSI`, `START_RX.mode=1`, `caps[2]=1`). Thêm `tests/test_g5_detector.py`, `tb/g5.do`. Cập nhật spec mục 8.8.

**Interfaces** — Dùng port `csi_we, csi_idx, csi_wdata[79:0], csi_count, rx_max_iters, rx_lambda_q16, tap_*, cg_iters, flags` của `otfs_core`. Tap là `{Q, I, phase_inc, delay}` theo `SET_CSI`. Tạo `detect_dense(ydd, taps, lam)` và `detect_cg(ydd, taps, lam, iters) -> (x_hat, iters, flags)`.

- [ ] Chốt port các khối G5, ghi vào spec mục 8.8, rồi viết `tests/test_g5_detector.py` và `tb/g5.do`:
  - Test adjoint `<Hu,v> ≈ <u,Hᴴv>`.
  - CG khớp dense P0 trên fixture đã hội tụ.
  - RTL khớp `model/fixed.py` từng bit.
  - `b=0 → x=0`; mẫu số không hợp lệ → `CG_FAIL`.
  - `START_RX.mode=1` khi chưa `SET_CSI` trả `BAD_ARG`.

  Chạy `python -m pytest -q tests/test_g5_detector.py` và `vsim -c -do tb/g5.do`: FAIL.
- [ ] Hiện thực toán tử và solver theo mục 4.4. Khóa ngưỡng hội tụ, ngưỡng mẫu số và format vector trong `model/fixed.py` trước khi so RTL.
- [ ] Chạy lại: PASS. Đo P0 trên `static_two_tap` rồi `doppler_three_tap`. Lưu BER bypass/R1 trên cùng I/Q, tap đã nạp, clipping, `cg_iters` và cycles. Fixture SNR cao đã khóa phải khôi phục đúng bit. Commit.

#### G6 — Training, đồng bộ và CSI FPGA

**Files** — `model/estimator.py`, `rtl/tx/training_gen.v`, `rtl/rx/{frame_sync,channel_estimator}.v`. Sửa `otfs_core.v` và `frame_ctrl.v` (`caps[0]=caps[1]=1`, build `TRAIN_EN=1`), `host/bridge.py` cho R2. Thêm `tests/test_g6_estimator.py`, `tb/g6.do`. Cập nhật spec mục 8.8.

**Interfaces** — `training_gen` theo spec mục 8.5. `BEGIN_RX.timing=0xFFFF` cần `train=1` và `caps[0]=1`. `START_RX.mode=2` cần `train=1`. `sync_offset`, `tap_count` và bảng tap đọc qua `READ_RESULT`/`READ_TAPS`. Tạo `sync(y, prof)` và `estimate(y, offset, prof)`.

- [ ] Chốt port các khối G6, ghi vào spec mục 8.8, rồi viết test P0 với offset 0/8/16 và 2–3 tap khác delay:
  - Đúng offset, delay và thứ tự tap.
  - Training toàn 0, hoặc chỉ có đỉnh ở offset 17, báo `SYNC_FAIL` với `bits_checked=0`.
  - `BEGIN_RX.timing=0xFFFF` khi `train=0` trả `BAD_ARG`.

  Chạy `python -m pytest -q tests/test_g6_estimator.py` và `vsim -c -do tb/g6.do`: FAIL.
- [ ] Khóa dung sai Doppler/gain và ngưỡng tin cậy bằng reference fixed. Nối training, timing, estimator và detector theo mục 4.3–4.4.
- [ ] Chạy lại: PASS. Demo R2. Lưu trace không có `SET_CSI`, bảng tap, cờ lỗi, counters, và so BER R0/R1/R2 trên cùng I/Q. Commit.

#### G7 — P2 và bàn giao

**Files** — `configs/p2.json`, cấu hình P2 trong `fpga/de2_115/` (`PROFILE_ID=2`, `M=128`, `N=32`, `LCP=16`), bằng chứng trong `runs/<run_id>/`.

**Interfaces** — `HELLO` trả `profile=2, M=128, N=32, Lcp=16`. Có 4.608 mẫu TX dữ liệu và 8.192 bit/frame. Khi bật training có 8.704 mẫu TX và 8.736 mẫu RX (spec mục 8.1).

- [ ] Chạy regression `python -m pytest -q` và các script Questa G0, G2–G6 với vector P2. Thử build P2 bằng Quartus, lưu báo cáo fit và timing ở 50 MHz.
- [ ] Nếu P2 đạt fit/timing, nạp đúng bitstream và chạy identity, AWGN và ca Doppler chọn từ sweep. Kiểm kích thước, số bit, clipping và BER đối chiếu model. Dùng ca 4 tap khi kiểm R2.
- [ ] Bàn giao source, bitstream đã thử, hướng dẫn chạy và bảng đối chiếu P0/P2. Nếu P2 chưa đạt, ghi rõ phần đã kiểm chứng trên P0 và lỗi fit/timing hoặc kiểm thử còn thiếu của P2. Commit.

### 7.3. Fixture chuẩn và ngân sách P2

Đặt một số fixture chuẩn vào `configs/channel_cases.json`. Mỗi tap trong bảng dùng `(delay_samples, doppler_hz, gain)`.

| Ca thử | Tap | Cấu hình và phép so sánh |
|---|---|---|
| `identity` | `(0, 0, 1)` | P0/P2, không training, không nhiễu, offset 0, bypass. Khớp từng bit |
| `awgn_20` | `(0, 0, 1)` | P0/P2, 20 dB, seed nhiễu 41 cho fixture đầu, bypass. Python và FPGA dùng cùng file I/Q nhận để so |
| `static_two_tap` | `(0, 0, 0.85)`, `(1, 0, 0.30−0.10j)` | P0/P2, offset 0, CSI biết trước. Chạy không nhiễu trước, rồi 20 dB |
| `doppler_three_tap` | `(0, 0, 0.85)`, `(1, +500, 0.30−0.10j)`, `(2, −1000, 0.18+0.12j)` | P0/P2, training bật, chạy không nhiễu ở offset 0/8/16. So CSI thật với CSI ước lượng và nghiệm CG với dense ở P0 |
| `doppler_four_tap_p2` | Như ca trên, thêm `(6, +750, 0.15−0.05j)` | P2, training bật, không nhiễu trước rồi sweep SNR. So BER detector với bypass trên cùng seed và I/Q |

PRBS fixture đầu dùng seed `0x12345678`. Chọn và ghi các seed tiếp theo trong manifest. Nếu cần tách sai số solver khỏi sai số biểu diễn CSI, tạo một phiên bản ca thử mà PC áp kênh từ đúng gain và `phase_inc` đã lượng tử hóa theo wire format, rồi nạp cùng bảng đó cho R1. Giữ các ca dùng tap float gốc để đánh giá sai số thực của đường truyền số.

Với P2, một grid 4.096 mẫu phức W=16 cần 16 KiB và buffer data I/Q có CP cần 18 KiB. Hai buffer burst có training theo kích thước ở trên chiếm khoảng 68,1 KiB nếu cấp riêng TX và RX. Bốn vector CG phức W=32 mỗi thành phần chiếm 128 KiB. Các số này chưa gồm RAM biến đổi, alignment khối nhớ và vùng tạm cho `H/Hᴴ`. Theo dõi tổng RAM theo post-fit, chọn chia sẻ RAM khi hai giai đoạn không dùng đồng thời. Tính riêng throughput truyền file, cycles/frame và thời gian thuật toán. Nghiệm thu theo frame không đòi P2 chạy 2 MS/s thời gian thực.

## 8. Cấu trúc repo và bàn giao

| Specs survey | Mốc | Bằng chứng review |
|---|---|---|
| F1, N1 | G1–G3 | Sai số full/reduced, TX bit-exact, loopback FPGA |
| F2, F5, N2, N3, N6, N7 | G3–G4 | Trace UART hai chiều theo frame, ca lỗi, màn hình demo và CSV/JSON cùng ID |
| F3, N4 | G5 | Dense/CG, bảng tap host và BER bypass/R1 |
| F4, N4 | G6 | Offset, bảng tap ước lượng và trace R2 |
| F6, N5 | G2–G4, G7 | Timing/tài nguyên, cycles và thời gian đường truyền, báo cáo P2 |

Khi review plan, xác nhận phạm vi G4/G6/G7, hợp đồng UART và cách khóa ngưỡng fixed-point trước khi triển khai. Đề xuất giữ `DONE=7` trên dây theo bảng giao thức cũ, dành riêng mã 6 vì sơ đồ chỉ có bảy trạng thái. G0/G4 cần dùng cùng bảng mã trong fixture UART.

```text
configs/             p0.json, p2.json, channel_cases.json
model/               float, fixed-point, vector generator
host/                bridge, serial_link, protocol, report
rtl/board/           de2_115_top.v, reset_sync.v
rtl/transport/       UART, FIFO, COBS, CRC, packet endpoint
rtl/common/          otfs_core, RAM, FFT, address, iq_quant, số học phức
rtl/tx/              PRBS, mapper, CP, OTFS TX, training
rtl/rx/              sync, CP remove, OTFS RX, estimator, detector, BER
fpga/de2_115/        project Quartus, QSF, SDC, script build
tb/                  testbench Questa, scoreboard, vectors
tests/               kiểm tra Python và fixtures dùng chung
runs/                log thực nghiệm, dữ liệu lớn bỏ qua trong Git
```

Giao một mốc mỗi lần. Ví dụ prompt cho AI tiếp theo:

> Đọc `docs/design/PLAN_OTFS_DE2_115.md` và kiểm tra hiện trạng repo. Thực hiện G1 cho P0 trước, sau đó kiểm tra P2. Tạo Python model PRBS/QPSK, TX/RX full và reduced, CP, kênh identity/AWGN/đa đường, kiểm tra ordering và xuất vector. Dùng chính xác các quy ước ở mục 3–4. Chạy kiểm tra, ghi lệnh chạy và kết quả. Chỉ đánh dấu phần đã kiểm chứng. Nếu có xung đột giữa bản đặc tả này và README cũ về RF hoặc vị trí detector, dùng bản đặc tả này cho cấu hình một DE2-115. Báo rõ mọi quyết định cần đổi trước khi chốt giao diện với RTL.

Ở mỗi mốc, yêu cầu bàn giao source, lệnh chạy lại được, vector hoặc dữ liệu đo, log pass/fail và các quyết định đã khóa. Từ G2, cập nhật bảng fixed-point theo từng stage, bao gồm format, chuẩn hóa FFT, rounding, saturation và clipping. Từ G3, lưu QSF/SDC, part number và report theo đúng bitstream đã thử. Khi chuyển giữa các AI, dùng mốc nghiệm thu và dữ liệu test làm căn cứ xác nhận tiến độ.

Đối chiếu đặc tả bằng Python/NumPy cho thấy hai đường biến đổi float khớp ở P0 và P2, phép `Hᴴ` đạt kiểm tra adjoint, CG hội tụ về nghiệm dense trên một fixture P0 và công thức training cho đúng timing, Doppler và gain trên fixture không nhiễu. Kiểm tra thêm kích thước header, vector CRC và giới hạn dữ liệu UART. Đây là kiểm tra công thức và định dạng trong kế hoạch. Các mốc G0–G7 cần log triển khai riêng.
