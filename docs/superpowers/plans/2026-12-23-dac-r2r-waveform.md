# DAC R2R Waveform Playback Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Phát lặp sóng I của frame OTFS trước và sau kênh ra DAC R2R 8 bit trên JP5, chọn bằng `SW0`, để xem trên oscilloscope.

**Architecture:** Module mới `dac_playback` nghe bus đọc `tx_ram` và bus ghi `rx_ram` ở `de2_115_top`, chép 8 bit cao của I vào một RAM riêng rồi phát lặp ở 2 MS/s. Module không điều khiển tín hiệu nào của đường xử lý.

**Tech Stack:** Verilog-2001, Questa FSE (`tb/questa.tcl`), Quartus Prime 24.1 Lite, EP4CE115F29C7.

**Spec:** `docs/superpowers/specs/2026-12-23-dac-r2r-waveform-design.md`

## Global Constraints

- Không sửa `rtl/common/otfs_core.v`, `rtl/board/frame_ctrl.v`, `rtl/transport/`, `host/`, `model/`.
- Sửa đặc tả mục 8 trước khi sửa RTL.
- Một mẫu = 25 chu kỳ (2 MS/s). Vòng phát P0 = 144 mẫu dữ liệu + 16 mẫu giữa thang = 4.000 chu kỳ = 80 µs.
- Mã DAC = `{~I[15], I[14:8]}`. Mức giữa = 128.
- `SW0 = 0`: trước kênh. `SW0 = 1`: sau kênh.
- Chưa nhận đủ frame RX đầu tiên từ lúc reset: phát răng cưa 0–255.
- Bốn chân `GPIO[3:0]` hiện có giữ nguyên. Chuẩn điện của chân mới: `3.3-V LVTTL`.
- Questa FSE chỉ cho **một phiên một lúc**. Không chạy hai `vsim` song song: bench thứ hai sẽ báo lỗi license. Quartus chạy song song với Questa được.
- Làm trên nhánh `dac-r2r-waveform` tách từ `main`. Chỉ `git add` đúng file nêu trong từng task. Các file chưa commit có sẵn (`docs/guide/00_muc_luc.md`, `docs/guide/14_testbench_questasim.html`, `docs/reports/designslide.md`, `figures/channel/`, `tb/cg_cases.py`, `tb/run.do`) là của người dùng.

## Review Focus

Mỗi dòng đã có test trong Task 1.

1. Frame đầu bị hủy hoặc đứt giữa chừng khi ghi RX: DAC vẫn phát răng cưa, không phát sóng thiếu mẫu.
2. Frame có 4.096 mẫu training: sóng là 144 mẫu dữ liệu, không phải xung training.
3. 32 mẫu đuôi của RX: không ghi đè lên sóng đã chép.
4. Chạy lượt thứ hai: sóng mới thay sóng cũ ở cả hai vị trí `SW0`.
5. Gạt `SW0` giữa vòng phát: chu kỳ `DAC_SYNC` vẫn là 4.000 chu kỳ, trigger không trượt.

---

### Task 1: Module `dac_playback`

**Files:**
- Modify: `docs/design/OTFS_FPGA_SPEC_v0.3.md` (8.2, 8.3, 8.6)
- Create: `rtl/board/dac_playback.v`
- Test: `tb/tb_dac_playback.v`
- Modify: `tb/g4_board.do`, `tb/run_icarus.py`

**Interfaces:**
- Consumes: `frame_ram #(.DEPTH, .WIDTH)` trong `rtl/common/frame_ram.v` (cổng A ghi, cổng B đọc trễ 1 chu kỳ).
- Produces:

```verilog
module dac_playback #(
    parameter LDATA = 144,            // data samples per frame
    parameter TXAW  = 13,
    parameter RXAW  = 13,
    parameter STEP  = 25,             // clocks per DAC sample
    parameter GAP   = 16              // mid-scale samples between repeats
) (
    input             clk,
    input             rst,
    input             sel_async,      // SW0: 0 = before the channel, 1 = after
    input      [2:0]  state,          // frame_ctrl state, 0 in SELFTEST builds
    input      [15:0] tx_len,
    input  [TXAW-1:0] txr_addr,
    input      [31:0] txr_rdata,      // {Q, I}, one clock after txr_addr
    input             rxw_we,
    input  [RXAW-1:0] rxw_addr,
    input      [31:0] rxw_wdata,      // {Q, I}
    output reg [7:0]  dac,
    output reg        sync
);
```

- [ ] **Step 1: Tạo nhánh**

```bash
git switch -c dac-r2r-waveform
```

- [ ] **Step 2: Cập nhật đặc tả**

