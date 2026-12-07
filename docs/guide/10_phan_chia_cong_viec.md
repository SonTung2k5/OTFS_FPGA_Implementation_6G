## **Mốc G0 — Khởi động Board & Giao tiếp UART**

#### **1. Mục tiêu**

Chứng minh bo mạch DE2-115 thật, bộ công cụ Quartus/Questa, clock 50 MHz / reset và đường truyền gói tin `PC ↔ FPGA` (`HELLO` & `GET_STATUS`) chạy ổn định **trước khi** viết bất kỳ khối DSP OTFS nào.

#### **2. Các file cần tạo**

- **Quartus (`fpga/de2_115/`):** `de2_115.qpf`, `de2_115.qsf` (`CLOCK_50=PIN_Y2`, `KEY[0]=PIN_M23`, `UART_RXD=PIN_G12`, `UART_TXD=PIN_G9`, `LEDG/LEDR`), `de2_115.sdc` (50 MHz / 20 ns).
- **Board RTL (`rtl/board/`):** `de2_115_top.v`, `reset_sync.v`, `frame_ctrl.v` bản tối thiểu (chỉ hỗ trợ `HELLO` + `GET_STATUS`, `caps = 0`).
- **Transport RTL (`rtl/transport/`):** `uart_rx.v`, `uart_tx.v`, `byte_fifo.v`, `cobs_codec.v` (`cobs_dec`, `cobs_enc`), `crc32.v`, `packet_endpoint.v`.
- **Host Python (`host/`):** `protocol.py` (COBS + CRC32 + header `<BBHIHH`), `serial_link.py` (`SerialLink.transact`).
- **Kiểm chứng (`tb/`):** `tb/g0.do` (script Questa compile + chạy test; trả mã thoát khác 0 nếu fail).

#### **3. Phân công nhóm cho G0**

- **Thành (Trọn gói RTL + Mô phỏng G0):** Tự viết toàn bộ khối Verilog của G0 (`de2_115_top`, `reset_sync`, `uart_rx/tx`, `byte_fifo`, `cobs_codec`, `crc32`, `packet_endpoint`, `frame_ctrl` tối thiểu) **kèm** `tb/g0.do` để tự chạy mô phỏng và sửa lỗi UART/COBS/CRC ngay, không phải chờ ai.
- **Tùng (Quartus + Nạp & Test trên Lab):** Dựng project `fpga/de2_115/` (QSF/SDC), biên dịch & nạp `.sof` lên bo DE2-115 tại lab, xác nhận **nháy LED → UART echo → `HELLO`** qua cổng COM thật, rồi ghi lại part/revision board và phiên bản Quartus/Questa.
- *(Khôi + Huy không vướng vào G0 mà chạy song song* ***G1*** *luôn — không gây nghẽn giao tiếp.)*

#### ***4. Điều kiện qua mốc (Bằng chứng bắt buộc)***

- ***Mô phỏng (******`vsim -c -do tb/g0.do`******):*** *Qua chuỗi* *`00 FF 55 AA`**, byte liền nhau, burst vượt biên FIFO, lỗi stop bit (**`frame_err`**) và* *`HELLO → (0, 0, 16, 8, 2, 2000000)`**.*
- ***Board thật:*** *Quartus Programmer nhận đúng FPGA (**`SW19 = RUN`**);* *`LEDG[0]`* *nhấp nháy 1 Hz;* *`PC ↔ DE2-115`* *qua* ***cáp USB–RS-232 DB9 thật*** *(**`115200 8N1`**, tắt flow control) chạy thông echo và* *`HELLO`* *không sai byte nào.*


## **Mốc G1 — Mô hình chuẩn Float (Python)**

#### **1. Mục tiêu**

Xây dựng mô hình chuẩn float64 bằng Python cho **P0 và P2**, chứng minh đường OTFS rút gọn khớp với đường đầy đủ ISFFT/OFDM (`≤ 1e-10`), viết bộ mô phỏng kênh cục bộ trên PC, và xuất bộ vector + `manifest.json` đầu tiên làm đầu vào cho **G2**.

#### **2. Các file cần tạo**

- **Cấu hình (`configs/`):** `p0.json`, `p2.json`, `channel_cases.json` (5 ca kênh chuẩn).
- **Mô hình (`model/`):**
    - `config.py` (`load_profile`), `prbs.py` (`prbs_bits`, LFSR `0x80200003`)
    - `iq.py` (`qpsk_map`, `qpsk_demap`, `quantize`, `pack_iq`, `unpack_iq`)
    - `otfs.py` (`grid_from_symbols`, `tx_full`, `tx_reduced`, `rx_full`, `rx_reduced`)
    - `channel.py` (`apply_channel` ở `Fs = 2 MS/s`, cửa sổ `LBURST + 32`)
    - `make_vectors.py` (CLI `--profile --out` → xuất vector + `manifest.json`)
