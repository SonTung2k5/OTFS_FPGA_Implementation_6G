# Bàn giao phần RTL của Khôi (14/12)

Phần Verilog trong `otfs_core` theo guide 10 (G2–G6) đã xong: TX, RX bypass, detector (mode 1), training, tự đồng bộ và ước lượng kênh (mode 2). Commit `cb99246`. Còn lại: chia sẻ RAM cho P2 (G7), chỉ làm nếu báo cáo Quartus cho thấy cần.

**Đã kiểm trên Icarus, chưa chạy Questa, Quartus và board.** Chi tiết kỹ thuật: [NOTE_detector_G5_Khoi.md](NOTE_detector_G5_Khoi.md) và spec mục 8.8.

## Tùng

1. `fpga/de2_115/de2_115.qsf` còn thiếu 10 file:
   - `rtl/common/`: `complex_mac.v`, `vec_alu.v`, `fixed_div.v`, `vec_angle.v`
   - `rtl/tx/`: `training_gen.v`
   - `rtl/rx/`: `phase_nco.v`, `chan_apply.v`, `cg_solver.v`, `frame_sync.v`, `channel_estimator.v`
2. `main` chưa có `rtl/board/` và `rtl/transport/` (đang ở `thanh/board-uart`), nên compile từ `main` sẽ lỗi cho tới khi Thành merge.
3. Sau khi Thành sửa `de2_115_top`: build P0 rồi P2 với `TRAIN_EN=1`, `CAPS=8'h07`. Gửi lại lỗi, slack 50 MHz, số LE/RAM/DSP.
4. Questa: `questa.tcl` tự lấy file mới. `g5.do`/`g6.do` chưa chạy `tb_complex_mac`, `tb_vec_alu`, `tb_fixed_div`, `tb_phase_nco`, `tb_vec_angle`. Test cả frame cho mode 1 và 2 nằm trong `tb_otfs_core` (chạy bởi `g2.do`/`g3.do`).
5. Demo R2 trên board: dùng kênh không nhiễu hoặc SNR từ 30 dB. Nhiễu hơn thì mode 2 lỗi nhiều (bảng ở NOTE mục 8).

## Thành

1. Merge `thanh/board-uart` vào `main`. Có 1 conflict (hai bên cùng thêm file): `docs/design/block_specs/SPEC_board_uart_ctrl_Thanh_v0.1.md`.
2. Trong `de2_115_top`: thêm `.TRAIN_EN(TRAIN_EN)` vào `u_core`, build với `TRAIN_EN=1`, `CAPS=8'h07`, và bỏ comment "TRAIN_EN must stay 0".
3. `frame_ctrl` không cần sửa: đã nhận mode 2 và `timing = 0xFFFF`.
4. `flags`: bit 0 `SYNC_FAIL`, 1 `CSI_FAIL`, 2 `CG_FAIL`, 3 `TAP_TRUNCATED`. Cờ 0–2 thì `bits_checked = 0`; riêng `TAP_TRUNCATED` vẫn đếm bit.
5. Đã thử trên bản sao tạm (core mới + file board của anh/chị, thêm dòng ở mục 2): testbench board và UART pass, gồm `tb_p0_long`; `de2_115_top` build được bằng Icarus ở P0 và P2. Chưa chạy `tb_host_uart`.

## Huy

1. `channel_estimator.v` theo đúng `model/estimator.py` (19417c6): 800 cửa sổ ngẫu nhiên cho cùng cờ và delay. Khác một điểm: RTL thêm `CSI_FAIL` khi gain không vừa iq16.
2. **Mode 2 yếu khi có nhiễu, model Python cũng vậy**: ngưỡng 6 lần nhiễu bỏ sót tap yếu. Số liệu ở NOTE mục 8. Nếu đổi ngưỡng thì phải đổi cả model và RTL, báo Khôi trước.
3. Detector chạy **trước** FFT của RX. `fixed.py` phần detector cần theo quy tắc số nguyên ở NOTE mục 3; chưa đối chiếu từng bit vì chưa có bản fixed của Huy.
4. Cho báo cáo: guide 07 và `CLAUDE.md` còn ghi thứ tự cũ (detector sau FFT), đừng chép. Số chu kỳ từ testbench (mode 1 và 2: ca 3 tap, tối đa 8 vòng CG), đổi ra ms ở 50 MHz:

| | TX | RX mode 0 | RX mode 1 | RX mode 2 |
|---|---:|---:|---:|---:|
| P0 (chu kỳ) | 1.764 | 1.860 | 13.417 | 15.052 |
| P0 (ms) | 0,035 | 0,037 | 0,27 | 0,30 |
| P2 (chu kỳ) | 68.612 | 71.684 | 412.585 | 414.528 |
| P2 (ms) | 1,37 | 1,43 | 8,25 | 8,29 |