- 8.2: thêm dòng `├─ dac_playback` dưới `de2_115_top`.
- 8.3, bảng `de2_115_top`: thêm `SW[0]` (in, `PIN_AB28`), `DAC[7:0]` (out, `GPIO[17:10]`, chân JP5 13–20, bit 0 ở chân 13), `DAC_SYNC` (out, `GPIO[4]`, `PIN_AC21`, chân JP5 5).
- 8.3: thêm mục `dac_playback` với bảng cổng như trên và các quy tắc trong mục 4.1 của bản thiết kế.
- 8.6: thêm dòng RAM phát sóng `288 × 8 bit`.

- [ ] **Step 3: Viết testbench, chưa có module**

`tb/tb_dac_playback.v`, theo mẫu các bench khác: `$finish` khi đạt, `$stop` khi sai. Bench giữ `txm[0:4239]` và mô phỏng `tx_ram` bằng `always @(posedge clk) txr_rdata <= txm[txr_addr];`.

```verilog
// distinct data per side, frame and sample; Q carries the inverse so an I/Q swap fails
function [15:0] smp(input side, input [1:0] fr, input integer t);
    smp = t == 0 ? 16'h8000 : t == 1 ? 16'h7FFF : t == 2 ? 16'h0000
        : (t * 16'd331) ^ {side, fr, 13'h0A5};
endfunction
function [7:0] code(input [15:0] i); code = i[15:8] ^ 8'h80; endfunction

task load_frame(input [1:0] fr, input integer base, input integer n_rx);
    // state=2: drive txr_addr 0..base+143, one per clock. txm data = {~smp, smp}; training words = 32'h0000_2000
    // state=3: n_rx writes from address 0 (full burst = base+176); tail words (>= base+144) = 32'hFFFF_7F00
    // state=0 afterwards
endtask

task expect_wave(input side, input [1:0] fr);
    integer t, c;
    begin
        @(posedge sync); #1;                       // skip the partial loop after a change
        repeat (4000) @(posedge clk); #1;
        for (t = 0; t < 160; t = t + 1)
            for (c = 0; c < 25; c = c + 1) begin
                if (sync !== (t < 144)) fail("sync");
                if (dac !== (t < 144 ? code(smp(side, fr, t)) : 8'd128)) fail("dac code");
                @(posedge clk); #1;
            end
        if (sync !== 1'b1) fail("loop period");
    end
endtask

task expect_ramp;                                   // 256 codes, 25 clocks each, sync high for codes 0..127
    integer t, c;
    begin
        @(posedge sync); #1; repeat (6400) @(posedge clk); #1;
        for (t = 0; t < 256; t = t + 1)
            for (c = 0; c < 25; c = c + 1) begin
                if (dac !== t || sync !== (t < 128)) fail("ramp");
                @(posedge clk); #1;
            end
    end
endtask
```

Các ca, đúng thứ tự:

| Ca | Thao tác | Kiểm |
|---|---|---|
| `ramp` | reset | `expect_ramp` |
| `partial_rx` | `load_frame(0, 0, 100)` | `expect_ramp` |
| `selftest_state` | ghi đủ 176 mẫu RX khi `state = 0` | `expect_ramp` |
| `before_after` | `load_frame(1, 0, 176)` | `sel=0`: `expect_wave(0,1)`; `sel=1`: `expect_wave(1,1)` |
| `training` | `tx_len=4240`, `load_frame(2, 4096, 4272)` | cả hai phía, frame 2 |
| `second_frame` | `tx_len=144`, `load_frame(3, 0, 176)` | cả hai phía, frame 3 |
| `sel_toggle` | đảo `sel_async` ở mẫu 50 | hai sườn lên `sync` liên tiếp cách nhau đúng 4.000 chu kỳ |
| `reset_again` | reset | `expect_ramp` |

Dòng cuối: `PASS tb_dac_playback ramp partial_rx selftest_state before_after training second_frame sel_toggle reset_again`.

Thêm `tb_dac_playback` vào `benches` trong `tb/g4_board.do`. Trong `tb/run_icarus.py`, thêm bench vào mốc `g4` với file `rtl/board/dac_playback.v` và `rtl/common/frame_ram.v`.

- [ ] **Step 4: Chạy, phải FAIL**

```bash
vsim -c -do "source tb/questa.tcl; compile_tests {tb_dac_playback}; check_tb tb_dac_playback; quit -f -code 0"; echo "exit $?"
```

Expected: exit khác 0, lỗi không tìm thấy module `dac_playback`.

- [ ] **Step 5: Viết `rtl/board/dac_playback.v`**