- **Kiểm thử (`tests/`):** `tests/test_g1_model.py`.

#### **3. Phân công gọn nhẹ (Chỉ 2 người phụ trách)**

- **Khôi (Trọn gói Code + Test G1):** Tự viết toàn bộ `configs/`, `model/*.py`, `make_vectors.py` và `tests/test_g1_model.py`; chạy `pytest` và xuất vector P0/P2 + `manifest.json`.
- **Huy (Kiểm tra Toán & Hợp đồng DSP):** Soát lại công thức toán và quy ước — thứ tự trục (`Xdd[m,k]`), biến đổi unitary (`norm="ortho"`), thứ tự CP theo cột, cách đo `Psignal` / pha Doppler — và xác nhận kết quả đối chiếu `full vs. reduced`.
- *(Thành + Tùng tập trung 100% cho* ***G0*** *song song.)*

#### **4. Điều kiện qua mốc (Bằng chứng bắt buộc)**

- `python -m pytest -q tests/test_g1_model.py` pass toàn bộ.
- **Ca identity (`seed = 0x12345678`):** P0 tạo `144` mẫu TX / `176` mẫu RX, khôi phục đủ `256` bit (0 lỗi); P2 tạo `4.608` mẫu TX / `4.640` mẫu RX, khôi phục đủ `8.192` bit (0 lỗi).
- **Đầy đủ vs. Rút gọn:** `norm(full - reduced) / norm(full) <= 1e-10` trên impulse, tone và dữ liệu ngẫu nhiên cho cả hai lưới không vuông (`16×8` và `128×32`).
- Xuất xong vector P0 + `manifest.json` làm đầu vào khóa cho **G2**.




## **Mốc G2 — Fixed-Point & TX RTL**

#### **1. Mục tiêu**

Khóa chính xác độ rộng bit, hệ số scale FFT, quy tắc làm tròn và bão hòa trong `model/fixed.py`, sau đó xây dựng hoàn chỉnh **đường phát TX RTL cho P0** trong `otfs_core` sao cho cả **144 mẫu `iq16`** khớp **từng bit** với `model/fixed.py`.

#### **2. Các file cần tạo**

- **Python (`model/`):** `fixed.py` (`fixed_tx`, khóa `iq24` W24 F18, bảng twiddle W18 F16, scale FFT, `iq_quant` làm tròn half-even + bão hòa); mở rộng `make_vectors.py` để xuất vector fixed theo từng stage.
- **RTL dùng chung (`rtl/common/`):** `otfs_core.v` (phần TX), `frame_ram.v`, `dd_addr.v`, `fft_row_core.v`, `fft_arbiter.v`, `iq_quant.v`.
- **TX RTL (`rtl/tx/`):** `prbs32.v`, `qpsk_mapper.v`, `otfs_tx.v`, `cp_insert.v`.
- **Kiểm chứng (`tb/`):** `tb/g2.do` (scoreboard Questa + test stall và reset).

#### **3. Phân công gọn nhẹ**

- **Khôi (Fixed-Point + OTFS TX RTL):** Khóa `model/fixed.py` (`fixed_tx`, bảng twiddle, quy tắc scale/rounding), xuất vector bit-exact và viết các khối DSP OTFS TX (`dd_addr.v`, `fft_row_core.v`, `fft_arbiter.v`, `iq_quant.v`, `prbs32.v`, `qpsk_mapper.v`, `otfs_tx.v`, `cp_insert.v`).
- **Thành (Giao diện `otfs_core` & RAM):** Viết khung tích hợp `otfs_core.v` + `frame_ram.v` và điều phối giao diện kết nối giữa khối OTFS TX của Khôi với `frame_ctrl`/UART.
- **Tùng (Mô phỏng `tb/g2.do` + Quartus P0):** Chạy scoreboard `tb/g2.do` đối chiếu từng bit với `model/fixed.py` và chạy tổng hợp Quartus P0 ban đầu (LE/RAM/DSP). *(Huy cập nhật bảng thông số fixed-point đã khóa vào tài liệu.)*

#### **4. Điều kiện qua mốc (Bằng chứng bắt buộc)**

