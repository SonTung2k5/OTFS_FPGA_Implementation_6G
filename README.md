# OTFS trên FPGA DE2-115

Một DE2-115 chạy OTFS TX và RX. Một PC nạp FPGA qua JTAG, trao đổi I/Q qua một cổng COM (UART 115200 8N1) và chạy mô hình kênh.

Bắt đầu từ:

- [Nạp FPGA qua USB-Blaster](docs/guide/12_demo_de2_115.md#nap) bằng `Nap_FPGA.cmd` với bộ build 16/12. Chọn 1 để dùng app, 2 để tự kiểm tra. Script cần file `.sof` trong gói demo, không có trong Git. Nếu chưa có, build bằng Quartus theo [hướng dẫn 11](docs/guide/11_host_pc_quartus.md).
- [Ứng dụng Python OTFS](docs/guide/12_demo_de2_115.md#app) chạy thử không cần board hoặc điều khiển P0 qua COM. Trên Windows mở `Demo_OTFS.cmd` sau khi cài môi trường.
- [Demo DE2-115 tại lab và đo oscilloscope](docs/guide/12_demo_de2_115.md) gồm thiết bị, nạp FPGA, giải mã LED, lệnh chạy và phiếu đo.
- [Đặc tả](docs/design/OTFS_FPGA_SPEC_v0.3.md): port, định dạng dữ liệu và hành vi từng khối.
- [Kế hoạch](docs/design/PLAN_OTFS_DE2_115.md): giao thức, fixture và checklist G0–G7.
- [Tài liệu kiến trúc & Hướng dẫn](docs/guide/00_muc_luc.md): tổng hợp từng phần kiến trúc và sơ đồ trong [`figures/`](figures/).
- [Phân chia dự án](docs/guide/09_phan_chia_du_an.md) & [Phân chia công việc, checkpoint và lịch trình](docs/guide/10_phan_chia_cong_viec.md): phân công nhóm, 4 điểm đồng bộ và lịch trình G0–G7.
- [Báo cáo survey](docs/reports/BAO_CAO_SURVEY_CHON_DE_TAI_OTFS.md), [bài báo tham khảo](docs/references/).

| Thư mục | Nội dung |
|---|---|
| `rtl/board/`, `rtl/transport/`, `rtl/common/`, `rtl/tx/`, `rtl/rx/` | Verilog theo cây khối trong đặc tả mục 8 |
| `fpga/de2_115/` | Project Quartus, QSF, SDC |
| `tb/` | Testbench Questa và vector |
| `model/`, `configs/` | Mô hình Python float/fixed, profile, ca kênh |
| `host/` | Bridge COM, giao thức, báo cáo |
| `tests/` | Test Python |
| `runs/` | Log và kết quả từng lần chạy |
| `docs/` | Đặc tả, kế hoạch, báo cáo, tài liệu tham khảo |