- Một `frame_ram #(.DEPTH(2*LDATA), .WIDTH(8))`: nửa dưới là "trước", nửa trên là "sau".
- `base = tx_len - LDATA`. Chỉ ghi địa chỉ trong `[base, base + LDATA)`.
- Ghi "trước" khi `state == 2`, dùng `txr_addr` và điều kiện `state` đã trễ 1 nhịp để khớp `txr_rdata`. Ghi "sau" khi `state == 3 && rxw_we`.
- `captured` bật khi ghi mẫu RX ở `base + LDATA - 1`, chỉ xóa bằng `rst`.
- Bộ đếm mẫu dùng `>=` khi so mẫu cuối, vì lúc chuyển từ răng cưa (256 mã) sang sóng (160 mẫu) bộ đếm có thể đã vượt 159.
- `sel_async` qua 2 flip-flop. `sync` trễ bằng đúng `dac`.
- Độ rộng bộ đếm theo `max(LDATA + GAP, 256)` để P2 vẫn elaborate được.

- [ ] **Step 6: Chạy lại lệnh ở Step 4**

Expected: exit 0, có dòng `PASS tb_dac_playback ...`.

- [ ] **Step 7: Commit**

```bash
git add docs/superpowers docs/design/OTFS_FPGA_SPEC_v0.3.md rtl/board/dac_playback.v tb/tb_dac_playback.v tb/g4_board.do tb/run_icarus.py
git commit -m "Add dac_playback: replay I samples before and after the channel"
```

---

### Task 2: Nối vào top, gán chân, build

**Files:**
- Modify: `rtl/board/de2_115_top.v`, `fpga/de2_115/de2_115.qsf`, `fpga/de2_115/de2_115.sdc`
- Modify: `tb/run_icarus.py` (thêm `rtl/board/dac_playback.v` vào `tb_top_g0`, `tb_top_selftest`, `tb_top_g4`)
- Test: `tb/tb_top_g4.v`

**Interfaces:**
- Consumes: `dac_playback` của Task 1.
- Produces: ba cổng mới của `de2_115_top`: `input [0:0] SW`, `output [7:0] DAC`, `output DAC_SYNC`; file `build/dac-scope/fpga/de2_115/output_files/de2_115.sof`.

- [ ] **Step 1: Thêm kiểm tra vào `tb_top_g4.v`, chưa sửa top**

Nối `.SW(sw), .DAC(dac), .DAC_SYNC(dac_sync)`. Sau `frame(1'b1, 32'd0)` chạy `check_dac(1'b0)` rồi `check_dac(1'b1)`. Frame là kênh lý tưởng nên cả hai vị trí phải khớp `txb` (I là byte 0–1 của mỗi mẫu).

```verilog
task check_dac(input sel);
    integer t;
    begin
        sw = sel;
        @(posedge dac_sync); @(posedge dac_sync); repeat (12) @(posedge clk);
        for (t = 0; t < 144; t = t + 1) begin
            if (dac !== (txb[4*t + 1] ^ 8'h80)) fail("DAC code");
            repeat (25) @(posedge clk);
        end
        if (dac !== 8'd128 || dac_sync !== 1'b0) fail("DAC gap");
    end
endtask
```

Thêm `dac_before_after` vào dòng PASS.

- [ ] **Step 2: Chạy, phải FAIL**

```bash
vsim -c -do "source tb/questa.tcl; compile_tests {tb_top_g4}; check_tb tb_top_g4; quit -f -code 0"; echo "exit $?"
```

Expected: exit khác 0, lỗi không có cổng `SW`/`DAC`.

- [ ] **Step 3: Sửa top, QSF, SDC**

- Top: instance `dac_playback #(.LDATA(N*(M+LCP)), .TXAW(TXAW), .RXAW(RXAW))` đặt ngoài `generate`, nối `state`, `core_tx_len`, `c_txr_addr`, `txr_rdata`, `c_rxw_we`, `c_rxw_addr`, `c_rxw_wdata`.
- QSF: thêm file nguồn, `3.3-V LVTTL` cho `SW[*]`, `DAC[*]`, `DAC_SYNC`, và các chân:

```tcl
set_location_assignment PIN_AB28 -to SW[0]
set_location_assignment PIN_AC19 -to DAC[0]
set_location_assignment PIN_AF16 -to DAC[1]
set_location_assignment PIN_AD19 -to DAC[2]
set_location_assignment PIN_AF15 -to DAC[3]
set_location_assignment PIN_AF24 -to DAC[4]
set_location_assignment PIN_AE21 -to DAC[5]
set_location_assignment PIN_AF25 -to DAC[6]
set_location_assignment PIN_AC22 -to DAC[7]
set_location_assignment PIN_AC21 -to DAC_SYNC
```

- SDC: thêm `SW[*]` vào `set_false_path -from`, thêm `DAC[*] DAC_SYNC` vào `set_false_path -to`.

- [ ] **Step 4: Chạy lại lệnh ở Step 2**

Expected: exit 0, dòng PASS có `dac_before_after`.

- [ ] **Step 5: Chạy regression và Quartus cùng lúc**

`prepare.ps1` chép nguồn sang `build/dac-scope`, nên hai việc không đụng file của nhau. Chạy Quartus ở nền.

