| **Mốc** | **Tên mốc** | **Nội dung xây dựng** | **Điều kiện qua mốc** |
| :---: | :---: | :---: | :---: |
| **G0** | **Khởi động Board & UART** | Quartus QSF/SDC (50 MHz), nháy LED, `uart_rx/tx`, `byte_fifo`, `cobs_codec`, `crc32`, `packet_endpoint` + `HELLO` | Programmer nhận FPGA; LED chạy; test UART `00 FF 55 AA` không sai; `HELLO` trả đúng P0 `(0, 0, 16, 8, 2, 2000000)` |
| **G1** | **Mô hình chuẩn Float (Python)** | `configs/{p0,p2,channel_cases}.json`, `model/{config,prbs,iq,otfs,channel,make_vectors}.py`, `tests/test_g1_model.py` | Sai số RMS giữa OTFS đầy đủ và rút gọn `≤ 1e-10`; kênh identity khôi phục 100% bit ở P0 (256 b) & P2 (8.192 b); xuất vector + manifest |
| **G2** | **Fixed-Point & TX RTL** | `model/fixed.py`, `otfs_core` (TX), `frame_ram`, `dd_addr`, `fft_row_core`, `fft_arbiter`, `iq_quant`, `prbs32`, `qpsk_mapper`, `otfs_tx`, `cp_insert`, `tb/g2.do` | TX RTL P0 khớp `model/fixed.py` **từng mẫu một** (144 mẫu), kể cả khi bị stall (`valid && !ready`) và reset giữa burst |
| **G3** | **RX Bypass & Loopback nội bộ** | `cp_remove`, `otfs_rx`, `qpsk_demapper`, `ber_counter`, `perf_counters`, `loopback_selftest`, `tb/g3.do` | Mô phỏng: identity = `(256, 0)`, `inject_err` = `(256, 1)`; self-test trên board chạy **≥ 10⁶ bit** (≥ 3.907 frame P0) với **0 lỗi** |
| **G4** | **Demo tối thiểu (P0 qua 1 PC)** | Đầy đủ `frame_ctrl` + `packet_endpoint` + `host/{bridge,report}.py`, `tests/test_g4_transport.py`, `tb/g4.do` | **10 frame identity P0 liên tiếp** qua cổng COM (**2.560 bit, 0 lỗi**, đủ 10 ID riêng biệt) + `awgn_20` + test lỗi CRC/ID/chunk/timeout/ABORT |
| **G5** | **Bộ phát hiện R1 (CSI từ PC)** | `model/detector.py`, `tap_ram`, `phase_nco`, `chan_apply`, `chan_adjoint`, `cg_solver`, `complex_mac`, `vec_alu`, `fixed_div`, `tests/test_g5_detector.py`, `tb/g5.do` | Đạt test adjoint; CG khớp dense P0; RTL khớp fixed reference trên `static_two_tap` & `doppler_three_tap`; `b=0 → x=0` & mẫu số hỏng → `CG_FAIL` |
| **G6** | **R2 Tự đồng bộ & CSI FPGA** | `model/estimator.py`, `training_gen`, `frame_sync`, `channel_estimator`, `tests/test_g6_estimator.py`, `tb/g6.do` | Tìm đúng `sync_offset` (`0, 8, 16`) và độ trễ tap trên ca sạch; R2 chạy **không** dùng `SET_CSI`; training lỗi → `SYNC_FAIL` / `BAD_ARG` |
| **G7** | **Mở rộng P2 & Báo cáo cuối** | Build `configs/p2.json` trong `fpga/de2_115/`, chạy regression toàn bộ + báo cáo Quartus fit/timing 50 MHz & log board cho P2 (`128 × 32`) | Đạt post-fit 50 MHz + log board cho P2 (mở rộng có điều kiện; nếu P2 chưa fit/chưa đạt timing thì P0 vẫn nghiệm thu được kèm báo cáo nguyên nhân) |




















### **1. Board & Điều khiển (`rtl/board/`, `fpga/de2_115/`)**

| **Module / File** | **Vai trò** | **Mốc** |
| :---: | :---: | :---: |
| `de2_115_top.v` | Lớp top nối chân vật lý (`CLOCK_50`, `KEY`, `UART`, `LED`), chọn chế độ thường hay `SELFTEST` | G0, G3 |
| `reset_sync.v` | Bật reset ngay khi nhấn `KEY[0]`, nhả đồng bộ sau 2 chu kỳ clock | G0 |
| `frame_ctrl.v` | Máy trạng thái frame (`IDLE → DONE`), kiểm tra opcode, điều phối RAM và `otfs_core` | G0, G4–G6 |
| `loopback_selftest.v` | Tự kiểm tra G3 độc lập (4.000 frame P0, ≥ 10⁶ bit, không cần UART) | G3 |
| `de2_115.{qpf,qsf,sdc}` | Project Quartus, gán chân board và ràng buộc clock 50 MHz (20 ns) | G0, G7 |

