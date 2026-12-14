# Post-fit DE2-115 ngày 14/12/2026

Quartus Prime Lite 24.1std.0 Build 1077, EP4CE115F29C7, CLOCK_50 20 ns. Dùng [bản tích hợp](../../docs/guide/11_host_pc_quartus.md) từ e4d2da0 và thay đổi chưa commit của Tùng, board và UART từ 58703c9. Top trong bản sao truyền TRAIN_EN vào u_core. Các bản full gồm training, đồng bộ, ước lượng kênh và CG. Không nạp thiết bị.

| Project | PROFILE_ID | SELFTEST | TRAIN_EN | CAPS | LE | RAM bit | Phần tử nhân 9 bit | Setup ns | Hold ns | Fmax MHz | Cảnh báo |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| de2_115 | 0 | 0 | 1 | 7 | 13.984 | 334.128 | 124 | +1,335 | +0,127 | 53,58 | 43 |
| p2 | 2 | 0 | 1 | 7 | 18.830 | 1.580.133 | 124 | +0,273 | +0,108 | 50,69 | 44 |
| selftest | 0 | 1 | 0 | 0 | 3.670 | 16.640 | 16 | +0,998 | +0,123 | 52,63 | 426 |

Các lệnh `quartus_sh --flow compile de2_115`, `quartus_sh --flow compile p2` và `quartus_sh --flow compile selftest` đều trả mã 0. Số liệu lấy từ *.fit.summary và *.sta.summary, slack nhỏ nhất theo loại trên ba góc phân tích. Fmax lấy từ *.sta.rpt tại Slow 1200mV 85C. Đối chiếu [SHA-256](sha256.txt) với file .sof tại `build/tung-e4d2da0/fpga/de2_115/output_files/` của lần chạy này. Thư mục build bị Git bỏ qua.

P2 dùng 40% RAM, 16% LE và 23% phần tử nhân 9 bit. Chưa thấy nhu cầu chia sẻ thêm RAM theo mốc G7. Kiểm tra lại timing nếu thay RTL hoặc seed. P2 còn chờ log trên bo.

Cảnh báo gồm cắt độ rộng, kiểu số của phép dịch, chân cố định hoặc không dùng, drive strength của UART_TXD và drive strength/slew rate của LED chưa đặt riêng. Trong SELFTEST, 374 cảnh báo 14320 do các nút bị loại khi tổng hợp, bao gồm các khối ước lượng không dùng. Xác minh mã chip, revision và mức điện áp JP7 trước khi nạp.
