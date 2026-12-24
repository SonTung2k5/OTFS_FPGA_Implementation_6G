# Mục Lục — Tài liệu Kiến trúc Phần cứng OTFS trên DE2-115

> [!NOTE]
> Bộ tài liệu này giải thích từng phần của nguyên mẫu bộ thu phát OTFS băng gốc (**1 DE2-115 + 1 PC**) dựa trên [OTFS_FPGA_SPEC_v0.3.md](../design/OTFS_FPGA_SPEC_v0.3.md) và [PLAN_OTFS_DE2_115.md](../design/PLAN_OTFS_DE2_115.md).

| # | Tài liệu | Nội dung chính | Sơ đồ liên quan |
|---:|---|---|---|
| 1 | [Tổng quan dự án](01_tong_quan_du_an.md) | Bài toán OTFS, kiến trúc 1 DE2-115 + 1 PC, cấu hình P0/P2, chế độ R0–R2 và các khái niệm nền tảng (tap, CP, training) | [`figures/system_topology/`](../../figures/system_topology/) |
| 2 | [Định dạng dữ liệu & Bộ nhớ](02_data_formats_and_memory.md) | `bitpair`, `iq16` (Q2.14), `iq24` (Q6.18), `prbs32`, QPSK, đánh địa chỉ lưới `m*N + k` và tuần tự hóa CP | [`figures/data_formats_and_memory/`](../../figures/data_formats_and_memory/) |
| 3 | [Top-Level Board, Clock, Reset & FSM](03_board_and_frame_control.md) | `de2_115_top`, một miền clock 50 MHz, `reset_sync`, LED trạng thái, `frame_ctrl` và `loopback_selftest` (G3) | [`figures/board_and_frame_control/`](../../figures/board_and_frame_control/) |
| 4 | [Tầng truyền tải PC ↔ FPGA (UART, COBS, CRC32)](04_uart_transport.md) | `uart_rx`/`uart_tx`, `byte_fifo`, `cobs_dec`/`cobs_enc`, `crc32`, `packet_endpoint`, header 12 byte và opcode `0x01`–`0x0D` | [`figures/uart_transport/`](../../figures/uart_transport/) |
| 5 | [Đường dữ liệu phát TX (`otfs_core` TX)](05_tx_datapath.md) | `prbs32` → `ref_bit_ram` + `qpsk_mapper` → `grid_ram` ⇄ `otfs_tx` → `cp_insert` → `iq_quant` → `tx_ram` | [`figures/tx_datapath/`](../../figures/tx_datapath/) |
| 6 | [Mô hình kênh số (chạy trên PC)](06_channel_model.md) | 6 bước mô phỏng đa đường + Doppler + AWGN trên `model/channel.py` ở `Fs = 2 MS/s` và 5 ca thử chuẩn | — |
| 7 | [Đường dữ liệu thu RX (`R0`, `R1`, `R2`)](07_rx_datapath.md) | R0 Bypass, R1 LMMSE-CG không lưu ma trận (`cg_solver`), R2 Tự đồng bộ & Ước lượng kênh (`frame_sync`, `channel_estimator`) | [`figures/rx_datapath/`](../../figures/rx_datapath/) |
| 8 | [Các mốc kiểm chứng (`G0`–`G7`) & Tài nguyên](08_verification_and_resources.md) | Quy trình kiểm chứng 4 tầng, bảng nghiệm thu `G0`–`G7` và ngân sách LE/RAM/DSP trên Cyclone IV E `EP4CE115` | — |
| 9 | [Phân chia dự án](09_phan_chia_du_an.md) | Module, người phụ trách và mốc triển khai | — |
| 10 | [Phân chia công việc](10_phan_chia_cong_viec.md) | Nhiệm vụ, checkpoint và lịch trình | — |
| 11 | [Host PC, Questa và Quartus](11_host_pc_quartus.md) | Lệnh mô phỏng Python ↔ RTL, build P0/P2, chạy demo tại lab và đọc log | — |
| 12 | [Demo DE2-115 và đo oscilloscope](12_demo_de2_115.md) | Chuẩn bị bàn lab, nạp từng bản, đọc LED, chạy G4, đo DB9 và lưu bằng chứng | — |
| 13 | [Kế hoạch đo bằng Keysight EDUX1002G](13_do_oscilloscope_edux1002g.md) | Nối probe tại DB9 và GPIO, cài scope, sáu thí nghiệm và giá trị phải thấy | — |
| 14 | [Chạy testbench bằng QuestaSim](14_testbench_questasim.html) | `tb/run.do` (một test, tất cả, GUI), file `.do` theo mốc và danh sách testbench có ô tìm kiếm (mở bằng trình duyệt) | — |
| 15 | [Xem sóng trước và sau kênh bằng DAC R2R](15_do_dac_r2r.md) | Nối mạch R2R 8 bit vào JP5, gạt `SW0` để đổi sóng, đo FFT và đối chiếu BER | — |
| 16 | [Kịch bản đo và trình bày với R2](16_kich_ban_do_R2.md) | Năm kịch bản đo, lời nói, giá trị phải thấy, checklist và phiếu ghi | — |

---
**Tiếp theo:** [1. Tổng quan dự án →](01_tong_quan_du_an.md)
