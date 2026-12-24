# Thiết kế: xem sóng OTFS trước và sau kênh bằng DAC R2R

Ngày 23/12/2026. Trạng thái: người dùng đã duyệt ngày 23/12/2026, có kèm bước đo FFT.

## 1. Mục đích

Demo cho thầy thấy hai điều:

1. Kênh do PC mô phỏng làm méo dạng sóng OTFS. Bằng chứng là hai dạng sóng trên oscilloscope.
2. Bộ thu trên FPGA vẫn khôi phục được dữ liệu. Bằng chứng là BER do FPGA đếm, PC đọc bằng `READ_RESULT`.

**Đạt khi:** gạt `SW0` thì sóng trên scope đổi giữa "trước kênh" và "sau kênh". Với kênh lý tưởng, hai vị trí cho cùng một sóng.

**Không làm:**

- Không đo BER bằng scope. Không phát thành phần Q. Không phát 4.096 mẫu training.
- Không đổi `otfs_core`, `frame_ctrl`, giao thức UART, code PC.
- Không nạp thử bản P2 (`PROFILE_ID = 2`).

**Phải nói rõ khi demo:** scope hiển thị bản phát lại từ bộ nhớ FPGA, không phải tín hiệu đang truyền. Đường truyền thật giữa FPGA và PC vẫn là UART.

## 2. Các cách đã cân nhắc

| Cách | Ưu điểm | Nhược điểm |
|---|---|---|
| A. Một DAC, phát "trước" rồi "sau" nối tiếp | Thấy cả hai trong một màn hình | Mỗi sóng chỉ chiếm nửa màn hình |
| **B. Một DAC, chọn bằng `SW0` (đã chọn)** | Mỗi sóng chiếm cả màn hình, dễ xem chi tiết, chỉ cần một mạch | Không thấy hai sóng cùng lúc, phải lưu ảnh để so |
| C. Hai DAC phát đồng thời | Chồng hai sóng trực tiếp | Thêm một mạch R2R và 8 chân, hai mạch lệch nhau gây sai khác giả |

Cả hai sóng của cách B đi qua cùng một DAC, nên sai khác nhìn thấy là do kênh, không do mạch.

## 3. Phần cứng

DAC R2R 8 bit của người dùng: nhánh bit 2 kΩ, nhánh nối tiếp 1 kΩ, một điện trở 2 kΩ từ nút LSB xuống GND.

| Tín hiệu | GPIO | PIN FPGA | Chân JP5 |
|---|---|---|---:|
| `DAC[0]` (LSB) | `GPIO[10]` | PIN_AC19 | 13 |
| `DAC[1]` | `GPIO[11]` | PIN_AF16 | 14 |
| `DAC[2]` | `GPIO[12]` | PIN_AD19 | 15 |
| `DAC[3]` | `GPIO[13]` | PIN_AF15 | 16 |
| `DAC[4]` | `GPIO[14]` | PIN_AF24 | 17 |
| `DAC[5]` | `GPIO[15]` | PIN_AE21 | 18 |
| `DAC[6]` | `GPIO[16]` | PIN_AF25 | 19 |
| `DAC[7]` (MSB) | `GPIO[17]` | PIN_AC22 | 20 |
| `DAC_SYNC` | `GPIO[4]` | PIN_AC21 | 5 |
| GND | | | 12 hoặc 30 |
| `SW[0]` | | PIN_AB28 | |

Chân FPGA lấy từ bảng 4-1 và 4-12 của manual Terasic. Cột tên trong bảng 4-12 bị lệch dòng, nên dùng cột `DATA[n]`; cách đọc này khớp với bốn chân `GPIO[3:0]` đang dùng. Bốn chân đó giữ nguyên chức năng.

> Chân 11 của JP5 là **5 V**, nằm cạnh chân 12 (GND) và chân 13 (`DAC[0]`). Nối dây khi board đã tắt nguồn và đo thông mạch trước khi bật. JP6 phải ở 3,3 V (nối 7–8).

**Sai số đã tính trước.** Board có điện trở bảo vệ 47 Ω nối tiếp mỗi chân, nên nhánh bit thực tế là khoảng 2.047 Ω. Tính trên mạch lý tưởng còn lại: tại chỗ chuyển mã 127 → 128, điện áp tụt khoảng 12 mV thay vì tăng 12,9 mV. Sai số này nhỏ so với độ méo cần xem (mục 6) và giống nhau ở cả hai sóng. Dung sai điện trở của mạch thật chưa được đo.

