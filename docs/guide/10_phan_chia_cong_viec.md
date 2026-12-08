# Phân chia công việc, checkpoint và lịch trình

## **Hai cặp làm việc**

Hai cặp chỉ trao đổi tại **bàn giao / checkpoint**. Ranh giới là **port của `otfs_core`** (spec mục 8.5).

- **Khôi + Huy:** mọi thứ bên trong `otfs_core` và các mô hình Python. Không có Questa/Quartus/board: Khôi mô phỏng bằng **Icarus Verilog**, testbench viết bằng Verilog thuần để Questa chạy lại được.
- **Thành + Tùng:** board, điều khiển, UART, chương trình PC, Questa, Quartus và lab.

## **Mốc G0 — Khởi động Board & Giao tiếp UART**

#### **1. Mục tiêu**

Chứng minh bo mạch DE2-115 thật, bộ công cụ Quartus/Questa, clock 50 MHz / reset và đường truyền gói tin `PC ↔ FPGA` (`HELLO` & `GET_STATUS`) chạy ổn định **trước khi** viết bất kỳ khối DSP OTFS nào.

#### **2. Các file cần tạo**

- **Quartus (`fpga/de2_115/`):** `de2_115.qpf`, `de2_115.qsf` (`CLOCK_50=PIN_Y2`, `KEY[0]=PIN_M23`, `UART_RXD=PIN_G12`, `UART_TXD=PIN_G9`, `LEDG/LEDR`), `de2_115.sdc` (50 MHz / 20 ns).
- **Board RTL (`rtl/board/`):** `de2_115_top.v`, `reset_sync.v`, `frame_ctrl.v` bản tối thiểu (chỉ hỗ trợ `HELLO` + `GET_STATUS`, `caps = 0`).
- **Transport RTL (`rtl/transport/`):** `uart_rx.v`, `uart_tx.v`, `byte_fifo.v`, `cobs_codec.v` (`cobs_dec`, `cobs_enc`), `crc32.v`, `packet_endpoint.v`.
- **Host Python (`host/`):** `protocol.py` (COBS + CRC32 + header `<BBHIHH`), `serial_link.py` (`SerialLink.transact`).
- **Test Python (`tests/`):** `tests/test_g0_protocol.py`.
- **Kiểm chứng (`tb/`):** `tb/g0.do` (script Questa compile + chạy test; trả mã thoát khác 0 nếu fail).

#### **3. Phân công nhóm cho G0**

- **Thành (Trọn gói RTL + Mô phỏng G0):** Tự viết toàn bộ khối Verilog của G0 (`de2_115_top`, `reset_sync`, `uart_rx/tx`, `byte_fifo`, `cobs_codec`, `crc32`, `packet_endpoint`, `frame_ctrl` tối thiểu) **kèm** `tb/g0.do` để tự chạy mô phỏng và sửa lỗi UART/COBS/CRC ngay, không phải chờ ai.
- **Tùng (Code PC + Quartus + Nạp & Test trên Lab):** Viết `host/protocol.py`, `host/serial_link.py`, `tests/test_g0_protocol.py`; dựng project `fpga/de2_115/` (QSF/SDC), biên dịch & nạp `.sof` lên bo DE2-115 tại lab, xác nhận **nháy LED → UART echo → `HELLO`** qua cổng COM thật, rồi ghi lại part/revision board và phiên bản Quartus/Questa.
- *(Khôi + Huy không vướng vào G0 mà chạy song song* ***G1*** *luôn — không gây nghẽn giao tiếp.)*

#### ***4. Điều kiện qua mốc (Bằng chứng bắt buộc)***

- `python -m pytest -q tests/test_g0_protocol.py` pass.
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

- **Huy (Model + Test G1):** Viết toàn bộ `configs/`, `model/{config,prbs,iq,otfs,channel,make_vectors}.py`, `tests/test_g1_model.py`; chạy `pytest` và xuất vector P0/P2 + `manifest.json`.
- **Khôi (Review + chuẩn bị G2):** Soát toán và quy ước (thứ tự trục `Xdd[m,k]`, unitary `norm="ortho"`, CP theo cột, đối chiếu `full vs. reduced`) và bắt đầu sớm `fft_row_core.v`.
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
- **Kiểm chứng (`tests/`, `tb/`):** `tests/test_g2_fixed.py`, `tb/g2.do` (scoreboard Questa + test stall và reset).

