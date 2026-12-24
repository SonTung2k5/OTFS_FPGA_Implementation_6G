# Ảnh đo oscilloscope ngày 23/12/2026

Máy Keysight EDUX1002G, đo ngõ ra DAC R2R của DE2-115, bản nạp `build/dac-scope`. Ảnh gốc giữ nguyên, chụp bằng điện thoại.

`SW0` xuống là trước kênh, lên là sau kênh. Sóng là bản FPGA phát lại từ bộ nhớ, chỉ thành phần I, frame 10 của lượt chạy.

## Dùng lại ảnh giữa các bộ thu

- Scope xem tín hiệu **đi vào** bộ thu, nên ảnh không phụ thuộc R0, R1 hay R2. Dùng lại được nếu **cùng kênh và cùng SNR**.
- Ảnh trước kênh dùng chung được cho mọi kênh: frame 10 luôn phát cùng một tín hiệu khi dùng seed mặc định.
- Ảnh 05–08 là SNR 15, ảnh 09–10 là SNR 25. Không ghi lẫn.
- Không so 17 lỗi của R0 (SNR 15) với 0 lỗi của R2 (SNR 25), vì khác mức nhiễu.

## Ảnh gốc, `anh_goc/`

| File | Nội dung | Lượt chạy trong `runs/` | Lỗi / bit | Slide |
|---|---|---|---|---|
| `00_so_do_mach_R2R.png` | Sơ đồ mạch DAC. Nhãn `GPIO[0]–[7]` trong hình là `DAC[0]–[7]`, cắm vào JP5 chân 13–20 | | | Cách đo |
| `01_rang_cua_5V.jpg` | Răng cưa kiểm tra DAC, 5 V/ô | | | Dự phòng |
| `02_rang_cua_500mV.jpg` | Răng cưa kiểm tra DAC, 500 mV/ô. Góc trái có ngón tay, nên cắt bớt | | | Kiểm tra mạch đo |
| `03_da_duong_tinh_R2_truoc_kenh.jpg` | Đa đường tĩnh, `SW0` xuống | `board_gui_20261223_154415_517239` | 0 / 2.560 | Kịch bản 2 |
| `04_da_duong_tinh_R2_sau_kenh.jpg` | Đa đường tĩnh, `SW0` lên | như trên | như trên | Kịch bản 2 |
| `05_doppler_SNR15_R0_truoc_kenh.jpg` | Đa đường + Doppler, SNR 15, `SW0` xuống | `board_gui_20261223_144401_952119` | 17 / 2.560 | Dự phòng |
| `06_doppler_SNR15_R0_sau_kenh.jpg` | Đa đường + Doppler, SNR 15, `SW0` lên | như trên | như trên | Dự phòng |
| `07_doppler_SNR15_R1_truoc_kenh.jpg` | Như 05, bộ thu R1 | `board_gui_20261223_152126_491509` | 0 / 2.560 | Dự phòng |
| `08_doppler_SNR15_R1_sau_kenh.jpg` | Như 06, bộ thu R1 | như trên | như trên | Dự phòng |
| `09_doppler_SNR25_R2_truoc_kenh.jpg` | Đa đường + Doppler, SNR 25, `SW0` xuống | `board_gui_20261223_155134_415636` | 0 / 2.560 | **Kịch bản 3, slide chính** |
| `10_doppler_SNR25_R2_sau_kenh.jpg` | Đa đường + Doppler, SNR 25, `SW0` lên | như trên | như trên | **Kịch bản 3, slide chính** |
| `11_fft_doppler_SNR25_truoc_kenh.jpg` | Phổ, `SW0` xuống. Đường trắng là FFT, 100 kHz/ô, 5 dB/ô | như trên | như trên | Phổ |
| `12_fft_doppler_SNR25_sau_kenh.jpg` | Phổ, `SW0` lên | như trên | như trên | Phổ |
| `14_vpp_truoc_kenh.jpg` | Pk-Pk do scope đo, `SW0` xuống: **2,23 V**, thiết kế 2,04 V. Bỏ qua số Freq, không có nghĩa với sóng này | | | Bảng chỉ số |
| `13_toan_canh_ban_do.jpg` | Toàn cảnh bàn đo, chưa có laptop trong khung hình | | | Cách đo |

## Hình ghép, `hinh_ghep/`

| File | Nội dung |
|---|---|
| `da_duong_tinh_truoc_sau.png` | Chồng ảnh 03 và 04 |
| `doppler_SNR15_truoc_sau.png` | Chồng ảnh 07 và 08 |
| `doppler_SNR25_truoc_sau.png` | **Chồng ảnh 09 và 10, slide chính** |
| `kenh_that_va_FPGA_do.png` | **Ba đường truyền: kênh thật và số FPGA tự đo, 10 frame, lấy từ log board của ảnh 09, 10** |
| `cach_doc_man_hinh.png` | Chú thích cách đọc màn hình, trên ảnh 05 |
| `ban_do_chu_thich.png` | **Ảnh 13 có chú thích từng thiết bị, dùng cho slide** |
| `fft_SNR25_truoc_sau.png` | **Ảnh 11 và 12 nắn thẳng, đánh dấu ba đỉnh, dùng cho slide** |
| `fft_mo_phong_SNR25.png` | Phổ trước và sau kênh, **mô phỏng**, để so với ảnh FFT thật |
| `vi_tri_nut_bam.png` | Đánh số nút trên mặt máy |

Giá trị trong các hình chồng được số hóa từ ảnh chụp. Khi lên slide, ghi chú "số hóa từ ảnh chụp oscilloscope".

## Không dùng, `khong_dung/`

Ảnh chụp lúc cài sai trigger hoặc time/div. Không đưa vào slide.

## Còn thiếu

- [ ] Kênh lý tưởng, `SW0` xuống và lên
- [ ] Xung `core_rx_busy` ở chân 2
- [ ] Màn hình app
