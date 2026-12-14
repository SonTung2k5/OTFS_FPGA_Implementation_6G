# Kiểm tra tích hợp P0 ngày 14/12/2026

Dùng [quy trình tích hợp](../../docs/guide/11_host_pc_quartus.md) trên e4d2da0 và thay đổi của Tùng trong workspace. RTL board, packet endpoint hai chiều và testbench liên quan lấy từ 58703c9, nối TRAIN_EN ở u_core trong bản sao. Model, test Python và vector của Huy lấy từ 19417c6. Không đo trên bo.

## Regression

- `python -m pytest -q` tại gốc đạt 43 test. Trong bản tích hợp, `python -m pytest -q tests` đạt 92 test, gồm cả các test host.
- Với Questa 2024.3, chạy `vsim -c -do tb/gN.do` trong bản tích hợp cho N = 0, 2, 3, 4, 5, 6. [Log PASS](benches.txt) lần lượt có 9, 9, 8, 2, 7, 5 lượt testbench. Có bài dùng lại giữa các mốc.
- G2 so TX và lưới RX với vector P0. G3 self-test đạt 4.000 frame, 0 lỗi trên 1.024.000 bit. Frame cuối TX 1.764, RX 1.860 chu kỳ. G4 kiểm lỗi UART và dump TX khớp 144 mẫu của `tb/vectors/p0/tx_iq.hex`. G5/G6 gồm cả kiểm tra frame_ctrl với stub và các khối DSP. Các bài chạy dưới đây dùng lõi thật trong mô phỏng.

## Python và RTL

| Lệnh | Giao tiếp mô phỏng | Kết quả |
|---|---|---|
| `python -m tb.host_uart` | UART 3.125.000 baud, 143 cặp gói | [Identity](uart/identity/summary.json) ID 1–10 liên tục, 0 lỗi / 2.560 bit. [AWGN 20 dB](uart/awgn_20/summary.json) ID 11, 0 lỗi / 256 bit |
| `python -m tb.host_uart --detector` | FIFO byte, COBS, CRC và frame_ctrl, 732 cặp gói | [So sánh](detector/comparison.csv) 11 frame kênh sạch, 256 bit mỗi frame, đều 0 lỗi. Hai tap tĩnh ở R0/R1. Ba tap Doppler ở R0/R1/R2, offset 0, 8 và 16 |

Đã giải mã lại [trace UART](uart/uart.hex) và [trace FIFO](detector/uart.hex). Sequence, opcode, ID, status, offset WRITE_RX và ACK đều đúng. Payload RX ghép lại trùng file I/Q. Bốn lệnh SET_CSI chỉ thuộc R1. Bảy lệnh READ_TAPS thuộc R1/R2. R2 tìm đúng ba offset, delay và bảng tap trong dung sai của testbench. Các mode cùng ca và offset nhận cùng dữ liệu RX. R0 cũng đạt 0 lỗi trong các ca này, nên chưa thể kết luận về mức cải thiện BER của detector.

[Replay UART](uart/replay.csv) và [replay detector](detector/replay.csv) dùng `model.sweep.compare_runs` trên file RX, khớp bộ đếm của RTL cả 22 frame. Các cột board_bits và board_errors trong CSV là tên cột của công cụ, nguồn ở đây là Questa. R0 dùng fixed-point, R1/R2 dùng CG số thực. Chưa có đối chiếu từng bit cho CG. File .iq bị Git bỏ qua, có thể tái tạo RX từ các gói WRITE_RX.

Thời gian giây là thời gian chạy simulator và trao đổi file. Trong lượt FIFO, testbench để clock chạy đến khi lõi hết bận trước khi dừng trao đổi file. Không dùng các số giây này để đánh giá UART thật. Xem [báo cáo Quartus](../20261214_quartus/README.md) để kiểm tra tài nguyên và timing.