#### **3. Phân công gọn nhẹ**

- **Huy (Fixed-Point):** Khóa `model/fixed.py` (`fixed_tx`, bảng twiddle, quy tắc scale/rounding), `tests/test_g2_fixed.py`, xuất vector bit-exact (**ưu tiên vector FFT trước**) và ghi bảng fixed-point vào tài liệu.
- **Khôi (TX RTL + Testbench):** Viết `otfs_core.v` (phần TX), `frame_ram.v`, `dd_addr.v`, `fft_row_core.v`, `fft_arbiter.v`, `iq_quant.v`, `prbs32.v`, `qpsk_mapper.v`, `otfs_tx.v`, `cp_insert.v` và testbench G2; chạy bằng Icarus.
- **Tùng (Questa + Quartus P0):** Viết `tb/g2.do`, chạy lại testbench trên Questa; tổng hợp Quartus P0 **ngay khi FFT chạy được** (LE/RAM/DSP, timing).

#### **4. Điều kiện qua mốc (Bằng chứng bắt buộc)**

- `python -m pytest -q tests/test_g2_fixed.py` pass.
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

- **Huy (`fixed_rx`):** Thêm `fixed_rx` vào `model/fixed.py` và xuất vector RX.
- **Khôi (RX Bypass RTL + Testbench):** Viết `cp_remove.v`, `otfs_rx.v`, `qpsk_demapper.v`, `ber_counter.v`, `perf_counters.v`, nối đường RX trong `otfs_core.v` và testbench G3 (phần RX).
- **Thành (`loopback_selftest`):** Viết `loopback_selftest.v`, ca self-test trong testbench G3 và thêm tham số `SELFTEST` vào `de2_115_top.v`.
- **Tùng (Questa + Lab):** Viết `tb/g3.do`, build `SELFTEST=1`, nạp DE2-115, nhấn `KEY[1]` và ghi log ≥ 10⁶ bit 0 lỗi + `tx_cycles`/`rx_cycles`.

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
- **Tùng (Host PC + Test + Nghiệm thu trên Lab):** Viết `host/bridge.py`, `host/report.py`, `tests/test_g4_transport.py` và màn hình demo hiển thị I/Q trước/sau kênh, trạng thái, BER và thời gian từng công đoạn (thử trước bằng cổng serial giả); nạp bitstream G4 lên DE2-115, chạy 10 frame `identity` + `awgn_20` và lưu log CSV/JSON.
- *(Khôi + Huy không có việc ở G4, bắt đầu sớm **G5**.)*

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

- **Huy (Model Detector):** Viết `model/detector.py` (dense & CG), `model/fixed.py` (stage CG), `tests/test_g5_detector.py`; kiểm chứng adjoint `<Hu, v> ≈ <u, Hᴴv>`, đối chiếu dense vs. CG ở P0 và chốt số vòng CG (4/8/16), ngưỡng hội tụ và `λ`. Bắt đầu ngay sau khi **G1** pass.
- **Khôi (RTL Detector + Testbench):** Viết `phase_nco.v`, `chan_apply.v`, `chan_adjoint.v`, `cg_solver.v`, `complex_mac.v`, `vec_alu.v`, `fixed_div.v`, `tap_ram.v`, nối cổng CSI trong `otfs_core.v` và testbench G5.
- **Thành (Giao tiếp `SET_CSI` / `READ_TAPS`):** Cập nhật `frame_ctrl.v` (`SET_CSI`, `READ_TAPS`, mode 1).
- **Tùng (Questa + Lab):** Viết/chạy `tb/g5.do`, nạp board đo `static_two_tap` rồi `doppler_three_tap` và lưu bảng đối chiếu BER R0/R1.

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