```powershell
& ./fpga/de2_115/prepare.ps1 -Name dac-scope; Push-Location build/dac-scope/fpga/de2_115; & D:\quartus2\quartus\bin64\quartus_sh.exe --flow compile de2_115; Pop-Location
```

```bash
vsim -c -do tb/g4_board.do > build/g4_dac.log 2>&1; echo "exit $?"; grep -c "# PASS" build/g4_dac.log
python -m tb.host_uart
```

Expected: `exit 0` và `14` (13 bench cũ và bench mới; baseline trước khi sửa là 13 PASS, khoảng 90 giây). `tb.host_uart` thoát với mã 0.

- [ ] **Step 6: Kiểm báo cáo Quartus**

```bash
cd build/dac-scope/fpga/de2_115/output_files && grep -A1 -E "Type" de2_115.sta.summary | grep Slack; grep -E "Status|logic elements|memory bits|Total pins" de2_115.fit.summary; grep -E "(DAC|SW)" de2_115.pin; sha256sum de2_115.sof
```

Expected: `Fitter Status : Successful`, mọi slack > 0, 48 chân (38 cũ + 10), mười chân đúng bảng ở Step 3. Nếu setup slack âm: thêm một tầng thanh ghi tại ngõ vào của `dac_playback` (trễ đều địa chỉ, dữ liệu và điều kiện ghi), rồi làm lại từ Step 4. Không giao bản hụt timing.

- [ ] **Step 7: Commit**

```bash
git add rtl/board/de2_115_top.v fpga/de2_115/de2_115.qsf fpga/de2_115/de2_115.sdc tb/tb_top_g4.v tb/run_icarus.py
git commit -m "Route DAC playback to JP5 and select the waveform with SW0"
```

---

### Task 3: Hướng dẫn đo

**Files:**
- Create: `docs/guide/15_do_dac_r2r.md`
- Modify: `docs/guide/13_do_oscilloscope_edux1002g.md:9`, `docs/guide/00_muc_luc.md`

**Interfaces:**
- Consumes: SHA-256, slack và đường dẫn `.sof` từ Task 2.

- [ ] **Step 1: Viết hướng dẫn 15**, tiếng Việt, cùng văn phong với hướng dẫn 13, gồm:

1. Sơ đồ mạch R2R 8 bit (nhánh bit 2 kΩ, nối tiếp 1 kΩ, 2 kΩ từ nút LSB xuống GND, ngõ ra ở nút MSB) và bảng nối JP5 trong mục 3 của bản thiết kế.
2. Cảnh báo chân 11 là 5 V, kiểm JP6, nối dây khi tắt nguồn, chỉ kẹp mass vào GND.
3. Bản nạp: đường dẫn, SHA-256, slack, lệnh `quartus_pgm`. Ghi rõ `Nap_FPGA.cmd` từ chối bản này.
4. Kiểm tra bắt buộc trước khi đo: kênh lý tưởng, R0, 10 frame cho 0 lỗi / 2.560 bit, `tx_cycles` 1764, `rx_cycles` 1860.
5. Cài scope và bốn bước đo theo mục 6, FFT theo mục 6.1.
6. Giới hạn: sóng phát lại, chỉ I, offset 0, đọc sau khi app báo xong, frame cuối.
7. Phiếu ghi kết quả. Mọi giá trị kỳ vọng ghi rõ là mô phỏng Python.

- [ ] **Step 2: Sửa câu "Board không xuất I/Q ra DAC" ở hướng dẫn 13** thành câu nói bản nạp của hướng dẫn 13 không có DAC, và trỏ sang hướng dẫn 15. Thêm dòng 15 vào mục lục.

- [ ] **Step 3: Đối chiếu số liệu**

```bash
sha256sum build/dac-scope/fpga/de2_115/output_files/de2_115.sof; grep -n "SHA\|PIN_\|slack" docs/guide/15_do_dac_r2r.md
```

Expected: hash, chân và slack trong hướng dẫn trùng với file build và QSF.

- [ ] **Step 4: Commit**, trừ `00_muc_luc.md` vì file đó đang có sửa đổi riêng của người dùng. Báo cho người dùng biết.

```bash
git add docs/guide/15_do_dac_r2r.md docs/guide/13_do_oscilloscope_edux1002g.md
git commit -m "Add R2R DAC waveform measurement guide"
```

---

## Việc người dùng làm trên board

Không thể xác nhận bằng mô phỏng, phải ghi là "chưa đo" cho đến khi có log:

- Răng cưa của DAC đúng dạng.
- 10 frame kênh lý tưởng: 0 lỗi / 2.560 bit, không mất hoặc trùng frame.
- Cặp R0 và R1 với Đa đường + Doppler, SNR 15.
- Ảnh sóng và FFT ở hai vị trí `SW0`.
