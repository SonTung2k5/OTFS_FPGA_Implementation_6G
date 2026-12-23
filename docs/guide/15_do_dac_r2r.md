# Xem sóng OTFS trước và sau kênh bằng DAC R2R

Mục tiêu của buổi đo là cho thấy hai điều:

1. Kênh do PC mô phỏng làm méo dạng sóng và phổ của tín hiệu OTFS.
2. Bộ thu trên FPGA vẫn khôi phục được bit đã phát. BER do FPGA đếm, app đọc và hiển thị.

**Sóng trên scope là bản phát lại.** FPGA lưu mẫu của frame gần nhất rồi phát lặp ra DAC ở đúng 2 MS/s. Tín hiệu giữa FPGA và PC vẫn đi qua UART. Hãy nói rõ điều này khi demo.

Các giá trị "kỳ vọng" dưới đây lấy từ **mô phỏng Python** hoặc tính toán. Chưa giá trị nào được đo trên board.

| `SW0` | Sóng trên DAC |
|---|---|
| 0 (gạt xuống) | Trước kênh: mẫu FPGA gửi sang PC |
| 1 (gạt lên) | Sau kênh: mẫu PC gửi về FPGA |

## 1. Mạch DAC và nối dây

DAC R2R 8 bit: nhánh bit 2 kΩ, nhánh nối tiếp 1 kΩ, thêm một điện trở 2 kΩ từ nút `DAC[0]` xuống GND.

```text
GND ─2k─┐
DAC[0] ─2k─┤
          1k
DAC[1] ─2k─┤
          1k
DAC[2] ─2k─┤
           ⋮   (DAC[3] đến DAC[6] giống vậy)
          1k
DAC[7] ─2k─┴──── ngõ ra ── CH1
```

Nối vào header **JP5**:

| Tín hiệu | Chân JP5 | GPIO | PIN FPGA |
|---|---:|---|---|
| `DAC[0]`, bit thấp nhất | 13 | `GPIO[10]` | PIN_AC19 |
| `DAC[1]` | 14 | `GPIO[11]` | PIN_AF16 |
| `DAC[2]` | 15 | `GPIO[12]` | PIN_AD19 |
| `DAC[3]` | 16 | `GPIO[13]` | PIN_AF15 |
| `DAC[4]` | 17 | `GPIO[14]` | PIN_AF24 |
| `DAC[5]` | 18 | `GPIO[15]` | PIN_AE21 |
| `DAC[6]` | 19 | `GPIO[16]` | PIN_AF25 |
| `DAC[7]`, bit cao nhất | 20 | `GPIO[17]` | PIN_AC22 |
| `DAC_SYNC`, để trigger | 5 | `GPIO[4]` | PIN_AC21 |
| GND, một dây ra đường GND trên breadboard | 12 | | |

```text
            cột trái           cột phải
hàng 3      5  DAC_SYNC  ●  ●  6
  ...
hàng 6      11 5 V (!)   ●  ●  12 GND
hàng 7      13 DAC[0]    ●  ●  14 DAC[1]
hàng 8      15 DAC[2]    ●  ●  16 DAC[3]
hàng 9      17 DAC[4]    ●  ●  18 DAC[5]
hàng 10     19 DAC[6]    ●  ●  20 DAC[7]
```

> **Chân 11 là 5 V, nằm sát GND và `DAC[0]`.** Nối dây khi board đã tắt nguồn. Dùng đồng hồ kiểm tra chân 11 không thông với chân 12, chân 13 hoặc mạch DAC trước khi bật nguồn.

> **Không kẹp mỏ cá sấu lên header JP5.** Trượt kẹp một chút là chập 5 V xuống mass. Dùng một dây Dupont cái từ chân 12 ra đường GND của breadboard, rồi nối mạch DAC và kẹp mass của cả hai probe tại đó. `DAC_SYNC` cũng đưa ra breadboard bằng dây Dupont.

> Kẹp mass của probe nối thẳng với đất nguồn điện. Chỉ kẹp vào GND.

Jumper **JP6** phải nối 7–8 (3,3 V, mặc định). Xác định chân 1 theo chữ in trên board.

Mỗi chân JP5 có sẵn điện trở bảo vệ 47 Ω. Do đó tại chỗ chuyển mã 127 → 128 điện áp tụt khoảng 12 mV thay vì tăng 12,9 mV. Sai số này giống nhau ở cả hai sóng.

## 2. Nạp FPGA

Build ngày 23/12/2026 bằng `fpga/de2_115/prepare.ps1 -Name dac-scope`, profile P0:

