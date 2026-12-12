# Host PC, Questa và Quartus cho DE2-115

## Chạy từ thư mục gốc

Dùng Python 3.10 trở lên. Mỗi lần chạy demo cần đúng một cổng USB–RS-232 DB9. JTAG dùng để nạp chương trình.

```powershell
python -m pip install -r host/requirements.txt
python -m pytest -q
vsim -c -do tb/g2.do
vsim -c -do tb/g3.do
```

G2 dùng testbench TX của Khôi. `tb_otfs_core` so với DFT số thực, dung sai 3 LSB. Bước đối chiếu từng bit vẫn cần `model/fixed.py` và vector G2. Khi thiếu RTL board, G3 chỉ chạy RX và loopback lõi, in `SKIP`. Khi có RTL board, G3 chạy thêm self-test ngắn và 4.000 frame P0 trong Questa.

## Ghép board để mô phỏng hoặc biên dịch

Nhánh `tung/PC` tại `daa975f` thiếu `rtl/board`, `rtl/transport` và testbench tương ứng. Bản đã kiểm tra dùng các thư mục này từ `origin/thanh/board-uart` tại `58703c9`. Có thể tạo bản tích hợp riêng trong thư mục output bị Git bỏ qua. Lệnh dưới đây không đổi nhánh. Dùng tên thư mục mới cho mỗi lần chạy.

```powershell
$lab = New-Item -ItemType Directory "fpga/de2_115/output_files/lab-$(Get-Date -Format yyyyMMddHHmmss)" -Force
git archive --format=zip -o "$lab/board.zip" 58703c9 rtl/board rtl/transport tb
Expand-Archive "$lab/board.zip" -DestinationPath $lab
Copy-Item rtl/common,rtl/tx,rtl/rx -Recurse -Destination "$lab/rtl"
Copy-Item host,model,configs -Recurse -Destination $lab
Copy-Item tb/*.do,tb/*.tcl,tb/host_uart.py,tb/tb_host_uart.v,tb/tb_p0_long.v -Destination "$lab/tb"
New-Item -ItemType Directory "$lab/fpga/de2_115" -Force
Copy-Item fpga/de2_115/de2_115.* -Destination "$lab/fpga/de2_115"
Push-Location $lab
vsim -c -do tb/g3.do
python -m tb.host_uart
vsim -c -do tb/g5.do
vsim -c -do tb/g6.do
```

`tb.host_uart` nối Python với `de2_115_top` qua BFM UART của Thành. Từng request và response đi qua UART RTL, COBS và CRC32. Tốc độ mô phỏng 3.125.000 baud để giảm thời gian chạy. Log ở `runs/*_questa/` ghi thời gian chờ trình mô phỏng. G5/G6 chạy bài điều khiển CSI nếu có, trả mã 2 khi thiếu testbench DSP. Cần kiểm tra lại tên testbench khi Khôi bàn giao.

Trên Questa 2024.3, `tb/g0.do` và `tb/g4_board.do` của bản `58703c9` gọi `onfinish stop` quá sớm. Khi chạy trên bản sao, dùng `vsim -onfinish stop` cho từng thiết kế và kiểm tra `runStatus -full` như [questa.tcl](../../tb/questa.tcl). Trong `tb_uart_rx.v`, nhánh phát A5 của bài tự kiểm BFM cần chờ `#1` trước khi gửi để nhánh nhận kịp chờ cạnh xuống. Không thay đổi RTL để xử lý lỗi testbench này.

## Quartus

Đối chiếu part, revision, JP7 và tên chân theo [Terasic DE2-115 User Manual, bảng 4-2 và 4-3](https://www.terasic.com.tw/attachment/archive/502/DE2_115_User_manual.pdf#page=36). QSF giả định EP4CE115F29C7, KEY ở 3,3 V theo JP7, LED ở 2,5 V. Clock 50 MHz. SDC chỉ loại đường bất đồng bộ ở chân và ngõ ra không có clock ngoài.

```powershell
Push-Location fpga/de2_115
quartus_sh --flow compile de2_115
# Tạo hai project riêng, giữ nguyên mặc định P0 UART
foreach ($rev in 'selftest','p2') {
    $param = if ($rev -eq 'selftest') { 'SELFTEST 1' } else { 'PROFILE_ID 2' }
    $name = $param.Split(' ')[0]
    (Get-Content de2_115.qsf) -replace "$name 0",$param | Set-Content "$rev.qsf" -Encoding ascii
    'PROJECT_REVISION = "' + $rev + '"' | Set-Content "$rev.qpf" -Encoding ascii
    quartus_sh --flow compile $rev
}
Pop-Location
Pop-Location
```

Kiểm tra `output_files/*.fit.summary` và `*.sta.summary` cho từng build. Cả ba cấu hình chỉ hỗ trợ R0. Cần RTL detector, training và estimator thật trước khi bật các bit CAPS tương ứng.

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

## Khi có R1 và R2

Giữ nguyên seed và bật training cho cả ba mode để so trên cùng I/Q. Với R1 không có training có thể dùng `--case static_two_tap --mode 1`. Tham số khởi đầu là 8 vòng CG, λ Q16.16 theo kế hoạch và gain tap Q2.14. Mỗi tap trong JSON là `[delay_samples, doppler_hz, gain_i, gain_q]`. Đối chiếu với Huy khi tích hợp model.

```powershell
foreach ($offset in 0,8,16) {
    foreach ($mode in 0,1,2) {
        python -m host.bridge --serial COM5 --case doppler_three_tap --mode $mode --train --offset $offset
    }
}
```

R1 gửi SET_CSI. R2 dùng timing 0xFFFF và đọc READ_TAPS sau DONE. Bảng tap nhận lưu lần lượt delay, phase_inc, I, Q. Khi có lỗi đồng bộ, CSI hoặc CG, xem cờ từng frame và số frame lỗi trong JSON. Chỉ nghiệm thu P2 sau khi xác minh build, timing và log trên bo.