- `vsim -c -do tb/g2.do` pass: đủ **144 mẫu TX `iq16`** và **256 bit `ref_bit_ram`** khớp từng bit với `model/fixed.py`.
- Khi chèn stall tại `sof`/`eof` và giữa hàng, tín hiệu `valid`, `data`, `sof`, `eof` giữ nguyên ổn định lúc `valid && !ready`.
- Reset giữa burst xóa sạch frame dở, và frame kế tiếp ra đủ 144 mẫu khớp reference.
- Lưu bảng đếm clipping theo stage và báo cáo tài nguyên Quartus P0 ban đầu.








## **Mốc G3 — RX Bypass & Loopback nội bộ**

#### **1. Mục tiêu**

Xây dựng **đường thu RX bypass (R0)** trong `otfs_core`, xác minh `ber_counter` (gồm cả ca cố tình bơm 1 bit lỗi), và chạy **self-test loopback nội bộ trên bo DE2-115** đạt **≥ 10⁶ bit với 0 lỗi** — chứng minh toàn bộ modem TX + RX chạy chuẩn ở 50 MHz trước khi ghép UART ở G4.

#### **2. Các file cần tạo / cập nhật**

- **RX RTL (`rtl/rx/`):** `cp_remove.v`, `otfs_rx.v`, `qpsk_demapper.v`, `ber_counter.v`, `perf_counters.v`.
- **Board / Core (`rtl/board/`, `rtl/common/`):** `loopback_selftest.v`; thêm tham số `SELFTEST` vào `de2_115_top.v`; nối đường RX trong `otfs_core.v`.
- **Python (`model/`):** Thêm `fixed_rx` vào `model/fixed.py`.
- **Kiểm chứng (`tb/`):** `tb/g3.do`.

#### **3. Phân công gọn nhẹ**

- **Khôi (RX Bypass RTL + `fixed_rx`):** Thêm `fixed_rx` vào `model/fixed.py` và viết các khối OTFS RX bypass (`cp_remove.v`, `otfs_rx.v`, `qpsk_demapper.v`, `ber_counter.v`, `perf_counters.v`).
- **Thành (Tích hợp `otfs_core` RX):** Nối đường RX vào `otfs_core.v` (dùng chung `grid_ram` và `fft_row_core`) và thêm tham số `SELFTEST` vào `de2_115_top.v`.
- **Tùng (`loopback_selftest` + `tb/g3.do` + Chạy Lab):** Viết `loopback_selftest.v` và `tb/g3.do`, build `SELFTEST=1`, nạp DE2-115 tại lab, nhấn `KEY[1]` và ghi lại log chạy ≥ 10⁶ bit 0 lỗi + `tx_cycles`/`rx_cycles`.

#### **4. Điều kiện qua mốc (Bằng chứng bắt buộc)**

- `vsim -c -do tb/g3.do` pass: ca identity ra `(bits_checked=256, bit_errors=0)`; ca `inject_err=1` ra `(256, 1)`.
- Chạy `SELFTEST=1` trên bo DE2-115 hoàn tất **4.000 frame P0 (1.024.000 bit ≥ 10⁶ bit)** với **`errors_total == 0`** (`LEDG[5] = 1`), ghi rõ `tx_cycles` và `rx_cycles` (không tính UART).


---

## **Mốc G4 — Demo tối thiểu (P0 qua 1 PC)**

#### **1. Mục tiêu**

Ghép hoàn chỉnh đường truyền UART (`packet_endpoint` + `frame_ctrl`) với `otfs_core` và chương trình điều khiển trên PC (`host/bridge.py`) để chạy đủ vòng **FPGA TX → PC (mô hình kênh cục bộ) → FPGA RX** trên cùng một cổng COM, đạt **mốc nghiệm thu demo tối thiểu**.

#### **2. Các file cần tạo / cập nhật**

- **RTL (`rtl/board/`, `rtl/transport/`):** Hoàn thiện `frame_ctrl.v` (đủ opcode P0: `START_TX`, `READ_TX`, `BEGIN_RX`, `WRITE_RX`, `COMMIT_RX`, `START_RX`, `READ_RESULT`, `RELEASE`, `ABORT`) và `packet_endpoint.v`.
- **Host Python (`host/`):** `bridge.py` (`chunks`, `run_frame`, CLI demo), `report.py` (`write_run` xuất CSV/JSON, tổng hợp BER).
- **Kiểm chứng (`tests/`, `tb/`):** `tests/test_g4_transport.py`, `tb/g4.do`.

#### **3. Phân công gọn nhẹ**