**Tốc độ.** Trở kháng ra khoảng 1 kΩ. Với giả định 50 pF cho probe ×10 và dây, sóng xác lập trong khoảng 0,25 µs, ngắn hơn một mẫu 0,5 µs.

## 4. RTL

### 4.1. Module mới `rtl/board/dac_playback.v`

Module chỉ nghe các tín hiệu đã có ở top, không điều khiển gì trong đường xử lý.

| Việc | Cách làm |
|---|---|
| Lấy sóng "trước" | Khi `frame_ctrl` ở `TX_READY` và PC đọc TX, chép `txr_rdata`. RAM trễ 1 chu kỳ nên dùng địa chỉ đã trễ 1 nhịp |
| Lấy sóng "sau" | Khi `frame_ctrl` ở `LOAD_RX` và `rxw_we = 1`, chép `rxw_wdata` theo `rxw_addr` |
| Bản `SELFTEST = 1` | Không có `frame_ctrl` nên không chép mẫu nào, DAC chỉ phát răng cưa |
| Cửa sổ chép | `LDATA` mẫu cuối của burst, từ `tx_len − LDATA`. Cách này tự bỏ qua training |
| Mã DAC | 8 bit cao của I, đổi sang offset binary: `{~I[15], I[14:8]}`. Dải ±2,0 thành 0–3,3 V, mức 0 ở khoảng 1,65 V |
| Nhịp phát | 25 chu kỳ mỗi mẫu, đúng 2 MS/s |
| Vòng phát P0 | 144 mẫu dữ liệu (72 µs) rồi 16 mẫu ở mức giữa (8 µs), lặp lại mỗi 80 µs |
| `DAC_SYNC` | Mức 1 trong 72 µs dữ liệu. Sườn lên là mẫu đầu tiên, dùng để trigger |
| `SW0` | 0 = trước kênh, 1 = sau kênh. Đi qua bộ đồng bộ 2 flip-flop |
| Trước khi có frame | Từ reset đến khi nhận đủ frame RX đầu tiên, phát răng cưa 0 → 255 để kiểm tra mạch DAC |

Bộ nhớ thêm: 2 × 144 × 8 bit cho P0.

**Giới hạn:** cửa sổ "sau" không bù offset. Demo phải đặt offset 0; đặt 8 hoặc 16 thì sóng "sau" bị dịch đúng bấy nhiêu mẫu.

Trong lúc frame mới đang truyền, sóng là hỗn hợp mẫu cũ và mới. Chỉ đọc scope sau khi app báo xong. Sóng giữ lại là của frame cuối cùng trong lượt. Nếu frame bị hủy giữa chừng, hai sóng có thể thuộc hai frame khác nhau: chạy lại một lượt đủ frame.

### 4.2. File phải đổi

| File | Thay đổi |
|---|---|
| `docs/design/OTFS_FPGA_SPEC_v0.3.md` | Mục 8: thêm cổng `SW[0]`, `DAC[7:0]`, `DAC_SYNC` và module mới. Làm **trước** RTL |
| `rtl/board/dac_playback.v` | File mới |
| `rtl/board/de2_115_top.v` | Thêm ba cổng và một instance |
| `fpga/de2_115/de2_115.qsf` | Thêm file nguồn và 10 chân |
| `fpga/de2_115/de2_115.sdc` | False path cho `SW`, `DAC`, `DAC_SYNC` |
| `tb/tb_dac_playback.v` | Testbench mới |
| `tb/run_icarus.py`, `tb/g4_board.do` | Thêm file và testbench mới |
| `docs/guide/15_do_dac_r2r.md`, `00_muc_luc.md` | Hướng dẫn đo và mục lục |

## 5. Cách kiểm tra

| Bước | Đạt khi |
|---|---|
| Testbench module mới | Răng cưa đúng trước frame đầu; 144 mã phát ra khớp mẫu TX và RX ở cả hai vị trí `SW0`; burst có training vẫn lấy đúng phần dữ liệu; đúng 25 chu kỳ mỗi mẫu |
| Testbench cũ của board | Tất cả PASS như trước |
| Quartus | Build thành công, setup và hold slack dương. Bản GPIO hiện tại có setup slack thấp nhất 0,875 ns |
| Board, kênh lý tưởng, R0, 10 frame | 0 lỗi / 2.560 bit, `tx_cycles` = 1764, `rx_cycles` = 1860, không mất hoặc trùng frame |