| File | Setup slack thấp nhất | Hold slack thấp nhất | SHA-256 |
|---|---:|---:|---|
| `build/dac-scope/fpga/de2_115/output_files/de2_115.sof` | +0,462 ns | +0,104 ns | `7310016119611E72AE284899D83FBAD4B7B07B1F912FC7A713204F8226DDDFDD` |

```powershell
& D:\quartus2\quartus\bin64\quartus_pgm.exe -m JTAG -o "p;E:\RadioComm\OTFS_FPGA_Implementation_6G\build\dac-scope\fpga\de2_115\output_files\de2_115.sof@1"
```

14 testbench board (`tb/g4_board.do`) và mô phỏng host qua UART đều PASS. Bản `selftest` và `p2` có DAC chưa được build. Thư mục `build/` không nằm trong Git, nên máy khác phải build lại.

`Nap_FPGA.cmd` từ chối file này vì nó so hash với bản demo cũ. Muốn quay lại bản cũ thì chạy `Nap_FPGA.cmd` như thường.

Sau khi nạp, nhấn rồi nhả **KEY0**. `LEDG0` phải nháy.

## 3. Cài đặt scope

Làm mục 4 của [hướng dẫn 13](13_do_oscilloscope_edux1002g.md) trước (probe 10:1, Probe Comp). Sau đó:

| | CH1 | CH2 |
|---|---|---|
| Nối vào | Ngõ ra DAC | `DAC_SYNC`, chân 5 |
| Volt/div | 500 mV | 2 V |
| Vị trí dọc | Offset **1,65 V**, để màn hình phủ khoảng −0,35 đến 3,65 V | Kéo xuống sát đáy màn hình |
| Coupling | DC | DC |

Phải chỉnh offset CH1, vì **[Default Setup]** đặt 0 V ở giữa màn hình. Khi đó phần sóng trên 2 V bị cắt, ảnh sai và FFT cũng sai.

Trigger **CH2**, sườn lên, mức 1,5 V, Mode Normal. Time/div **10 µs**, kéo điểm trigger về khoảng 1 ô từ mép trái.

```text
CH1   ~~~~~ 144 mẫu dữ liệu, 72 µs ~~~~~ ── 1,65 V, 8 µs ── lặp lại
CH2   ‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾|________________|‾‾
```

Mức 0 của tín hiệu nằm ở khoảng 1,65 V. Dải biên độ ±2,0 của mẫu ứng với 0–3,3 V.

## 4. Các bước đo

Luôn đặt **Offset 0**. Offset 8 hoặc 16 làm sóng "sau" bị dịch. Chỉ đọc scope **sau khi app báo xong**, vì trong lúc truyền sóng gồm lẫn mẫu cũ và mới. Sóng giữ lại là của **frame cuối** trong lượt, trùng với đồ thị I trong app.

**Nếu app báo Lỗi, bỏ cả hai sóng và chạy lại một lượt đủ frame.** Khi frame bị hủy giữa chừng, hai vị trí `SW0` có thể thuộc hai frame khác nhau, nên sóng khác nhau dù kênh lý tưởng.

### Bước 1. Kiểm tra mạch DAC

Nhấn rồi nhả KEY0, chưa chạy app. Đặt 20 µs/div.

| Phải thấy | Kỳ vọng |
|---|---|
| Răng cưa thẳng | 0 V đến khoảng 3,29 V, chu kỳ 128 µs |
| Trigger trên CH2 | Mức 1 trong nửa đầu răng cưa, 64 µs |

Bậc nhảy lớn hoặc đoạn đi lùi nghĩa là sai thứ tự dây hoặc sai điện trở. Sửa xong mới đi tiếp.

### Bước 2. Kiểm tra bản nạp và đối chứng

Trong app chọn Board DE2-115, Kênh lý tưởng, R0, Offset 0, 10 frame.

| Phải thấy | Kỳ vọng |
|---|---|
| Kết quả trong app | 0 lỗi / 2.560 bit, không mất hoặc trùng frame |
| `tx_cycles`, `rx_cycles` trong log | 1764 và 1860 |
| Gạt `SW0` | Hai sóng **giống nhau** |

Bước này chứng minh mạch đo không tự tạo ra khác biệt. **Nếu app báo lỗi bit, dừng lại**, chưa dùng bản nạp này để demo.

### Bước 3. Có kênh, không cân bằng

Chọn Đa đường + Doppler, R0, gõ SNR **15**, Offset 0, 10 frame. Lưu ảnh PNG ở `SW0 = 0` và `SW0 = 1`.

| Phải thấy | Kỳ vọng |
|---|---|
| Gạt `SW0` | Hai sóng **khác nhau**, lệch khoảng 188 mV rms, lớn nhất khoảng 650 mV |
| Kết quả trong app | Có lỗi bit, khoảng 17 / 2.560 |