- **Thành (Hoàn thiện RTL G4 + Sim):** Hoàn thiện `frame_ctrl.v` + `packet_endpoint.v` và chạy pass `tb/g4.do` (gồm các ca lỗi CRC, sai ID, sai offset, thiếu chunk, timeout và `ABORT`).
- **Khôi (Trọn gói Host PC + Test):** Viết `host/bridge.py`, `host/report.py`, `tests/test_g4_transport.py` và màn hình demo hiển thị I/Q trước/sau kênh, trạng thái, BER và thời gian từng công đoạn.
- **Tùng (Chạy nghiệm thu trên Lab):** Nạp bitstream G4 lên DE2-115, ghép với `host/bridge.py` của Khôi, chạy 10 frame `identity` + `awgn_20` và lưu log CSV/JSON.

#### **4. Điều kiện qua mốc (Bằng chứng bắt buộc)**

- `python -m pytest -q tests/test_g4_transport.py` và `vsim -c -do tb/g4.do` pass toàn bộ (CRC sai, sai ID, sai offset, thiếu chunk, timeout giữa gói, `ABORT` giữ nguyên trạng thái và frame kế tiếp chạy thành công; BER hiển thị **Không có dữ liệu** khi `bits_checked == 0`).
- Chạy board thật **10 frame `identity` P0 liên tiếp** qua cùng cổng COM: đủ 10 `frame_id` riêng biệt, `sum(bits_checked) == 2.560`, **`sum(bit_errors) == 0`**.
- Chạy thêm ca `awgn_20` và đối chiếu kết quả phần mềm trên đúng dữ liệu RX I/Q; log tách riêng `tx_cycles`/`rx_cycles`, thời gian UART từng chiều và thời gian chạy kênh trên PC.

---

## **Mốc G5 — Bộ phát hiện R1 (LMMSE-CG với CSI từ PC)**

#### **1. Mục tiêu**

Triển khai bộ phát hiện **LMMSE-CG không lưu ma trận** trên FPGA (`rx_mode = 1`), dùng bảng tap thật do PC gửi qua `SET_CSI` để cân bằng kênh đa đường tĩnh (`static_two_tap`) và kênh có Doppler (`doppler_three_tap`).

#### **2. Các file cần tạo / cập nhật**

- **Python (`model/`, `tests/`):** `model/detector.py` (`detect_dense` cho P0, `detect_cg` dạng toán tử cho P0/P2), mở rộng `model/fixed.py`, `tests/test_g5_detector.py`.
- **RTL (`rtl/rx/`, `rtl/common/`):** `tap_ram.v`, `phase_nco.v`, `chan_apply.v`, `chan_adjoint.v`, `cg_solver.v`, `complex_mac.v`, `vec_alu.v`, `fixed_div.v`; cập nhật `frame_ctrl.v` (`SET_CSI`, `READ_TAPS`, mode 1) và `otfs_core.v`.
- **Kiểm chứng (`tb/`):** `tb/g5.do`.

#### **3. Phân công gọn nhẹ**

- **Khôi + Huy (Model CG + RTL Detector):** Khôi viết `model/detector.py`, `model/fixed.py` (stage CG), `tests/test_g5_detector.py` và các khối DSP detector (`phase_nco`, `chan_apply`, `chan_adjoint`, `cg_solver`, `complex_mac`, `vec_alu`, `fixed_div`); Huy kiểm chứng adjoint `<Hu, v> ≈ <u, Hᴴv>`, đối chiếu dense vs. CG ở P0 và chốt số vòng CG (4/8/16), ngưỡng hội tụ và `λ`.
- **Thành (Giao tiếp `SET_CSI` / `READ_TAPS`):** Cập nhật `frame_ctrl.v` (`SET_CSI`, `READ_TAPS`, mode 1), `tap_ram.v` và nối cổng CSI vào `otfs_core.v` để PC truyền tap xuống FPGA.
- **Tùng (Kiểm chứng `tb/g5.do` + Chạy Lab):** Chạy `tb/g5.do`, nạp board đo `static_two_tap` rồi `doppler_three_tap` và lưu bảng đối chiếu BER R0/R1.

#### **4. Điều kiện qua mốc (Bằng chứng bắt buộc)**

- `python -m pytest -q tests/test_g5_detector.py` và `vsim -c -do tb/g5.do` pass: đạt bài test adjoint, CG khớp dense P0, RTL khớp bit với fixed reference, ca `b = 0 → x = 0` và mẫu số hỏng trả `CG_FAIL`.
- Chạy P0 trên `static_two_tap` và `doppler_three_tap`: fixture SNR cao đã khóa khôi phục đúng bit; lưu bảng so sánh BER giữa bypass (R0) và detector (R1) trên cùng mẫu I/Q kèm số vòng lặp và cycles.

---

