# Host PC, Questa và Quartus cho DE2-115

## Chuẩn bị bản tích hợp

Dùng PowerShell từ thư mục gốc, Python 3.10 trở lên, Questa và Quartus trong PATH. Lệnh `python -m pytest -q` ở thư mục gốc kiểm tra host. Để chạy toàn hệ thống, dùng bản tích hợp riêng sau đây.

```powershell
python -m pip install -r host/requirements.txt
python -m pytest -q
$lab = & ./fpga/de2_115/prepare.ps1
Push-Location $lab
python -m pytest -q
```

[prepare.ps1](../../fpga/de2_115/prepare.ps1) sao chép mã nguồn hiện tại từ workspace vào thư mục mới trong `build/`, gồm cả các file mới chưa được Git theo dõi nếu không bị ignore. Board top đã nối `.TRAIN_EN(CORE_TRAIN)` cho `u_core` theo [ghi chú bàn giao](../design/block_specs/NOTE_ban_giao_Khoi.md). Sau khi chỉnh source, chạy lại script từ gốc để tạo bản mới.

## Mô phỏng không cần bo

Trong `$lab`, chạy từng lệnh lần lượt. Mỗi script trả mã khác 0 khi có lỗi.

```powershell
foreach ($g in 0,2,3,4,5,6) {
    vsim -c -do "tb/g$g.do"
    if ($LASTEXITCODE -ne 0) { throw "G$g failed" }
}
python -m tb.host_uart
python -m tb.host_uart --detector
```

- G0 kiểm UART, FIFO, COBS, CRC, packet và HELLO. G2 kiểm TX, cả lõi P0 và so khớp từng mẫu với vector fixed của Huy khi có `tb_vectors_p0.v`.
- G3 kiểm RX, loopback và 4.000 frame P0. G4 kiểm điều khiển frame, lỗi giao thức và đường UART RTL.
- G5/G6 kiểm các khối số học, kênh, CG, training, đồng bộ và estimator. Bài `tb_frame_ctrl_g5` dùng stub. `tb_otfs_core` trong G2/G3 chạy cả R1 và R2 với lõi thật.
- `tb.host_uart` chạy 10 frame identity và 1 frame AWGN qua UART RTL tại 3.125.000 baud để giảm thời gian mô phỏng. `--detector` đưa byte trực tiếp vào FIFO RX và đọc FIFO TX, vẫn qua COBS, CRC, frame_ctrl và DSP. Kết quả ở `runs/*_questa/`. Thời gian tính bằng giây gồm thời gian chờ simulator, không đại diện cho đường truyền COM 115200 baud.
- Đối chiếu phần mềm với chính file RX bằng `model.sweep.compare_runs` của Huy. R0, R1, R2 dùng fixed-point. Chạy `python -m pytest -q tests/test_vectors_rtl.py` với Icarus để đối chiếu từng bit R1/R2.

## Quartus