- **Huy (Model Estimator + Ngưỡng):** Viết `model/estimator.py`, `model/fixed.py` (stage estimator), `tests/test_g6_estimator.py`; khóa ngưỡng đồng bộ, ngưỡng tin cậy `|C|` và dung sai Doppler/gain.
- **Khôi (RTL Estimator + Testbench):** Viết `training_gen.v`, `frame_sync.v`, `channel_estimator.v`, nối vào `otfs_core.v` và testbench G6.
- **Thành (Điều phối R2 trên `frame_ctrl`):** Cập nhật `frame_ctrl.v` (mode 2, `timing = 0xFFFF`, đọc `READ_TAPS` từ estimator).
- **Tùng (Questa + Demo R2 Lab):** Cập nhật `host/bridge.py` cho R2, viết/chạy `tb/g6.do`, nạp board chạy demo R2 ở các offset `0, 8, 16` (không gọi `SET_CSI`) và đối chiếu bảng tap `READ_TAPS`.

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

- **Thành + Tùng (Build P2 & Regression Lab):** Tùng chạy regression `tb/g0.do`–`g6.do`, build Quartus P2, lưu báo cáo LE/RAM/DSP và slack 50 MHz, viết hướng dẫn chạy; nếu P2 đạt fit/timing thì nạp board chạy `identity`, `awgn_20` và `doppler_four_tap_p2`.
- **Khôi (Tối ưu RAM P2):** Chia sẻ RAM trong `otfs_core` nếu P2 vượt ngân sách (theo báo cáo Quartus của Tùng).
- **Huy (Sweep, Đối chiếu & Báo cáo/Demo):** Chạy sweep Python diện rộng, tạo đồ thị đối chiếu board vs. model, tổng hợp báo cáo cuối kỳ, slide và dẫn kịch bản demo trực tiếp.

#### **4. Điều kiện qua mốc (Bằng chứng bắt buộc)**

- Chạy pass regression `python -m pytest -q` và toàn bộ script Questa G0/G2–G6.
- Lưu đầy đủ báo cáo Quartus post-fit (50 MHz, LE/RAM/DSP), source, bitstream `.sof`, log CSV/JSON và bảng đối chiếu P0/P2.
- *(Lưu ý: P2 là mở rộng có điều kiện — nếu P2 chưa fit hoặc chưa đạt timing 50 MHz, ghi rõ phần P0 đã nghiệm thu đầy đủ cùng nguyên nhân tài nguyên/timing cản P2.)*


---

## **Tổng hợp công việc theo từng thành viên (`G0`–`G7`)**

### **1. Lương Xuân Thành (Board, UART & Điều khiển)**

- **G0:** Viết trọn gói RTL board & UART (`de2_115_top.v`, `reset_sync.v`, `uart_rx/tx.v`, `byte_fifo.v`, `cobs_codec.v`, `crc32.v`, `packet_endpoint.v`, `frame_ctrl.v` tối thiểu) và `tb/g0.do`.
- **G3:** Viết `loopback_selftest.v`, ca self-test trong testbench G3, thêm `SELFTEST` vào `de2_115_top.v`.
- **G4:** Hoàn thiện `frame_ctrl.v` (đủ opcode P0) + `packet_endpoint.v` và chạy pass `tb/g4.do`.
- **G5–G6:** Cập nhật `frame_ctrl.v` cho `SET_CSI`, `READ_TAPS`, mode 1 (R1) và mode 2 (R2, `timing = 0xFFFF`).
- **G7:** Hỗ trợ kiểm tra giao tiếp UART khi build P2 (`128 × 32`).

### **2. Lương Sơn Tùng (Host PC & UI / Questa / Quartus / Lab)**