## **Mốc G6 — R2 Tự đồng bộ & Ước lượng kênh trên FPGA**

#### **1. Mục tiêu**

Hoàn thiện bộ thu độc lập **R2 (`rx_mode = 2`)**: bên phát chèn chuỗi training 4.096 mẫu, FPGA tự tìm vị trí đầu khung (`frame_sync`) và tự ước lượng bảng tap kênh (`channel_estimator`) đưa vào `cg_solver` mà **PC không gửi `SET_CSI`**.

#### **2. Các file cần tạo / cập nhật**

- **Python (`model/`, `host/`, `tests/`):** `model/estimator.py` (`sync`, `estimate`), mở rộng `model/fixed.py`, cập nhật `host/bridge.py` cho R2, `tests/test_g6_estimator.py`.
- **RTL (`rtl/tx/`, `rtl/rx/`):** `training_gen.v`, `frame_sync.v`, `channel_estimator.v`; cập nhật `frame_ctrl.v` (mode 2, `timing = 0xFFFF`) và `otfs_core.v`.
- **Kiểm chứng (`tb/`):** `tb/g6.do`.

#### **3. Phân công gọn nhẹ**

- **Khôi + Huy (Model & RTL Estimator):** Khôi viết `model/estimator.py`, `tests/test_g6_estimator.py`, cập nhật `host/bridge.py` cho R2 và viết `training_gen.v`, `frame_sync.v`, `channel_estimator.v`; Huy khóa ngưỡng đồng bộ, ngưỡng tin cậy `|C|` và dung sai Doppler/gain trên reference fixed-point.
- **Thành (Điều phối R2 trên `frame_ctrl`):** Cập nhật `frame_ctrl.v` (mode 2, `timing = 0xFFFF`, đọc `READ_TAPS` từ estimator) và nối vào `otfs_core.v`.
- **Tùng (Kiểm chứng `tb/g6.do` + Demo R2 Lab):** Chạy `tb/g6.do`, nạp board chạy demo R2 ở các offset `0, 8, 16` (không gọi `SET_CSI`) và đối chiếu bảng tap `READ_TAPS`.

#### **4. Điều kiện qua mốc (Bằng chứng bắt buộc)**

- `python -m pytest -q tests/test_g6_estimator.py` và `vsim -c -do tb/g6.do` pass: tìm đúng `sync_offset` (`0, 8, 16`) và đúng độ trễ tap trên ca sạch; training toàn 0 hoặc offset 17 báo `SYNC_FAIL`; tự đồng bộ thiếu training trả `BAD_ARG`.
- Chạy demo R2 trên board **không gọi `SET_CSI`**: lưu trace, bảng tap từ `READ_TAPS`, cờ lỗi và bảng so sánh BER **R0 ↔ R1 ↔ R2** trên cùng mẫu I/Q.

---

## **Mốc G7 — Mở rộng P2 (`128 × 32`) & Bàn giao cuối kỳ**

#### **1. Mục tiêu**

Thử tổng hợp và chạy cấu hình mở rộng **P2 (`128 × 32`, CP 16, 8.192 bit/frame)** ở 50 MHz trên `EP4CE115`, chạy regression toàn hệ thống và hoàn thiện bộ hồ sơ bàn giao + kịch bản demo.

#### **2. Các file cần tạo / cập nhật**

- **FPGA (`fpga/de2_115/`):** Cấu hình build P2 (`PROFILE_ID = 2`), báo cáo Quartus post-fit & timing 50 MHz.
- **Kết quả (`runs/<run_id>/`, `docs/`):** Log chạy P0/P2, đồ thị BER đối chiếu Python vs. board, hướng dẫn chạy và báo cáo/slide cuối kỳ.

#### **3. Phân công gọn nhẹ**

- **Thành + Tùng (Build P2 & Regression Lab):** Tùng chạy regression `tb/g0.do`–`g6.do`, build Quartus P2, lưu báo cáo LE/RAM/DSP và slack 50 MHz; nếu P2 đạt fit/timing thì nạp board chạy `identity`, `awgn_20` và `doppler_four_tap_p2`. Thành hỗ trợ tối ưu chia sẻ RAM nếu P2 vượt ngân sách.
- **Khôi + Huy (Sweep, Đối chiếu & Báo cáo/Demo):** Khôi chạy sweep Python diện rộng, tạo đồ thị đối chiếu board vs. model và dọn hướng dẫn chạy; Huy tổng hợp báo cáo cuối kỳ, slide và dẫn kịch bản demo trực tiếp.

#### **4. Điều kiện qua mốc (Bằng chứng bắt buộc)**