---

### **2. Tầng truyền tải UART (`rtl/transport/`)**

| **Module / File** | **Vai trò** | **Mốc** |
| :---: | :---: | :---: |
| `uart_rx.v`, `uart_tx.v` | Giao tiếp nối tiếp 8N1 (`115200 baud`, `DIV=434`), đồng bộ 2-FF và lấy mẫu giữa bit | G0 |
| `byte_fifo.v` | Bộ đệm FIFO 1.024 byte kiểu FWFT (dùng cho cả chiều RX và TX) | G0 |
| `cobs_codec.v` | `cobs_dec` và `cobs_enc` (đóng khung gói tin với dấu kết thúc `0x00`) | G0 |
| `crc32.v` | Tính mã kiểm tra CRC-32 ISO-HDLC (`123456789 → 0xCBF43926`) | G0 |
| `packet_endpoint.v` | Giải mã/kiểm tra gói (độ dài, CRC, version, timeout 10 ms) và đóng gói response | G0, G4 |

---

### **3. DSP & Bộ nhớ dùng chung (`rtl/common/`)**

| **Module / File** | **Vai trò** | **Mốc** |
| :---: | :---: | :---: |
| `otfs_core.v` | Ranh giới tích hợp giữa `frame_ctrl`/`loopback_selftest` và toàn bộ đường tín hiệu TX/RX | G2–G6 |
| `frame_ram.v` | RAM đồng bộ trễ 1 chu kỳ có tham số hóa (dùng tạo `grid_ram`, `tx_ram`, `rx_ram`, `ref_bit_ram`) | G2 |
| `dd_addr.v` | Các hàm tổ hợp tính địa chỉ lưới `m*N + k` và chỉ số CP | G2 |
| `fft_row_core.v`, `fft_arbiter.v` | Lõi FFT/IFFT `N` điểm unitary (`iq24`) dùng chung + bộ chọn kênh cho TX / RX / CG | G2 |
| `iq_quant.v` | Chuyển `iq24 → iq16` trễ 1 chu kỳ (làm tròn half-even + bão hòa, phát `clip_pulse`) | G2 |
| `complex_mac.v`, `vec_alu.v`, `fixed_div.v` | Khối toán học (tích vô hướng 80 bit, axpy, bộ chia) phục vụ LMMSE-CG | G5 |

---

### **4. Đường dữ liệu TX & RX (`rtl/tx/`, `rtl/rx/`)**

| **Đường** | **Module / File** | **Vai trò** | **Mốc** |
| :---: | :---: | :---: | :---: |
| **TX** | `prbs32.v`, `qpsk_mapper.v` | LFSR 32 bit (`0x80200003`) → `bitpair` (`ref_bit_ram`) + ký hiệu QPSK `iq24` (`±0,5`) | G2 |
| **TX** | `otfs_tx.v`, `cp_insert.v` | IFFT theo hàng tại chỗ (`inverse=1`) + đọc theo cột để chèn CP | G2 |
| **TX** | `training_gen.v` | Tạo chuỗi training 4.096 mẫu (16 xung biên độ `0,5` cách nhau 256 mẫu) | G6 |
| **RX (R0)** | `cp_remove.v`, `otfs_rx.v` | Bỏ CP, mở rộng `iq16 → iq24` vào `grid_ram`, chạy FFT theo hàng tại chỗ (`inverse=0`) | G3 |
| **RX (R0)** | `qpsk_demapper.v`, `ber_counter.v`, `perf_counters.v` | Xét dấu ra bit, đếm lỗi bit so với `ref_bit_ram` (+ `inject_err`), đếm chu kỳ và clipping | G3 |
| **RX (R1)** | `tap_ram.v`, `phase_nco.v`, `chan_apply.v`, `chan_adjoint.v`, `cg_solver.v` | Toán tử kênh `H`/`Hᴴ` không lưu ma trận + bộ phát hiện LMMSE-CG (1–16 vòng) | G5 |
| **RX (R2)** | `frame_sync.v`, `channel_estimator.v` | Tự tìm offset đầu khung (`0..16`), ước lượng delay/Doppler/gain ghi vào `tap_ram` | G6 |

---

### **5. Mô hình chuẩn Python, Host PC & Kiểm chứng (`configs/`, `model/`, `host/`, `tb/`, `tests/`)**

