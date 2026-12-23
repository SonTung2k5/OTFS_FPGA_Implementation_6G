# Kế hoạch đo DE2-115 bằng Keysight EDUX1002G

Mục tiêu của buổi đo là lấy bằng chứng độc lập với phần mềm cho ba điều:

1. Đường RS-232 giữa PC và board chạy đúng mức điện, đúng 115200 baud, đúng gói tin.
2. Mỗi frame trên dây diễn ra đúng thứ tự: FPGA gửi mẫu TX, PC gửi mẫu RX, FPGA trả kết quả.
3. Lõi OTFS tính xong trong vài chục đến vài trăm µs, khớp với số chu kỳ FPGA tự báo.

**Scope không hiển thị dạng sóng I/Q hay BER.** Các bản nạp trong file này không xuất I/Q ra DAC. Muốn xem sóng I trước và sau kênh, dùng bản nạp có DAC trong [hướng dẫn 15](15_do_dac_r2r.md). Mẫu I/Q nằm trong các byte UART, nên xem I/Q bằng đồ thị trong app và BER bằng `frames.csv`.

| Phần | Thí nghiệm | Cần gì trên board | Trạng thái |
|---|---|---|---|
| A | 1–3: đo RS-232 tại DB9 | Bản `de2_115.sof` hiện có | Làm được ngay |
| B | 4–6: đo thời gian lõi OTFS tại GPIO | Bản nạp có 4 chân GPIO trong `build/gpio-scope` | Đã build, chưa nạp thử trên board. Xem [mục 3](#gpio) |

Các giá trị "kỳ vọng" dưới đây lấy từ RTL, mô phỏng Questa hoặc log board ngày 16/12/2026. Chưa giá trị nào được đo bằng scope.

## 1. Chuẩn bị

- [ ] EDUX1002G, 2 probe N2142A, USB lưu ảnh
- [ ] Breakout DB9 đực–cái, nối thẳng, có điểm kẹp cho chân 2, 3, 5
- [ ] 4 dây Dupont cái (đầu cái cắm vào JP5, đầu kia để kẹp probe). Nên dùng dây đen cho mass
- [ ] DE2-115, nguồn, cáp USB-Blaster, adapter USB–RS-232, laptop có app demo

### Những giới hạn của máy cần nhớ

| Thông số EDUX1002G | Giá trị | Ảnh hưởng đến buổi đo |
|---|---|---|
| Kênh, băng thông | 2 kênh, 50 MHz | Đủ cho UART và xung busy. Không đủ để đánh giá clock 50 MHz |
| Lấy mẫu tối đa | 1 GSa/s | Tốc độ thực giảm khi tăng time/div |
| Bộ nhớ | 100 kpts, hai kênh cùng bật thì chia đôi | Khoảng 50 kpts mỗi kênh. Không thể vừa xem cả frame vừa đọc từng bit |
| Segmented memory | Không có | Mỗi lần bấm **[Single]** bắt một sự kiện |
| Giải mã UART/RS232 | Tùy chọn, cần license EMBD | Không có license vẫn làm được mọi thí nghiệm, đọc bit bằng cursor |

Tốc độ lấy mẫu ước tính khi bật hai kênh và bấm **[Single]**. Số thực hiện ở bên phải màn hình.

| Time/div | Cả màn hình | Lấy mẫu | Mẫu trên một bit UART | Dùng để |
|---|---:|---:|---:|---|
| 10 µs | 100 µs | 500 MSa/s | 4340 | Đo bit, đo xung busy |
| 1 ms | 10 ms | 5 MSa/s | 43 | Đọc một cặp hỏi–đáp |
| 50 ms | 500 ms | 100 kSa/s | 0,9 | Chỉ xem các cụm, không đọc bit |

## 2. Nối dây phần A: RS-232 tại DB9

> **An toàn.** Kẹp mass của probe nối thẳng với vỏ máy và dây đất nguồn điện. Hai kẹp mass cũng nối chung với nhau bên trong scope. Chỉ kẹp mass vào GND của board. Không kẹp mass vào chân tín hiệu, 5 V hoặc 3,3 V vì sẽ chập mạch. Không cắt chân đất của phích cắm scope. Nếu không chắc laptop, board và scope có chung thế đất an toàn, nhờ kỹ thuật viên kiểm tra trước.

Nối khi **board đã tắt nguồn**, kẹp mass trước, đầu đo sau.

```text
                        breakout DB9
Laptop ─ USB–RS-232 ────┬──┬──┬──── DB9 (J6) trên DE2-115
                        │  │  │
                 chân 3 ┘  │  └ chân 5 (GND) ── kẹp mass CH1 và CH2
             (PC → FPGA)   │
                 │      chân 2 (FPGA → PC)
                CH1        │
                          CH2
```

| Scope | Chân DB9 | Tín hiệu | Đường đi trên board |
|---|---|---|---|
| CH1 | 3 | PC gửi sang FPGA | J6 → ZT3232 → `UART_RXD`, PIN_G12 |
| CH2 | 2 | FPGA gửi về PC | `UART_TXD`, PIN_G9 → ZT3232 → J6 |
| Mass CH1, CH2 | 5 | GND | |

Bảng này theo hình 4-24 của manual Terasic, với breakout nối thẳng. [Hướng dẫn 12](12_board_bringup.md) gán CH1 và CH2 ngược lại. Khi làm theo file này, dùng bảng trên và ghi rõ vào phiếu đo.

<a id="gpio"></a>

## 3. Nối dây phần B: GPIO trên JP5

### 3.1. Bản nạp có GPIO

`de2_115_top` xuất bốn chân chỉ xuất ([đặc tả mục 8.3](../design/OTFS_FPGA_SPEC_v0.3.md)):

| Chân | PIN FPGA | Tín hiệu | Ý nghĩa |
|---|---|---|---|
| `GPIO[0]` | PIN_AB22 | `core_tx_busy` | Mức 1 khi lõi đang tạo frame phát |
| `GPIO[1]` | PIN_AC15 | `core_rx_busy` | Mức 1 khi lõi đang xử lý frame thu |
| `GPIO[2]` | PIN_AB21 | `UART_TXD` | Bản sao đường FPGA → PC, mức 3,3 V |
| `GPIO[3]` | PIN_Y17 | `UART_RXD` | Bản sao đường PC → FPGA, mức 3,3 V |

Build ngày 16/12/2026 bằng `fpga/de2_115/prepare.ps1 -Name gpio-scope`, file nằm trong `build/gpio-scope/fpga/de2_115/output_files/`:

| File | Setup slack thấp nhất | Hold slack thấp nhất | SHA-256 |
|---|---:|---:|---|
| `de2_115.sof` | +0,875 ns | +0,084 ns | `56602F6CFAF2E029ADD2380E10AA5FDF3335D05136806AB89E297B8D9F38CADF` |
| `selftest.sof` | +0,502 ns | +0,130 ns | `EDA66346A96DDDE48F41143D6C3B107FD30C577D02A87B6D441163D0C026CE2A` |

Nạp bằng Quartus Programmer, hoặc:

```powershell
& D:\quartus2\quartus\bin64\quartus_pgm.exe -m JTAG -o "p;E:\RadioComm\OTFS_FPGA_Implementation_6G\build\gpio-scope\fpga\de2_115\output_files\selftest.sof@1"
```

```powershell
& D:\quartus2\quartus\bin64\quartus_pgm.exe -m JTAG -o "p;E:\RadioComm\OTFS_FPGA_Implementation_6G\build\gpio-scope\fpga\de2_115\output_files\de2_115.sof@1"
```

`Nap_FPGA.cmd` sẽ từ chối hai file này vì nó so hash với bản không có GPIO.

13 testbench board (`tb/g4_board.do`) đều PASS sau khi sửa. Bản `p2` chưa build lại.

### 3.2. Vị trí chân trên JP5

Xem hình 4-15 của manual. Đặt board sao cho chữ và thứ tự chân giống hình, hàng 1 ở trên cùng. **Xác định chân 1 theo chữ in trên board**, vì nhìn ngược đầu sẽ cắm nhầm.

```text
            cột trái        cột phải
hàng 1      GPIO[0]  ●  ●   GPIO[1]
hàng 2      GPIO[2]  ●  ●   GPIO[3]
hàng 3      GPIO[4]  ●  ●   GPIO[5]
hàng 4      GPIO[6]  ●  ●   GPIO[7]
hàng 5      GPIO[8]  ●  ●   GPIO[9]
hàng 6      5 V  (!) ●  ●   GND   ◄── mass của cả hai probe
  ...
hàng 15     3,3 V (!)●  ●   GND
```

| Scope | Cắm vào JP5 | Dùng cho |
|---|---|---|
| CH1 | hàng 1 cột trái, `GPIO[0]` | Thí nghiệm 4, 5 |
| CH2 | hàng 1 cột phải, `GPIO[1]` | Thí nghiệm 4, 5 |
| Mass CH1, CH2 | hàng 6 cột phải, GND | Mọi phép đo ở JP5 |

> **Chân GND hàng 6 nằm ngay cạnh chân 5 V.** Không kẹp mỏ cá sấu trực tiếp lên header. Cắm dây Dupont cái vào từng chân rồi kẹp probe ở đầu kia. Dùng đồng hồ kiểm tra dây mass thông với chân 5 của DB9 trước khi bật nguồn.

Kiểm tra jumper **JP6** đang nối 7–8, tức 3,3 V (mặc định). JP6 quyết định mức điện của JP5, khác với JP7.

**Nếu không có breakout DB9**, bản nạp này vẫn cho phép làm thí nghiệm 1–3: đo `GPIO[3]` bằng CH1 và `GPIO[2]` bằng CH2. Khi đó tín hiệu là 0–3,3 V, mức nghỉ **cao**, ngược cực với DB9. Cách này không kiểm tra được mức điện RS-232.

## 4. Cài đặt scope trước khi đo

1. Bấm **[Default Setup]**.
2. Gạt cả hai probe sang **10:1**. Trên máy vào **[1] > Probe** và **[2] > Probe**, đặt tỉ lệ **10:1**. Hai nơi phải giống nhau, nếu không điện áp sai 10 lần.
3. Móc probe vào cực **Demo, Probe Comp**, mass vào cực đất bên cạnh. Chạy **[1] > Probe > Probe Check** và chỉnh đến khi sóng vuông phẳng góc. Làm lại với kênh 2.
4. Cả hai kênh: Coupling **DC**, BW Limit **bật**.
5. **[Trigger]**: Type **Edge**, sườn **lên**, Mode **Normal**. Mode Auto sẽ tự quét trước khi sự kiện đến.

| | Phần A, DB9 | Phần B, GPIO |
|---|---|---|
| Volt/div | 5 V | 1 V |
| Mức trigger | 0 V | 1,5 V |
| Mức nghỉ | Âm | 0 V với busy, 3,3 V với UART |

Với mỗi phép đo, bấm **[Single]** trước rồi mới bấm nút trong app hoặc trên board. Kéo điểm trigger về khoảng 1–2 ô tính từ mép trái. Lưu ảnh bằng **[Save/Recall] > Save > Format > PNG**.

**Nếu máy có license EMBD**, vào **[Bus]**, chọn Serial, Mode **UART/RS232**: Rx = CH1, Tx = CH2, 8 bit, Parity None, 115200, Bit Order **LSB**, Base Hex. Polarity là **Idle low** tại DB9 và **Idle high** tại GPIO. Ngưỡng 0 V tại DB9, 1,5 V tại GPIO.

## 5. Các thí nghiệm

### Thí nghiệm 1. Mức điện và tốc độ bit

**Chứng minh:** dây RS-232 đúng mức điện, PC và FPGA cùng chạy 115200 baud.

- **Bản nạp:** `de2_115.sof`. Nhấn rồi nhả KEY0.
- **Scope:** CH1 = chân 3, CH2 = chân 2, trigger CH1, 10 µs/div.
- **Thao tác:** **[Single]** → bấm **HELLO** trong app. Sau đó đổi trigger sang CH2 và làm lại.

Byte đầu của gói HELLO là `03`. Trên DB9, điện áp dương là bit 0 và âm là bit 1:

```text
        start  1   1   0   0   0   0   0   0  stop  start…
 +V     ┌───┐       ┌───────────────────────┐     ┌───
  0 ────│   │───────│                       │─────│
 −V ────┘   └───────┘                       └─────┘
        8,68   17,36          52,08          8,68      µs
```

| Phải thấy | Kỳ vọng | Cách đo |
|---|---|---|
| Mức nghỉ và bit 1 | Thấp hơn −3 V | Cursor Y ở đoạn phẳng |
| Start bit và bit 0 | Cao hơn +3 V | Cursor Y ở đoạn phẳng |
| Độ rộng start bit | 8,68 µs ± 2 % | **[Meas]** + Width hoặc cursor X |
| Một byte, từ start đến start kế tiếp | 86,8 µs nếu hai byte liền nhau | Cursor X |

### Thí nghiệm 2. Hỏi và đáp HELLO

**Chứng minh:** PC hỏi trước, FPGA trả lời sau, đúng độ dài gói.

- **Scope:** như thí nghiệm 1, trigger CH1, 1 ms/div.
- **Thao tác:** **[Single]** → bấm **HELLO**.

| Phải thấy | Kỳ vọng |
|---|---|
| Cụm thứ nhất trên CH1 | 18 byte, khoảng 1,56 ms |
| Cụm thứ hai trên CH2, sau CH1 | 31 byte, khoảng 2,69 ms |
| Khoảng trống giữa hai cụm | Ghi lại, không có giá trị dự đoán |
| Hai kênh không gửi chồng nhau | PC chờ trả lời rồi mới gửi lệnh kế |

App gửi tiếp lệnh GET_STATUS nên bên phải có thể xuất hiện thêm một cặp hỏi–đáp.

Nếu giải mã được, so với các byte đúng của lệnh HELLO đầu tiên:

```text
CH1: 03 01 01 01 01 01 01 01 01 01 01 01 05 C0 55 FE 21 00
```

Byte `00` cuối gói dễ nhận bằng mắt: mức dương kéo dài 9 bit, khoảng 78 µs. Không byte nào khác trong gói có mức dương dài như vậy, do gói được mã hóa COBS.

### Thí nghiệm 3. Toàn cảnh một frame

**Chứng minh:** dữ liệu I/Q thực sự đi từ FPGA sang PC rồi quay về, và phần lớn thời gian demo là thời gian UART.

- **Thao tác:** chọn Kênh lý tưởng, R0, offset 0, **1 frame**.
- **Scope:** trigger CH1, 50 ms/div, **[Acquire] > Acq Mode > Peak Detect**. **[Single]** → **Chạy trên FPGA**.

```text
CH1  ▌▌▌ ▌         ▌  ▌████████████ █████ ▌▌▌▌▌   PC → FPGA
CH2   ▌▌▌ ████████████ ██           ▌     ▌▌▌▌▌   FPGA → PC
          └ FPGA gửi TX ┘└─ PC gửi RX ──┘ kết quả
```

| Phải thấy | Kỳ vọng |
|---|---|
| Hai cụm dài trên CH2, 535 và 87 byte | 46,4 ms và 7,6 ms |
| Sau đó hai cụm dài trên CH1, 534 và 214 byte | 46,4 ms và 18,6 ms |
| Toàn bộ giai đoạn FPGA gửi TX | Gần `t_uart_tx_s`, log trước đó: 65–68 ms |
| Toàn bộ giai đoạn PC gửi RX | Gần `t_uart_rx_s`, log trước đó: 90–99 ms |
| Cả frame | Gần `t_total_s`, log trước đó: thường 211–233 ms, có một frame 282 ms |

Nếu cần đo chính xác độ rộng từng cụm, bắt lại ở 10 ms/div. So với `frames.csv` của **chính lượt vừa đo**.

**Tùy chọn:** chạy Đa đường + Doppler, 1 frame, 500 ms/div. Hai giai đoạn dài thành khoảng 1,75 s và 1,79 s vì frame mang thêm 4.096 mẫu training.

### Thí nghiệm 4. Nhịp TX và RX của lõi trong selftest

**Chứng minh:** lõi OTFS tự phát rồi tự thu liên tục, đúng thời gian thiết kế, không cần PC.

- **Bản nạp:** `selftest.sof` **trong `build/gpio-scope`**. Nhấn rồi nhả KEY0.
- **Scope:** CH1 = `GPIO[0]`, CH2 = `GPIO[1]`, trigger CH1 sườn lên, 20 µs/div.
- **Thao tác:** **[Single]** → nhấn KEY1.

```text
CH1 TX busy  ┌────────┐          ┌────────┐
         ────┘ 35,28  └──────────┘        └───
CH2 RX busy              ┌────────┐          ┌──
         ────────────────┘ 37,20  └──────────┘
                      3,56                       µs
             └───── một frame 76,06 ────┘
```

| Phải thấy | Chu kỳ | Kỳ vọng ở 50 MHz |
|---|---:|---:|
| Độ rộng TX busy | 1764 | 35,28 µs |
| Khe giữa TX và RX (chép mẫu) | 178 | 3,56 µs |
| Độ rộng RX busy | 1860 | 37,20 µs |
| Chu kỳ một frame | 3803 | 76,06 µs |
| Cả lượt 4.000 frame, xem ở 50 ms/div | 15.212.000 | 304,2 ms |
| Sau khi xong | | LEDG5 sáng |

Hai xung không bao giờ chồng nhau vì TX và RX dùng chung khối FFT.

### Thí nghiệm 5. Thời gian xử lý của R0, R1, R2

**Chứng minh:** bộ thu càng phức tạp thì tính càng lâu, và bộ đếm chu kỳ trong FPGA đúng với thời gian thật. Đây là hình nên đưa vào báo cáo nhất.

- **Bản nạp:** `de2_115.sof` **trong `build/gpio-scope`**. Nhấn rồi nhả KEY0.
- **Scope:** CH1 = `GPIO[0]`, CH2 = `GPIO[1]`. Trigger **CH2** sườn lên. 10 µs/div cho xung dưới 80 µs, 50 µs/div cho xung dài hơn.
- **Thao tác:** offset 0, **1 frame** mỗi lượt. **[Single]** → **Chạy trên FPGA**. Đo bằng **[Meas]** + Width.

Độ rộng RX busy kỳ vọng, tính từ `rx_cycles` trong log board ngày 16/12:

| Kênh | R0 | R1 | R2 |
|---|---:|---:|---:|
| Kênh lý tưởng | 37,20 µs | 57,12 µs | 80,94 µs |
| AWGN 20 dB | 37,20 µs | 57,12 µs | 80,94 µs |
| Đa đường tĩnh | 37,20 µs | 201,96 µs | 227,18 µs |
| Đa đường + Doppler | 37,20 µs | 268,34 µs | 294,96 µs |

Nếu ít thời gian, chỉ đo hàng cuối. Đổi trigger sang **CH1** để đo TX busy: 35,28 µs khi không có training, 117,22 µs khi có training (mọi lượt R2 và mọi lượt Đa đường + Doppler).

**Đối chiếu:** `độ rộng (µs) × 50` phải bằng `tx_cycles` hoặc `rx_cycles` trong `frames.csv` của cùng lượt, sai lệch không quá 0,5 %.

TX busy và RX busy của cùng một frame cách nhau hơn 100 ms, nên không thể xem rõ cả hai trong một ảnh như thí nghiệm 4.

### Thí nghiệm 6. Từ lệnh của PC đến lúc lõi chạy

**Chứng minh:** lõi bắt đầu tính sau khi nhận trọn gói lệnh.

- **Scope:** CH1 = `GPIO[3]` (PC → FPGA), CH2 = `GPIO[0]` (TX busy). Trigger CH2 sườn lên, 500 µs/div, điểm trigger ở **giữa** màn hình.
- **Thao tác:** Kênh lý tưởng, R0, 1 frame.

| Phải thấy | Kỳ vọng |
|---|---|
| Cụm START_TX trên CH1, nằm trước trigger | 23 byte, khoảng 2,00 ms |
| TX busy lên sau khi cụm kết thúc | Ghi độ trễ, không có giá trị dự đoán |
| Không có TX busy khi gói chưa xong | FPGA kiểm CRC trước khi nhận lệnh |

## 6. Trình tự buổi đo

| Bước | Việc | Chỉ đi tiếp khi |
|---|---|---|
| 1 | Chưa gắn probe, chạy Kênh lý tưởng R0 10 frame | 0 lỗi / 2.560 bit |
| 2 | Cài scope theo mục 4 | Sóng Probe Comp vuông góc |
| 3 | Tắt board, nối dây phần A, bật và nạp lại `de2_115.sof` | HELLO thành công khi đã gắn probe |
| 4 | Thí nghiệm 1, 2, 3 | Ba ảnh rõ, đã lưu USB |
| 5 | Tắt board, nối dây phần B, kiểm tra GND và JP6 | Mass thông với GND, không chạm 5 V |
| 6 | Nạp `selftest.sof` có GPIO, thí nghiệm 4 | LEDG5 sáng |
| 7 | Nạp `de2_115.sof` có GPIO, chạy lại 10 frame | 0 lỗi / 2.560 bit |
| 8 | Thí nghiệm 5, 6 | Độ rộng khớp `frames.csv` |
| 9 | Tắt board, tháo đầu đo trước, mass sau | |

Board mất cấu hình mỗi lần tắt nguồn, nên phải nạp lại.

## 7. Khi không thấy tín hiệu

| Hiện tượng | Kiểm tra |
|---|---|
| Scope đứng chờ, không bắt được | Mức trigger, đúng kênh trigger, đã bấm **[Single]** trước khi bấm nút. Tạm đổi Mode sang Auto để xem mức nghỉ |
| CH1 có cụm, CH2 im lặng | Đang nạp selftest (bản này tắt UART), hoặc chưa nhấn KEY0 |
| Cả hai kênh im lặng | Sai COM, adapter chưa cắm, hoặc app đang ở Mô phỏng Python |
| Điện áp sai 10 lần | Công tắc trên probe khác tỉ lệ trên máy |
| Giải mã UART ra byte vô nghĩa | Sai Polarity, sai Bit Order, hoặc time/div quá lớn. Dùng từ 1 ms/div trở xuống |
| GPIO luôn 0 V | Đang nạp bản cũ chưa có GPIO, cắm ngược đầu JP5, hoặc JP6 sai |
| App timeout sau khi gắn probe | Tắt nguồn, tháo probe, kiểm tra chập chân 2, 3, 5 |

## 8. Phiếu ghi kết quả

```text
Ngày, người đo =
Git commit, SHA-256 của .sof =
License EMBD (có/không), tỉ lệ probe =

TN1  Mức nghỉ CH1/CH2 (V) =            Mức dương CH1/CH2 (V) =
     Bit CH1/CH2 (µs) =                Sai số so với 8,68 (%) =
TN2  Gói hỏi (ms) =                    Gói đáp (ms) =          Khoảng trống (ms) =
TN3  Giai đoạn TX (ms) =               t_uart_tx_s trong CSV =
     Giai đoạn RX (ms) =               t_uart_rx_s trong CSV =
TN4  TX busy =        Khe =            RX busy =               Chu kỳ frame (µs) =
TN5  Kênh / bộ thu =                   Độ rộng RX (µs) =       × 50 =        rx_cycles =
TN6  Trễ từ cuối gói START_TX đến TX busy (µs) =

Tên ảnh PNG và thư mục runs/ tương ứng =
Đạt / không đạt / chưa đo, lý do =
```

**Câu kết luận cho báo cáo, điền bằng số đo thật:** với kênh lý tưởng và R0, lõi FPGA mất … µs để phát và … µs để thu, trong khi cả frame mất … ms. Phần còn lại chủ yếu là thời gian truyền UART 115200 baud và độ trễ của PC.

## Nguồn

- [Keysight, InfiniiVision 1000 X-Series User's Guide](https://www.manufakturet.create.aau.dk/digitalAssets/819/819398_user-manual-keysight1000x.pdf), 54612-97015: bảng model trang 3, an toàn trang 14, trigger trang 51–53, UART trang 80–81, lưu file trang 82–83.
- [Terasic, DE2-115 User Manual](https://www.cl.cam.ac.uk/teaching/1213/ECAD+Arch/labs/files/DE2_115_User_manual.pdf): JP5 hình 4-15 trang 46, JP6 bảng 4-11 trang 47, RS-232 hình 4-24 trang 55.
- Số chu kỳ và thời gian UART: `frames.csv` trong các thư mục `runs/board_gui_20261216_*`.