- Chạy pass regression `python -m pytest -q` và toàn bộ script Questa G0/G2–G6.
- Lưu đầy đủ báo cáo Quartus post-fit (50 MHz, LE/RAM/DSP), source, bitstream `.sof`, log CSV/JSON và bảng đối chiếu P0/P2.
- *(Lưu ý: P2 là mở rộng có điều kiện — nếu P2 chưa fit hoặc chưa đạt timing 50 MHz, ghi rõ phần P0 đã nghiệm thu đầy đủ cùng nguyên nhân tài nguyên/timing cản P2.)*


---

## **Tổng hợp công việc theo từng thành viên (`G0`–`G7`)**

### **1. Lương Xuân Thành (Main UART / Giao tiếp PC ↔ FPGA & Tích hợp hệ thống)**

- **G0:** Viết trọn gói RTL board & UART (`de2_115_top.v`, `reset_sync.v`, `uart_rx/tx.v`, `byte_fifo.v`, `cobs_codec.v`, `crc32.v`, `packet_endpoint.v`, `frame_ctrl.v` tối thiểu) và `tb/g0.do`.
- **G2–G3:** Viết khung tích hợp `otfs_core.v`, `frame_ram.v`, thêm `SELFTEST` vào `de2_115_top.v` và điều phối giao diện nối các khối OTFS TX/RX của Khôi với `frame_ctrl`/UART.
- **G4:** Hoàn thiện `frame_ctrl.v` (đủ opcode P0) + `packet_endpoint.v` và chạy pass `tb/g4.do`.
- **G5–G6:** Cập nhật `frame_ctrl.v` và `tap_ram.v` để hỗ trợ lệnh `SET_CSI`, `READ_TAPS`, mode 1 (R1) và mode 2 (R2, `timing = 0xFFFF`) giữa PC và `otfs_core.v`.
- **G7:** Hỗ trợ kiểm tra giao tiếp UART/RAM khi build cấu hình mở rộng P2 (`128 × 32`).

### **2. Lương Sơn Tùng (Co-Hardware / Lab Bring-Up / Testing & Review)**

- **G0:** Dựng project Quartus (`fpga/de2_115/` QSF/SDC), xác nhận part/revision board, nạp `.sof` và test **nháy LED → UART echo → `HELLO`** trên DE2-115 tại lab.
- **G2:** Chạy `tb/g2.do` đối chiếu TX RTL với `model/fixed.py` và chạy tổng hợp Quartus P0 ban đầu (LE/RAM/DSP).
- **G3:** Viết `loopback_selftest.v` + `tb/g3.do`, build `SELFTEST=1`, nạp DE2-115 chạy self-test **≥ 10⁶ bit (0 lỗi)** và ghi `tx_cycles`/`rx_cycles`.
- **G4:** Nạp bitstream G4 lên DE2-115, ghép với `host/bridge.py` chạy nghiệm thu **10 frame `identity` + `awgn_20`** và lưu log CSV/JSON.
- **G5–G6:** Chạy `tb/g5.do`, `tb/g6.do`; nạp board đo R1 (`static_two_tap`, `doppler_three_tap`) và R2 (offset `0, 8, 16`, không gọi `SET_CSI`), lưu bảng đối chiếu BER R0/R1/R2 và `READ_TAPS`.
- **G7:** Chạy regression `tb/g0.do`–`g6.do`, build Quartus P2, lưu báo cáo post-fit/timing 50 MHz và chạy board P2 nếu đạt.

### **3. Lê Anh Khôi (Main Dev OTFS Model / DSP RTL / Host PC & UI)**

- **G1:** Viết trọn gói `configs/` (`p0.json`, `p2.json`, `channel_cases.json`), `model/` (`config.py`, `prbs.py`, `iq.py`, `otfs.py`, `channel.py`, `make_vectors.py`), `tests/test_g1_model.py` và xuất vector + `manifest.json`.
- **G2:** Khóa `model/fixed.py` (`fixed_tx`, bảng twiddle, scale/rounding) và viết các khối DSP OTFS TX (`dd_addr.v`, `fft_row_core.v`, `fft_arbiter.v`, `iq_quant.v`, `prbs32.v`, `qpsk_mapper.v`, `otfs_tx.v`, `cp_insert.v`).
- **G3:** Thêm `fixed_rx` vào `model/fixed.py` và viết các khối OTFS RX bypass (`cp_remove.v`, `otfs_rx.v`, `qpsk_demapper.v`, `ber_counter.v`, `perf_counters.v`).
- **G4:** Hoàn thiện `host/protocol.py`, `host/serial_link.py`, `host/bridge.py`, `host/report.py`, `tests/test_g4_transport.py` và màn hình demo.
- **G5:** Viết `model/detector.py` (dense & CG), cập nhật `model/fixed.py`, `tests/test_g5_detector.py` và các khối DSP detector (`phase_nco.v`, `chan_apply.v`, `chan_adjoint.v`, `cg_solver.v`, `complex_mac.v`, `vec_alu.v`, `fixed_div.v`).
- **G6:** Viết `model/estimator.py`, `tests/test_g6_estimator.py`, cập nhật `host/bridge.py` cho R2 và viết `training_gen.v`, `frame_sync.v`, `channel_estimator.v`.
- **G7:** Chạy sweep Python diện rộng, vẽ đồ thị đối chiếu board vs. model và hoàn thiện hướng dẫn chạy.