### Bước 4. Cùng kênh, có cân bằng

Chỉ đổi Bộ thu sang **R1**. Giữ nguyên kênh, SNR và số frame.

| Phải thấy | Kỳ vọng |
|---|---|
| Gạt `SW0` | Giống bước 3, vì app dùng lại cùng seed phát và seed nhiễu |
| Kết quả trong app | 0 / 2.560 |

**Câu nói với thầy:** kênh làm méo dạng sóng như trên scope, nhưng detector trên FPGA khôi phục được bit đã phát.

Chạy thử bước 3 và 4 trước buổi demo. Nếu số lỗi trên board khác mô phỏng, ghi số đo thật.

## 5. Đo phổ bằng FFT

Bật FFT của scope: nguồn CH1, dải 0–2 MHz, cửa sổ Hanning. Đặt **100 µs/div trở lên**. Lưu ảnh ở `SW0 = 0` và `SW0 = 1` cho bước 2, bước 3 và một lượt Đa đường tĩnh, R0.

Mức phổ sau kênh so với trước kênh ở frame 10, đơn vị dB:

| Kênh | 12,5–250 kHz | 250–500 kHz | 500–750 kHz | 750 kHz–1 MHz |
|---|---:|---:|---:|---:|
| Lý tưởng | 0 | 0 | 0 | 0 |
| Đa đường tĩnh | +1,0 | +0,3 | −2,2 | −3,9 |
| Đa đường + Doppler, SNR 15 | +2,3 | −0,3 | −4,0 | −3,5 |
| AWGN, SNR 5 | +1,3 | +1,5 | +0,3 | +0,4 |

Phổ gồm các vạch cách nhau 12,5 kHz, vì sóng lặp mỗi 80 µs. So cả dải 250 kHz, đừng so từng vạch.

**Câu nói với thầy:** đa đường hạ phần tần số cao nhiều hơn phần tần số thấp. AWGN không tạo độ dốc như vậy.

## 6. Những gì phép đo này không cho biết

| Đại lượng | Lý do | Lấy ở đâu |
|---|---|---|
| BER | Scope không biết bit gốc | App, từ bộ đếm trong FPGA |
| Doppler | Tối đa 1 kHz, nhỏ hơn khoảng cách vạch 12,5 kHz | Cấu hình kênh, hoặc `READ_TAPS` ở R2 |
| Chòm sao, EVM | DAC chỉ phát I, và là mẫu miền thời gian | File `.iq` |
| SNR | Một sóng không tách được tín hiệu khỏi nhiễu | Giá trị nhập trong app |

## 7. Khi có sự cố

| Hiện tượng | Kiểm tra |
|---|---|
| CH2 luôn 0 V | Đang nạp bản cũ, sai chân 5, hoặc đang giữ KEY0 |
| Vẫn là răng cưa sau khi chạy app | Frame chưa ghi xong RX. Xem app có timeout không |
| Hai sóng khác nhau dù Kênh lý tưởng | Lượt vừa rồi bị Lỗi hoặc timeout, hoặc app chưa chạy xong. Chạy lại đủ frame |
| Đỉnh sóng bị cắt phẳng | Offset CH1 chưa đặt 1,65 V |
| Hai sóng luôn giống nhau | App đang ở Kênh lý tưởng hoặc Mô phỏng Python, hoặc gạt nhầm công tắc |
| Sóng "sau" bị dịch ngang | Offset khác 0 |
| Sóng bị bo tròn | Probe đang ở 1:1 hoặc dây quá dài |
| Sóng trôi ngang | Trigger phải ở CH2, không phải CH1 |

## 8. Phiếu ghi kết quả

```text
Ngày, người đo =
Git commit, SHA-256 của .sof =

B1  Đỉnh răng cưa (V) =             Chu kỳ (µs) =          Có bậc nhảy không =
B2  Lỗi / bit =                     tx_cycles =            rx_cycles =
    Hai sóng giống nhau (có/không) =
B3  Lỗi / bit =                     Vpp trước / sau (V) =
B4  Lỗi / bit =
FFT Kênh =                          Mức 750 kHz–1 MHz trước / sau (dBV) =

Tên ảnh PNG và thư mục runs/ tương ứng =
Đạt / không đạt / chưa đo, lý do =
```

## Nguồn

- [Terasic, DE2-115 User Manual](https://www.cl.cam.ac.uk/teaching/1213/ECAD+Arch/labs/files/DE2_115_User_manual.pdf): `SW` bảng 4-1, JP5 mục 4.8 và bảng 4-12, JP6 bảng 4-11.
- Bản thiết kế: [2026-12-23-dac-r2r-waveform-design.md](../superpowers/specs/2026-12-23-dac-r2r-waveform-design.md).