| **Thư mục** | **Các file** | **Vai trò** | **Mốc** |
| :---: | :---: | :---: | :---: |
| `configs/` | `p0.json`, `p2.json`, `channel_cases.json` | Tham số profile P0/P2 và 5 kịch bản kênh chuẩn | G1 |
| `model/` | `config.py`, `prbs.py`, `iq.py`, `otfs.py`, `channel.py` | Mô hình chuẩn float64 (OTFS đầy đủ & rút gọn) + bộ mô phỏng kênh cục bộ trên PC | G1 |
| `model/` | `fixed.py`, `make_vectors.py`, `detector.py`, `estimator.py` | Reference fixed-point khớp bit với RTL, sinh vector/manifest cho Questa, mô hình CG & estimator | G2, G5–G6 |
| `host/` | `protocol.py`, `serial_link.py`, `bridge.py`, `report.py` | Codec COBS/CRC32, driver COM, điều phối chạy frame + kênh cục bộ, xuất báo cáo CSV/JSON | G0, G4 |
| `tb/`, `tests/` | `tb/g0.do`..`g6.do`, `tests/test_g*.py` | Testbench RTL trên Questa và bộ test Python bằng pytest | G0–G7 |





Tóm tắt nhanh **5 nhóm module** của dự án, mỗi nhóm 2–3 ý chính:

### **1. Board & Điều khiển (`rtl/board/`, `fpga/de2_115/`)**

- Nối chân vật lý DE2-115 (`50 MHz`, `KEY[0/1]`, `UART`, 27 LED) và đồng bộ reset (`reset_sync`).
- Điều phối vòng đời từng frame (`IDLE → DONE`) qua `frame_ctrl` để TX và RX không bao giờ chạy chồng lên nhau.
- Cung cấp chế độ tự kiểm tra G3 (`loopback_selftest`, ≥ 10⁶ bit không cần UART) và file cấu hình Quartus (QSF/SDC).

### **2. Tầng truyền tải UART (`rtl/transport/`)**

- Đổi bit nối tiếp ↔ byte ở `115200 8N1` (`uart_rx/tx`) kèm bộ đệm `byte_fifo` 1.024 byte hai chiều.
- Đóng/mở khung bằng **COBS** (dùng `0x00` làm dấu kết thúc) và kiểm tra toàn vẹn bằng **CRC32**.
- `packet_endpoint` lọc bỏ mọi gói lỗi/timeout trước khi chuyển lệnh hợp lệ cho `frame_ctrl`.

### **3. DSP & Bộ nhớ dùng chung (`rtl/common/`)**

- `otfs_core` gom toàn bộ lõi xử lý tín hiệu sau một giao diện gọn duy nhất.
- Dùng chung **1 lõi `fft_row_core`** (`fft_arbiter`) và **`grid_ram`** (`frame_ram`) cho cả TX, RX và CG để tiết kiệm tài nguyên FPGA.
- Chứa các khối số học nền: lượng tử hóa `iq_quant` (`iq24 → iq16`), tính địa chỉ `dd_addr`, và bộ tính toán cho CG (`complex_mac`, `vec_alu`, `fixed_div`).

### **4. Đường dữ liệu TX & RX (`rtl/tx/`, `rtl/rx/`)**

- **TX:** Sinh bit `prbs32` (lưu `ref_bit_ram`) → `qpsk_mapper` → IFFT hàng `otfs_tx` → chèn CP `cp_insert` (+ `training_gen` ở R2).
- **RX (R0):** Bỏ CP `cp_remove` → FFT hàng `otfs_rx` → `qpsk_demapper` → so sánh đếm lỗi `ber_counter` và chu kỳ `perf_counters`.
- **RX (R1/R2):** Thêm cân bằng LMMSE-CG không lưu ma trận (`cg_solver`, `chan_apply`/`chan_adjoint`, `tap_ram`) và tự đồng bộ/ước lượng kênh (`frame_sync`, `channel_estimator`).

### **5. Mô hình chuẩn Python, Host PC & Kiểm chứng (`configs/`, `model/`, `host/`, `tb/`, `tests/`)**

- `model/` + `configs/`: Mô hình chuẩn float64 & fixed-point, bộ mô phỏng kênh cục bộ (`Fs = 2 MS/s`), và công cụ sinh vector test cho Verilog.
- `host/`: Chương trình PC (`bridge.py`, `protocol.py`, `serial_link.py`, `report.py`) điều khiển board qua COM, chạy kênh và xuất log CSV/JSON.
- `tb/` + `tests/`: Testbench Questa (`g0.do`–`g6.do`) và bộ test `pytest` kiểm chứng từng mốc `G0`–`G7`.