### **4. Bùi Quang Huy (Lý thuyết OTFS/DSP / Tài liệu & Thuyết trình chính)**

- **G1:** Kiểm chứng toán học & hợp đồng DSP (thứ tự trục `Xdd[m,k]`, unitary FFT/IFFT, CP theo cột, công thức kênh `Psignal`/Doppler) và xác nhận `full vs. reduced ≤ 1e-10`.
- **G2:** Cập nhật bảng thông số fixed-point đã khóa theo từng stage vào tài liệu thiết kế.
- **G5:** Kiểm chứng phép liên hợp chuyển vị `<Hu, v> ≈ <u, Hᴴv>`, đối chiếu dense vs. CG ở P0 và chốt số vòng CG (4/8/16), ngưỡng hội tụ và `λ`.
- **G6:** Khóa ngưỡng năng lượng `frame_sync`, ngưỡng tin cậy `|C|` và dung sai Doppler/gain trên reference fixed-point.
- **G7:** Tổng hợp báo cáo cuối kỳ, hoàn thiện slide và dẫn kịch bản demo trực tiếp.


---

## **Các điểm đồng bộ nhóm (Team Sync Checkpoints)**

Trước khi chuyển sang giai đoạn tiếp theo, cả 4 thành viên bắt buộc họp đồng bộ và kiểm tra đủ đầu ra tại **4 checkpoint** sau:

| Checkpoint | Thời điểm | Đầu ra bắt buộc của từng người trước khi đi tiếp | Quyết định chốt chung |
|---|---|---|---|
| **CP1 · Khóa nền tảng** | Sau **G0 + G1** → Trước **G2** | **Thành + Tùng:** DE2-115 chạy thông LED, UART echo và `HELLO`.<br>**Khôi + Huy:** `pytest` G1 pass (`full == reduced ≤ 1e-10`), có `manifest.json` P0. | Chốt giao diện `otfs_core` và bảng độ rộng bit fixed-point trước khi viết RTL OTFS. |
| **CP2 · Khóa lõi Modem** | Sau **G2 + G3** → Trước **G4** | **Khôi:** TX/RX bypass RTL khớp bit với `model/fixed.py`.<br>**Thành:** Ghép xong `otfs_core` + `frame_ram`.<br>**Tùng:** `SELFTEST=1` chạy trên DE2-115 đạt **≥ 10⁶ bit, 0 lỗi**.<br>**Huy:** Lưu bảng fixed-point & `tx_cycles`/`rx_cycles`. | Xác nhận lõi TX/RX sạch lỗi 100% trước khi ghép với UART/PC ở G4. |
| **CP3 · Chốt Demo tối thiểu** | Sau **G4** → Trước **G5** | **Thành + Khôi + Tùng:** Chạy thông vòng **FPGA ↔ COM ↔ PC** đủ **10 frame `identity` (2.560 bit, 0 lỗi)** + `awgn_20`, có log CSV/JSON và màn hình demo.<br>**Huy:** Duyệt kịch bản trình diễn R0. | **Tag bản demo an toàn (`G4`)** trên Git trước khi thêm R1/R2 để luôn có sản phẩm tối thiểu chạy được. |
| **CP4 · Chốt R1/R2 & Quyết định P2** | Sau **G5 + G6** → Trước **G7** | **Khôi + Huy:** Khóa model/ngưỡng CG & estimator.<br>**Thành:** Hoàn thiện `SET_CSI` / `READ_TAPS` / mode 1–2.<br>**Tùng:** Có log board R1/R2 (`static_two_tap`, `doppler_three_tap`, offset `0/8/16`) và bảng so BER **R0 ↔ R1 ↔ R2**. | Đánh giá ngân sách RAM/timing để quyết định phạm vi build P2 (`G7`) và chuyển sang tổng hợp báo cáo + slide cuối kỳ. |