QSF dùng EP4CE115F29C7, KEY giả định JP7 ở 3,3 V và LED 2,5 V. Đối chiếu part, revision và JP7 với [tài liệu Terasic](https://www.terasic.com.tw/attachment/archive/502/DE2_115_User_manual.pdf#page=36) trước khi nạp. Clock 50 MHz, SDC 20 ns. Từ `$lab` chạy lần lượt P0 đầy đủ, P2 đầy đủ và P0 tự kiểm tra.

```powershell
Push-Location fpga/de2_115
try {
    foreach ($rev in 'de2_115','p2','selftest') {
        quartus_sh --flow compile $rev
        if ($LASTEXITCODE -ne 0) { throw "Build failed: $rev" }
        Get-Content "output_files/$rev.fit.summary","output_files/$rev.sta.summary"
    }
} finally {
    Pop-Location
}
```

`de2_115` và `p2` bật `TRAIN_EN=1`, `CAPS=7`. `selftest` dùng `SELFTEST=1`, `TRAIN_EN=0`, `CAPS=0`. Kiểm tra tất cả setup/hold slack trước khi dùng file `.sof`. Quartus có thể tạo file dù timing không đạt.

## Tại lab

1. Ghi revision, part, phiên bản Quartus/Questa, adapter và tên COM. Đặt SW19 ở RUN và kiểm tra JTAG bằng `jtagconfig`. Nạp file .sof tương ứng bằng Quartus Programmer.
2. Nhấn rồi nhả KEY[0]. Kiểm tra LEDG[0] nháy 1 Hz. Ca echo thô `00 FF 55 AA` cần ảnh echo riêng. Ảnh P0 UART xử lý gói COBS.
3. Với `selftest.sof`, nhấn KEY[1]. LEDG[5] sáng khi đủ 4.000 frame, 1.024.000 bit và 0 lỗi. Ghi bằng chứng trên bo. Build này tắt UART. Muốn đo cycles trên bo ở chế độ này cần quan sát tín hiệu nội bộ, ví dụ qua Signal Tap.
4. Nạp `de2_115.sof` cho P0 UART. Chọn đúng COM trong kết quả liệt kê, thay COM5 trong ví dụ. Baud mặc định 115200, 8N1, tắt flow control.

```powershell
python -m serial.tools.list_ports -v
python -m host.bridge --serial COM5 --profile p0 --probe
python -m host.bridge --serial COM5 --profile p0 --case identity --frames 10 --bitstream de2_115.sof
python -m host.bridge --serial COM5 --profile p0 --case awgn_20 --first-id 11 --bitstream de2_115.sof
```

G4 cần ID 1–10 liên tiếp, 0 lỗi trên 2.560 bit, không lỗi đường truyền. Mỗi run ghi `summary.json`, `frames.csv`, `uart.hex` (mỗi dòng là request và response hex), `<id>_tx.iq` và `<id>_rx.iq` theo thứ tự I rồi Q, signed 16 bit little-endian Q2.14. Dùng đúng file RX để so với `fixed_rx`. Thời gian UART TX gồm các lệnh READ_TX. UART RX gồm BEGIN_RX tới COMMIT_RX. Cycles lấy từ READ_RESULT. BER tổng là tổng lỗi chia tổng số bit hợp lệ. Nếu timeout, kiểm tra trạng thái và dùng ID mới.

## Demo R1 và R2

Kiểm tra probe P0 trả caps=0x7. Nếu thiếu bit, kiểm tra lại revision Quartus và file .sof vừa nạp. Chạy các ca sạch sau identity và AWGN, thay COM5 bằng cổng đã xác nhận.

```powershell
python -m host.bridge --serial COM5 --case static_two_tap --mode 1 --iters 4 --first-id 12 --bitstream de2_115.sof
python -m host.bridge --serial COM5 --case doppler_three_tap --mode 2 --train --offset 8 --iters 4 --first-id 13 --bitstream de2_115.sof
```

## So sánh detector khi có bo

Từ thư mục tích hợp, chọn đúng cổng COM và phiên bản bitstream. Lệnh dưới đây dùng P0.

```powershell
python -m host.compare --serial COM5 --profile p0 --bitstream de2_115.sof --out runs/compare_p0
Pop-Location
```

Lệnh chạy R0/R1 trên `static_two_tap` rồi R0/R1/R2 trên `doppler_three_tap` với offset 0, 8, 16. P2 dùng `doppler_four_tap_p2`. Các ca sạch dùng seed 0x12345678 và tối đa 8 vòng CG. Công cụ kiểm tra trực tiếp các byte RX giữa từng mode, lưu SHA-256, BER, số bit, cờ, offset và chu kỳ trong `comparison.csv`. Chi tiết READ_TAPS nằm trong JSON từng frame theo thứ tự delay, phase_inc, I, Q.

R1 gửi SET_CSI và yêu cầu bảng tap trả về đúng từng bit. R2 dùng timing 0xFFFF, không gửi SET_CSI. Dung sai cho R2 theo `tb_otfs_core` là delay khớp tuyệt đối, phase_inc lệch tối đa 2.000 và I/Q lệch tối đa 60 LSB Q2.14. Khi demo có nhiễu nên dùng SNR từ 30 dB theo ghi chú của Khôi. Chỉ nghiệm thu P2 sau khi có cả báo cáo timing và số đo trên bo.
