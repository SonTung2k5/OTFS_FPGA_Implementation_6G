# Kiểm tra tích hợp P0 ngày 12/12/2026

Đây là kết quả mô phỏng và biên dịch. Chưa đo trên board. [Hướng dẫn chạy lại](../../docs/guide/11_host_pc_quartus.md).

Dùng lõi TX/RX của `tung/PC` tại `daa975f`, host và script mới trong workspace, board và transport từ bản sao `origin/thanh/board-uart` tại `58703c9`. Mã Git trong JSON là commit nền trước khi thêm host. Không ghép nhánh.

## Python và Questa Intel Starter FPGA Edition 2024.3

| Kiểm tra | Kết quả |
|---|---|
| `python -m pytest -q tests/test_g0_protocol.py` | 17 đạt |
| `python -m pytest -q tests/test_g4_transport.py` | 24 đạt |
| `python -m pytest -q` | 41 đạt |
| `vsim -c -do tb/g2.do` | 8 testbench đạt, gồm 144 mẫu TX P0. Chưa đối chiếu fixed-point từng bit |
| `vsim -c -do tb/g3.do` | 5 testbench lõi đạt, gồm 0/256 và ca bơm lỗi 1/256. Bản tích hợp đạt thêm 3 testbench, gồm 4.000 frame tự kiểm tra, 0 lỗi trên 1.024.000 bit. Frame cuối có TX 1.764 và RX 1.860 chu kỳ |
| `python -m tb.host_uart` | 0 lỗi và 0 cảnh báo Questa. [Identity](identity/summary.json) ID 1–10, 0/2.560 bit lỗi. [AWGN 20 dB](awgn_20/summary.json) ID 11, seed nhiễu 41, 0/256 bit lỗi |
| `vsim -c -do tb/g5.do`, `vsim -c -do tb/g6.do` | Bài điều khiển CSI có stub đạt. Cả hai script báo thiếu testbench DSP, mã thoát 2 |

[Xem log các testbench](benches.txt). Các bài riêng của Thành ở G0 và G4 chạy bằng script tạm dùng `questa.tcl` và chỉnh thứ tự phát A5 trong bản sao `tb_uart_rx` theo hướng dẫn. Script G0 gốc dừng ở `onfinish`. Bài Python ↔ UART RTL dùng BFM gốc, không cần sửa testbench G0.

[Trace UART](uart.hex) có 143 dòng. Đã kiểm lại COBS, CRC, opcode, seq, ID và status của từng cặp. Mô phỏng dùng 3.125.000 baud. Thời gian tính bằng giây trong CSV/JSON gồm thời gian chờ Questa và trao đổi file. Không dùng để suy ra độ trễ phần cứng tại 115200 baud.

Đã kiểm tra độc lập RX float trên cùng mẫu I/Q, bỏ CP theo cột, FFT rồi IFFT trên trục 0 và FFT trên trục 1 với chuẩn trực giao. So bit quyết định theo dấu I/Q với PRBS của từng seed cho cùng số lỗi với RTL ở cả hai ca. File `.iq` bị Git bỏ qua, có thể dựng lại từ payload WRITE_RX của trace. Chưa có `model/fixed.py`.

## Quartus Prime Lite 24.1std.0 Build 1077

[Fit, timing và SHA-256 của các file .sof](../20261212_quartus/). Cả ba build dùng EP4CE115F29C7, clock 20 ns. Số nhân theo đơn vị 9 bit trong báo cáo Quartus. Slack nhỏ nhất trên các góc phân tích, đơn vị ns.

| Build | LE | RAM bit | Nhân 9 bit | Setup | Hold | Lỗi | Cảnh báo |
|---|---:|---:|---:|---:|---:|---:|---:|
| P0 UART R0 | 5.788 | 43.248 | 16 | +0,705 | +0,138 | 0 | 38 |
| P0 SELFTEST | 3.650 | 16.640 | 16 | +0,090 | +0,119 | 0 | 41 |
| P2 UART R0 | 10.636 | 527.344 | 16 | +0,176 | +0,113 | 0 | 39 |

Cảnh báo gồm cắt độ rộng tín hiệu RTL, chân cố định hoặc không dùng và drive strength/slew rate mặc định. Kiểm tra part, revision và JP7 3,3 V trước khi nạp. P2 chỉ thử đường bypass. `jtagconfig` không tìm thấy JTAG. Cả sáu cổng COM liệt kê đều là Bluetooth. LED, echo, HELLO, self-test, BER và timing qua COM thật còn chờ lab.