---

## **Lịch trình chi tiết theo 2 phương án Deadline (tính từ 08/12/2026)**

> [!IMPORTANT]
> Cả hai phương án đều **dành riêng 2–3 ngày cuối** để viết báo cáo, làm slide và chạy thử demo trực tiếp (dry-run). Sau mốc **đóng băng code**, không thêm tính năng mới.

### **Phương án 1: Deadline 17/12/2026 (10 ngày — Sprint gấp, ưu tiên chắc chắn G4 + G5)**

| Thời gian | Mốc / Hoạt động | Đầu ra & Checkpoint |
|---|---|---|
| **08/12 – 09/12** | **G0** (Thành + Tùng) song song **G1** (Khôi + Huy) | **CP1 (tối 09/12):** DE2-115 chạy LED + `HELLO`; `pytest` G1 pass, có `manifest.json` P0. |
| **10/12 – 11/12** | **G2** (Fixed-point + TX RTL) & **G3** (RX bypass + `SELFTEST=1`) | **CP2 (tối 11/12):** TX/RX khớp `model/fixed.py`; DE2-115 chạy self-test **≥ 10⁶ bit, 0 lỗi**. |
| **12/12 – 13/12** | **G4** (Ghép UART + `host/bridge.py`, chạy nghiệm thu P0 trên board) | **CP3 (tối 13/12):** Đạt **10 frame `identity` (2.560 bit, 0 lỗi)** + `awgn_20` + log CSV/JSON. **Tag bản demo an toàn.** |
| **14/12** | **G5** (R1 LMMSE-CG); chỉ mở **G6** (R2) nếu G5 xong sớm | **CP4 (tối 14/12 — Đóng băng code):** Có bảng so BER R0/R1 trên `static_two_tap` / `doppler_three_tap` và báo cáo Quartus P0. |
| **15/12 – 16/12** | **Viết báo cáo & làm slide** (2 ngày) | Huy tổng hợp báo cáo/slide; Khôi xuất đồ thị; Thành + Tùng rà bảng tài nguyên/cycles/log. |
| **17/12** | **Dry-run & Báo cáo / Demo** | Kiểm tra cáp USB-Blaster + USB–RS-232, chạy thử kịch bản demo và trình bày. |

---

### **Phương án 2: Deadline 24/12/2026 (17 ngày — Đầy đủ G0 → G7)**

| Thời gian | Mốc / Hoạt động | Đầu ra & Checkpoint |
|---|---|---|
| **08/12 – 09/12** | **G0** (Thành + Tùng) song song **G1** (Khôi + Huy) | **CP1 (tối 09/12):** DE2-115 chạy LED + UART echo + `HELLO`; G1 pass trên cả P0 & P2. |
| **10/12 – 12/12** | **G2** (Fixed-point + TX RTL) & **G3** (RX bypass + `SELFTEST=1`) | **CP2 (tối 12/12):** TX/RX khớp từng bit; self-test trên board đạt **≥ 10⁶ bit, 0 lỗi**. |
| **13/12 – 14/12** | **G4** (Demo tối thiểu P0 qua 1 PC) | **CP3 (tối 14/12):** **10 frame `identity` (2.560 bit, 0 lỗi)** + `awgn_20` + màn hình demo + CSV/JSON. **Tag bản demo an toàn.** |
| **15/12 – 16/12** | **G5** (R1 LMMSE-CG với CSI từ PC) | Pass `tb/g5.do`; log board R1 trên `static_two_tap` & `doppler_three_tap`, so BER R0/R1. |
| **17/12 – 18/12** | **G6** (R2 Training + `frame_sync` + `channel_estimator`) | **CP4 (tối 18/12):** Demo R2 không dùng `SET_CSI` ở offset `0, 8, 16`; bảng so BER **R0 ↔ R1 ↔ R2** và `READ_TAPS`. |
| **19/12 – 20/12** | **G7** (Build P2 `128 × 32`, regression & sweep Python) | **Đóng băng code (tối 20/12):** Regression `pytest` + `tb/g0..g6.do`; báo cáo post-fit/timing 50 MHz cho P0 & P2. |
| **21/12 – 23/12** | **Viết báo cáo, làm slide & dry-run** (3 ngày) | Hoàn thiện báo cáo cuối kỳ, slide thuyết trình, chạy thử kịch bản demo trực tiếp trên board thật. |
| **24/12** | **Nộp bài & Báo cáo / Demo cuối kỳ** | Trình diễn trực tiếp và bàn giao source, bitstream `.sof`, log CSV/JSON và báo cáo. |
