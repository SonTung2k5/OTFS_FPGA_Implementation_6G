# OTFS trên FPGA DE2-115

Một DE2-115 chạy OTFS TX và RX. Một PC nạp FPGA qua JTAG, trao đổi I/Q qua một cổng COM (UART 115200 8N1) và chạy mô hình kênh.

Bắt đầu từ:

- [Đặc tả](docs/design/OTFS_FPGA_SPEC_v0.3.md): port, định dạng dữ liệu và hành vi từng khối.
- [Kế hoạch](docs/design/PLAN_OTFS_DE2_115.md): giao thức, fixture và checklist G0–G7.
- [Báo cáo survey](docs/reports/BAO_CAO_SURVEY_CHON_DE_TAI_OTFS.md), [lộ trình học](docs/LEARNING_ROADMAP.md), [bài báo tham khảo](docs/references/).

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