- **G0:** Viết `host/protocol.py`, `host/serial_link.py`, `tests/test_g0_protocol.py`; dựng project Quartus (`fpga/de2_115/` QSF/SDC), xác nhận part/revision board, nạp `.sof` và test **nháy LED → UART echo → `HELLO`** tại lab.
- **G2:** Viết `tb/g2.do`, chạy lại testbench của Khôi trên Questa; tổng hợp Quartus P0 ngay khi FFT chạy được.
- **G3:** Viết `tb/g3.do`, build `SELFTEST=1`, nạp DE2-115 chạy self-test **≥ 10⁶ bit (0 lỗi)** và ghi `tx_cycles`/`rx_cycles`.
- **G4:** Viết `host/bridge.py`, `host/report.py`, `tests/test_g4_transport.py` và màn hình demo; nạp bitstream G4, chạy **10 frame `identity` + `awgn_20`** và lưu log CSV/JSON.
- **G5–G6:** Cập nhật `host/bridge.py` cho R2; viết/chạy `tb/g5.do`, `tb/g6.do`; đo R1 và R2 trên board, lưu bảng đối chiếu BER R0/R1/R2 và `READ_TAPS`.
- **G7:** Chạy regression `tb/g0.do`–`g6.do`, build Quartus P2, lưu báo cáo post-fit/timing, chạy board P2 nếu đạt và viết hướng dẫn chạy.

### **3. Lê Anh Khôi (RTL tín hiệu: `otfs_core`, TX, RX, Detector, Estimator)**

- **G1:** Soát toán và quy ước trong model của Huy; bắt đầu sớm `fft_row_core.v`.
- **G2:** `otfs_core.v` (TX), `frame_ram.v`, `dd_addr.v`, `fft_row_core.v`, `fft_arbiter.v`, `iq_quant.v`, `prbs32.v`, `qpsk_mapper.v`, `otfs_tx.v`, `cp_insert.v` + testbench (Icarus).
- **G3:** `cp_remove.v`, `otfs_rx.v`, `qpsk_demapper.v`, `ber_counter.v`, `perf_counters.v`, đường RX trong `otfs_core.v` + testbench.
- **G5:** `phase_nco.v`, `chan_apply.v`, `chan_adjoint.v`, `cg_solver.v`, `complex_mac.v`, `vec_alu.v`, `fixed_div.v`, `tap_ram.v` + testbench.
- **G6:** `training_gen.v`, `frame_sync.v`, `channel_estimator.v` + testbench.
- **G7:** Tối ưu chia sẻ RAM trong `otfs_core` nếu P2 vượt ngân sách.

### **4. Bùi Quang Huy (Mô hình Python / Báo cáo & Thuyết trình chính)**

- **G1:** Viết `configs/`, `model/{config,prbs,iq,otfs,channel,make_vectors}.py`, `tests/test_g1_model.py`; xuất vector + `manifest.json`.
- **G2–G3:** Viết `model/fixed.py` (`fixed_tx`, `fixed_rx`), `tests/test_g2_fixed.py`, vector cho testbench và bảng fixed-point.
- **G5:** Viết `model/detector.py`, stage CG trong `fixed.py`, `tests/test_g5_detector.py`; chốt số vòng CG, ngưỡng hội tụ và `λ`.
- **G6:** Viết `model/estimator.py`, stage estimator trong `fixed.py`, `tests/test_g6_estimator.py`; khóa các ngưỡng và dung sai.
- **G7:** Sweep Python, đồ thị board vs. model, báo cáo cuối kỳ, slide và dẫn demo.


---

## **Các điểm đồng bộ nhóm (Team Sync Checkpoints)**

Trước khi chuyển sang giai đoạn tiếp theo, cả 4 thành viên bắt buộc họp đồng bộ và kiểm tra đủ đầu ra tại **4 checkpoint** sau:

| Checkpoint | Thời điểm | Đầu ra bắt buộc của từng người trước khi đi tiếp | Quyết định chốt chung |
|---|---|---|---|
| **CP1 · Khóa nền tảng** | Sau **G0 + G1** → Trước **G2** | **Thành + Tùng:** DE2-115 chạy thông LED, UART echo và `HELLO`.<br>**Khôi + Huy:** `pytest` G1 pass (`full == reduced ≤ 1e-10`), có `manifest.json` P0 và hàm `apply_channel` cho chương trình PC. | Chốt giao diện `otfs_core` và bảng độ rộng bit fixed-point trước khi viết RTL OTFS. |
| **CP2 · Khóa lõi Modem** | Sau **G2 + G3** → Trước **G4** | **Khôi:** `otfs_core` TX/RX bypass pass trên Icarus.<br>**Huy:** Vector + bảng fixed-point đã khóa.<br>**Thành:** `loopback_selftest` + `SELFTEST` xong.<br>**Tùng:** Questa pass, `SELFTEST=1` trên DE2-115 đạt **≥ 10⁶ bit, 0 lỗi**, ghi `tx_cycles`/`rx_cycles`. | Xác nhận lõi TX/RX sạch lỗi 100% trước khi ghép với UART/PC ở G4. |
| **CP3 · Chốt Demo tối thiểu** | Sau **G4** → Trước **G5** | **Thành + Tùng:** Chạy thông vòng **FPGA ↔ COM ↔ PC** đủ **10 frame `identity` (2.560 bit, 0 lỗi)** + `awgn_20`, có log CSV/JSON và màn hình demo.<br>**Huy:** Duyệt kịch bản trình diễn R0. | **Tag bản demo an toàn (`G4`)** trên Git trước khi thêm R1/R2 để luôn có sản phẩm tối thiểu chạy được. |
| **CP4 · Chốt R1/R2 & Quyết định P2** | Sau **G5 + G6** → Trước **G7** | **Khôi + Huy:** Khóa model/ngưỡng và RTL detector & estimator.<br>**Thành:** Hoàn thiện `SET_CSI` / `READ_TAPS` / mode 1–2.<br>**Tùng:** Có log board R1/R2 (`static_two_tap`, `doppler_three_tap`, offset `0/8/16`) và bảng so BER **R0 ↔ R1 ↔ R2**. | Đánh giá ngân sách RAM/timing để quyết định phạm vi build P2 (`G7`) và chuyển sang tổng hợp báo cáo + slide cuối kỳ. |


---

## **Lịch trình chi tiết theo 2 phương án Deadline (tính từ 08/12/2026)**

> [!IMPORTANT]
> Cả hai phương án đều **dành riêng 2–3 ngày cuối** để viết báo cáo, làm slide và chạy thử demo trực tiếp (dry-run). Sau mốc **đóng băng code**, không thêm tính năng mới.
>
> **Rủi ro:** cặp Khôi + Huy gánh khoảng 2/3 công việc; vector `fixed.py` của Huy trễ thì Khôi không kiểm được RTL. Ở phương án 1, **G4 là mục tiêu phải đạt; G5 là phần cộng thêm**.

### **Phương án 1: Deadline 17/12/2026 (10 ngày — Sprint gấp, chắc chắn G4, G5 nếu kịp)**

| Thời gian | Mốc / Hoạt động | Đầu ra & Checkpoint |
|---|---|---|
| **08/12 – 09/12** | **G0** (Thành + Tùng) song song **G1** (Khôi + Huy) | **CP1 (tối 09/12):** DE2-115 chạy LED + `HELLO`; `pytest` G1 pass, có `manifest.json` P0. |
| **10/12 – 11/12** | **G2** (Fixed-point + TX RTL) & **G3** (RX bypass + `SELFTEST=1`) | **CP2 (tối 11/12):** TX/RX khớp `model/fixed.py`; DE2-115 chạy self-test **≥ 10⁶ bit, 0 lỗi**. |
| **12/12 – 13/12** | **G4** (Ghép UART + `host/bridge.py`, chạy nghiệm thu P0 trên board) | **CP3 (tối 13/12):** Đạt **10 frame `identity` (2.560 bit, 0 lỗi)** + `awgn_20` + log CSV/JSON. **Tag bản demo an toàn.** |
| **14/12** | **G5** (R1 LMMSE-CG); chỉ mở **G6** (R2) nếu G5 xong sớm | **CP4 (tối 14/12 — Đóng băng code):** Có bảng so BER R0/R1 trên `static_two_tap` / `doppler_three_tap` và báo cáo Quartus P0. |
| **15/12 – 16/12** | **Viết báo cáo & làm slide** (2 ngày) | Huy xuất đồ thị, tổng hợp báo cáo/slide; Thành + Tùng rà bảng tài nguyên/cycles/log. |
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