Mô phỏng RTL và Quartus làm được trên PC. Bước cuối và toàn bộ mục 6 cần người dùng làm trên board.

## 6. Quy trình đo

**Scope (EDUX1002G):** CH1 = ngõ ra DAC, 500 mV/div, offset 1,65 V. CH2 = `DAC_SYNC`, 2 V/div. Trigger CH2 sườn lên, 1,5 V. 10 µs/div, probe 10:1, coupling DC.

| Bước | Thao tác | Phải thấy |
|---|---|---|
| 1. Kiểm tra DAC | Nạp `.sof`, nhấn rồi nhả KEY0, chưa chạy app. Đổi sang 20 µs/div | Răng cưa thẳng từ 0 V đến khoảng 3,29 V, chu kỳ 128 µs. Bậc nhảy lớn nghĩa là sai dây hoặc sai điện trở |
| 2. Đối chứng | Kênh lý tưởng, R0, offset 0. Gạt `SW0` | Hai sóng giống nhau, 0 lỗi |
| 3. Có kênh, không cân bằng | Đa đường + Doppler, SNR 15, R0, 10 frame. Lưu ảnh ở `SW0 = 0` và `SW0 = 1` | Hai sóng khác nhau, có bit lỗi |
| 4. Có kênh, có cân bằng | Giữ nguyên kênh, SNR và số frame, đổi sang R1 | Sóng "sau" vẫn méo như bước 3, BER giảm |

Giá trị kỳ vọng từ **mô phỏng Python**, seed mặc định của app, 10 frame:

| Bộ thu | Lỗi / bit | Lệch I trước–sau ở frame 10 |
|---|---:|---|
| R0 | 17 / 2.560 | 188 mV rms, lớn nhất 652 mV |
| R1 | 0 / 2.560 | Như trên, vì cùng kênh và cùng nhiễu |

Cặp này chưa chạy trên board. Cần chạy thử trước buổi demo.

### 6.1. Đo phổ bằng FFT

Không cần thêm RTL. Sau bước 2 và bước 3, bật FFT của scope: nguồn CH1, dải 0–2 MHz, cửa sổ Hanning, từ 100 µs/div trở lên. Lưu ảnh ở `SW0 = 0` và `SW0 = 1`. Đo thêm một lượt Đa đường tĩnh, R0.

Mức phổ sau kênh so với trước kênh ở frame 10, đơn vị dB, từ **mô phỏng Python**:

| Kênh | 12,5–250 kHz | 250–500 kHz | 500–750 kHz | 750 kHz–1 MHz |
|---|---:|---:|---:|---:|
| Lý tưởng | 0 | 0 | 0 | 0 |
| Đa đường tĩnh | +1,0 | +0,3 | −2,2 | −3,9 |
| Đa đường + Doppler, SNR 15 | +2,3 | −0,3 | −4,0 | −3,5 |
| AWGN, SNR 5 | +1,3 | +1,5 | +0,3 | +0,4 |

Phổ là các vạch cách nhau 12,5 kHz vì sóng lặp mỗi 80 µs. Vì vậy không đọc được Doppler (tối đa 1 kHz) từ phổ này. Scope cũng không đo được BER, EVM hay chòm sao QPSK.

**Câu kết luận cho thầy:** kênh làm méo dạng sóng và hạ phần tần số cao của phổ, nhưng detector trên FPGA khôi phục được bit đã phát.

## 7. Rủi ro

| Rủi ro | Xử lý |
|---|---|
| Fit lại làm hụt timing | Không nạp bản hụt timing. Thêm thanh ghi tại ngõ vào của module mới rồi build lại |
| `Nap_FPGA.cmd` từ chối `.sof` mới vì so hash | Nạp bằng `quartus_pgm` như bản `gpio-scope`. Giữ nguyên bản demo cũ để quay lại |
| Mạch R2R sai dây hoặc đảo LSB/MSB | Bước 1 phát hiện trước khi chạy OTFS |
| Khó so hai sóng vì không hiện cùng lúc | Lưu ảnh PNG ở hai vị trí `SW0` và đặt cạnh nhau |
