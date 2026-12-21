# Phụ lục kỹ thuật DE2-115

[Quay lại kịch bản trình diễn](12_demo_de2_115.md). Chỉ mở phần cần tra cứu. Các lệnh CLI là phương án riêng, không cần chạy lại nếu đã dùng app để demo.

<a id="p1"></a>

## 1. Kiểm kê trước khi mang đi

| Hạng mục | Đã kiểm tra | Việc tại lab |
|---|---|---|
| [RTL board](../../rtl/board/de2_115_top.v), [QSF](../../fpga/de2_115/de2_115.qsf), SDC, model, host, vectors | Có TX/RX, tự kiểm tra, UART, training và detector. QSF mặc định P0 UART, TRAIN_EN=1, CAPS=7 | Xác nhận đúng chip, jumper và bản nạp |
| Python trên máy này | Môi trường riêng Python 3.11 trong `build/demo-env`. 101 test đạt, 2 test vector RTL P0/P2 bỏ qua vì thiếu Icarus. CLI bridge và compare mở được | Chạy lại sau khi chuyển máy. Dùng lệnh mục 3 để chạy lại |
| [Questa 14/12](../../runs/20261214_questa/README.md) | Log G3 đạt 4.000 frame. G4 mô phỏng UART 3.125.000 baud đạt 0/2.560. Detector qua FIFO. Đã chạy lại model trên log, số bit và lỗi khớp 22/22 frame | Đo lại trên COM thật 115200. Không dùng giây của simulator làm thời gian truyền |
| [Quartus 14/12](../../runs/20261214_quartus/README.md) | Báo cáo 50 MHz, setup/hold nhỏ nhất tính bằng ns lần lượt là P0 +1,335/+0,127, selftest +0,998/+0,123 và P2 +0,273/+0,108. Còn cảnh báo tổng hợp và chân I/O | Lưu báo cáo đúng lần build. P2 chỉ là mở rộng G7 |
| Bản nạp trên máy | 3 file trong `build/tung-e4d2da0/fpga/de2_115/output_files` khớp [SHA-256](../../runs/20261214_quartus/sha256.txt). Đây là bản tích hợp cũ. So với gốc, RTL khác một dòng chú thích, QSF bản build có thêm hai thiết lập Quartus | Tránh nhầm file ngày 12/12 ở `fpga/de2_115/output_files`. Git bỏ qua build và .sof, mang theo đúng file hoặc biên dịch lại |
| Kết nối và đo | `jtagconfig` báo không thấy phần cứng. COM3–COM8 đều là Bluetooth khi kiểm tra. Chưa thấy log board hay ảnh scope trong runs | Mang adapter, thử cắm/rút để tìm COM. Chụp bằng chứng từ board thật |
| G0 echo | Không tìm thấy top hoặc .sof nhận rồi phát lại từng byte thô. Có test UART và endpoint gói | Chuẩn bị riêng bản echo nếu cần ký đủ G0. Không gửi byte thử thô vào bản OTFS |

Theo [đặc tả](../design/OTFS_FPGA_SPEC_v0.3.md) và [kế hoạch](../design/PLAN_OTFS_DE2_115.md), dùng **một PC, một COM**, mô hình kênh chạy trên PC đó. [Survey mục 8](../reports/BAO_CAO_SURVEY_CHON_DE_TAI_OTFS.md) còn sơ đồ hai PC cũ. Giữ yêu cầu trình bày ID, I/Q, BER, thời gian và nguồn log.

<a id="p2"></a>

## 2. Chuẩn bị và đấu nối khi tắt nguồn

- [ ] 1 DE2-115, kiểm tra chữ trên chip **EP4CE115F29C7**, ghi revision PCB, adapter DC đi kèm đúng điện áp, cực tính và dòng theo nhãn. Tháo card mở rộng không dùng khi đã ngắt nguồn.
- [ ] 1 PC Windows có hai cổng USB dữ liệu, sạc, Quartus Programmer và driver USB-Blaster. Cần Quartus hỗ trợ Cyclone IV E nếu build lại. Chuẩn bị Git, Python 3.11, repo và thư mục lưu log. Máy chiếu nếu thuyết trình.
- [ ] Dây USB dữ liệu A–B vào **USB Blaster** tích hợp. Phân biệt với USB Host/Device. Thêm 1 adapter **USB–RS-232 DB9 thật**, driver, dây DB9 thẳng đực–cái nếu cần. Không dùng USB–TTL 3,3/5 V, RS-485 hoặc dây null modem trong cấu hình DTE–DCE thẳng.
- [ ] Oscilloscope số 2 kênh, 2 probe ×10 có kẹp, breakout DB9 xuyên thẳng đánh số chân và có điểm kẹp cách nhau, USB lưu ảnh. Nên có dây dự phòng, đồng hồ đo thông mạch và điện thoại quay LED.
- [ ] Kiểm tra SW19 **RUN**. QSF dùng KEY 3,3 V, LED 2,5 V. Đối chiếu JP7 với chữ trên board và [Terasic bảng 4-8](https://www.terasic.com.tw/attachment/archive/502/DE2_115_User_manual.pdf#page=42). Bản theo bảng này dùng 7–8 cho 3,3 V, 5–6 cho 2,5 V. Đừng mặc định jumper đúng. Nếu khác revision, xác minh manual tương ứng trước khi cấp nguồn. JP7 ảnh hưởng cả HSMC, chỉ chỉnh khi đã rút nguồn và dây có thể cấp điện.

```text
PC ── USB-Blaster/JTAG ── .sof ──────────────────► DE2-115
PC ── USB–RS-232 ── DB9 breakout ── lệnh, RX I/Q ► DE2-115 RX
PC ◄── cùng COM ─── DB9 breakout ◄─ TX I/Q, BER ── DE2-115 TX
                       │
                  scope CH1/CH2
```

Đặt breakout ngay từ đầu nếu đo. Kiểm tra hướng và mass theo mục 7 trước khi kẹp. Cắm dây, cấp nguồn, bật board. Chờ Windows nhận cả hai thiết bị. **JTAG nạp cấu hình**, **COM mang dữ liệu**. Không cần anten, LAN, USRP hoặc máy phát tín hiệu.

<a id="p3"></a>

## 3. Chuẩn bị PC trước buổi demo

Chạy PowerShell tại gốc repo, giữ cùng cửa sổ. Làm phần cài đặt khi còn Internet. Trên máy đã kiểm tra, `python` mặc định trỏ MSYS2 thiếu thư viện, nên gọi thẳng Python trong môi trường riêng.

```powershell
$py = Join-Path $PWD 'build/demo-env/Scripts/python.exe'
if (!(Test-Path $py)) {
    py -3.11 -m venv build/demo-env
    & $py -m pip install -r host/requirements.txt
}
$env:PYTHONUTF8 = '1'
& $py -m pytest -q tests -rs -p no:cacheprovider --basetemp "build/pytest-$(Get-Date -Format yyyyMMddHHmmssfff)"
if ($LASTEXITCODE) { throw 'Kiểm tra lỗi pytest' }
& $py -m serial.tools.list_ports -v
$quartus = 'D:\quartus2\quartus\bin64'
if (Test-Path $quartus) { $env:Path = "$quartus;$env:Path" }
jtagconfig
```

Trên máy khác sửa đường dẫn Quartus. Cần thấy USB-Blaster và Cyclone IV trong chuỗi JTAG. So sánh danh sách COM trước và sau khi cắm adapter, đối chiếu tên USB và VID/PID. Đóng PuTTY, terminal, Terasic Control Panel và mọi ứng dụng đang giữ COM. Chỉ dùng cổng mới xác minh.

### Chọn đúng bộ .sof

**Bản chính ngày 16/12** dùng đường dẫn sau cho các lệnh ở mục 5. Nếu đã có bộ này, bỏ qua hai phương án cũ bên dưới.

```powershell
$sof = "build/demo-p0/fpga/de2_115/output_files"
& ./fpga/de2_115/program_demo.ps1 -CheckOnly
```

**Nếu dùng file 14/12 trên máy này**, chạy đoạn sau. Nếu thiếu hoặc sai hash, dừng và chuyển sang phương án build mới.

```powershell
$sof = 'build/tung-e4d2da0/fpga/de2_115/output_files'
foreach ($line in Get-Content runs/20261214_quartus/sha256.txt) {
    $hash, $file = $line -split '\s+'
    if ((Get-FileHash "$sof/$file" -ErrorAction Stop).Hash -ne $hash) { throw $file }
    Write-Host "OK $file"
}
```

**Nếu clone mới hoặc đổi RTL**, chạy từ gốc. Dự trù thời gian compile trước buổi demo. Script chuẩn bị sinh thêm project selftest và p2 trong bản sao.

```powershell
$lab = & ./fpga/de2_115/prepare.ps1
if (!$lab) { throw 'Chưa tạo được bản tích hợp' }
$sof = Join-Path $lab 'fpga/de2_115/output_files'
Push-Location "$lab/fpga/de2_115"
try {
    foreach ($rev in 'selftest','de2_115') {
        quartus_sh --flow compile $rev
        if ($LASTEXITCODE) { throw "Lỗi build $rev" }
        Get-Content "output_files/$rev.fit.summary","output_files/$rev.sta.summary"
    }
} finally { Pop-Location }
```

Chỉ chọn file sau khi fit thành công, đúng device, clock 20 ns và setup/hold không âm ở mọi góc. Đọc cảnh báo I/O, kiểm tra pin và lưu report mới. Hash mới có thể khác. Xem [bài 11](11_host_pc_quartus.md) để chạy lại Questa G0, G2–G6 trong bản sao trước buổi lab. G1 kiểm bằng pytest, G2 đối chiếu vector TX/RX. Kiểm cả CRC sai, sai frame ID, chunk thiếu/sai offset, ABORT, gói dở và timeout trong test trước khi trình diễn. Không cố tình gây lỗi giữa 10 frame nghiệm thu.

<a id="p4"></a>

## 4. Nạp và đọc mặt board

1. Mở **Quartus → Tools → Programmer → Hardware Setup**. Chọn USB-Blaster, mode **JTAG**, bấm **Auto Detect**, kiểm tra đúng Cyclone IV. Nếu chain không đúng, dừng để kiểm tra dây và driver.
2. Chọn dòng FPGA, **Change File** và chọn đúng file trong `$sof` (xem đường dẫn bằng `Resolve-Path $sof`). Nếu danh sách trống dùng **Add File**. Tránh thêm trùng FPGA. Đánh dấu **Program/Configure**, bấm **Start**, chờ **100% Successful**. Chụp cửa sổ có tên file. Dùng .sof vào SRAM, mất cấu hình khi ngắt điện.
3. Mỗi lần nạp, nhấn rồi nhả **KEY[0]**. Quan sát LEDG[0] ít nhất 3 giây. Nếu không nháy, xử lý nguồn, nạp, reset trước khi thử COM.
4. Nếu có bản echo G0 riêng, thử chuỗi hex `00 FF 55 AA` rồi burst nhiều byte bằng công cụ serial dạng binary 115200 8N1, không local echo, so từng byte nhận. Đóng công cụ. Ghi riêng kết quả hoặc “chưa thử”. HELLO ở mục 5 chỉ chạy với bản UART đầy đủ.
5. **G3** nạp `selftest.sof`, reset, nhấn nhả **KEY[1]** một lần. Chờ LEDG[5] sáng ổn định, chụp ảnh. Chuẩn PASS trong [loopback_selftest.v](../../rtl/board/loopback_selftest.v) là đủ 4.000 frame × 256 bit, 0 lỗi. LED không cho biết số lỗi cụ thể khi thất bại. KEY[1] chạy lại sau khi xong. UART bị tắt trong bản này.
6. **G4** thay bằng `de2_115.sof`, nạp lại, reset rồi chạy mục 5. KEY[1] không phát frame ở bản UART. KEY[3:2] không dùng. SW người dùng, HEX và LCD không có chức năng hiển thị OTFS trong top này.

### Bảng đọc nhanh

Đọc theo số in cạnh LED. Sáng = 1. [Top](../../rtl/board/de2_115_top.v) và [frame_ctrl](../../rtl/board/frame_ctrl.v) quyết định ý nghĩa.

| LED | Cách giải thích khi đứng trước board |
|---|---|
| LEDG[0] | Đổi mức mỗi 0,5 s, chu kỳ 1 s. Chứng tỏ clock và reset hoạt động. Vẫn nháy khi rút COM |
| LEDG[3:1] | Ba bit trạng thái theo bảng dưới. Luôn 000 ở selftest |
| LEDG[4] | TX hoặc RX đang tính. Xung ngắn, mắt có thể bỏ lỡ. Khi chờ truyền I/Q có thể tắt |
| LEDG[5] | PASS riêng selftest. Luôn tắt ở bản UART kể cả khi BER bằng 0 |
| LEDR[0] | Lỗi endpoint, tràn FIFO RX hoặc framing UART. Giữ sáng đến reset. Ghi lại link_errors trước khi reset |
| LEDR[1] | Có lỗi bit tại rx_done gần nhất. Frame kế tiếp không lỗi sẽ xóa. Trên kênh nhiễu có thể sáng dù UART tốt |
| LEDR[2] | Có clipping TX/RX trong FPGA tại rx_done gần nhất. Xem clip_tx, clip_rx. Clipping mô hình PC xem riêng clip_channel |
| LEDG[8:6], LEDR[17:3] | Top giữ 0. Hai LED đỏ 1 và 2 cũng hoạt động ở selftest, chỉ phản ánh frame cuối, không cộng dồn |

| G3 G2 G1 (LED xanh) | Mã | Điều đang xảy ra |
|---|---|---|
| 000 | 0 IDLE | Chờ START_TX hoặc đã RELEASE |
| 001 | 1 MAKE_TX | FPGA sinh frame |
| 010 | 2 TX_READY | PC đọc TX, tính kênh, chuẩn bị BEGIN_RX |
| 011 | 3 LOAD_RX | PC gửi từng WRITE_RX |
| 100 | 4 RX_READY | Đã COMMIT_RX, đợi CSI nếu cần và START_RX |
| 101 | 5 RUN_RX | FPGA giải điều chế và đếm lỗi |
| 110 | 6 dự phòng | Nếu giữ ổn định, kiểm lại thứ tự LED và file nạp |
| 111 | 7 DONE | PC đọc kết quả rồi RELEASE về 000 |

Hai trạng thái dễ thấy là 010 và 011. Quay chậm khi chạy nhiều frame hoặc ca có training. Dùng trace xác nhận các bước nhanh, không đòi 111 sáng liên tục.

<a id="p5"></a>

## 5. Chạy P0 qua một COM

### Bắt tay và mở hồ sơ đo

```powershell
$port = Read-Host 'Nhập COM vừa xác minh, ví dụ COM12'
$run = "runs/board_$(Get-Date -Format yyyyMMdd-HHmmss)"
New-Item -ItemType Directory -Path $run -ErrorAction Stop | Out-Null
Get-FileHash "$sof/selftest.sof","$sof/de2_115.sof" | Format-List | Out-File "$run/hashes.txt"
git describe --always --dirty | Out-File "$run/revision.txt"
$image = "de2_115.sof-$((Get-FileHash "$sof/de2_115.sof").Hash)"
$opts = @('--serial',$port,'--profile','p0','--bitstream',$image)
& $py -m host.bridge @opts --probe | Tee-Object "$run/probe.txt"
if ($LASTEXITCODE) { throw 'Dừng để kiểm tra HELLO' }
```

Sau reset phải đọc được `HELLO p0 16x8 CP=2 Fs=2000000 caps=0x7 state=0 active=0 link_errors=0`. Probe gửi HELLO và GET_STATUS. Dòng bitstream do người chạy cung cấp, FPGA không tự xác nhận hash. Fs là tốc độ mẫu trong mô hình. COM chạy 115200 baud, 8 data, không parity, 1 stop, tắt RTS/CTS và XON/XOFF.

### Identity, giữ nguyên kết nối trong cả lượt

```powershell
& $py -m host.bridge @opts --case identity --frames 10 --first-id 1 --out "$run/identity"
if ($LASTEXITCODE) { throw 'Dừng và lưu log lỗi identity' }
$s = Get-Content "$run/identity/summary.json" -Raw | ConvertFrom-Json
$s.frames | Format-Table frame_id,bits_checked,bit_errors,flags,link_errors,tx_cycles,rx_cycles
$bad = @($s.frames | Where-Object {
    $_.bits_checked -ne 256 -or $_.bit_errors -ne 0 -or $_.flags -or $_.transport_error -or $_.link_errors
})
if (($s.frame_ids -join ',') -ne ((1..10) -join ',') -or $s.bits_checked -ne 2560 -or
    $s.bit_errors -ne 0 -or $s.config.initial_link_errors -ne 0 -or $bad.Count) { throw 'G4 identity chưa đạt' }
Get-Item "$run/identity/1_tx.iq","$run/identity/1_rx.iq" | Select-Object Name,Length
```

**Cách trình bày frame 1** — Board sinh 16 × 8 ký hiệu QPSK, mỗi ký hiệu mang 2 bit. Sau CP có 8 × (16 + 2) = 144 mẫu TX. PC đọc 576 byte qua hai READ_TX (512 + 64), chạy kênh identity rồi gửi cửa sổ 176 mẫu có thêm 32 mẫu dự phòng, 704 byte qua hai WRITE_RX (512 + 192). Cùng ID từ START_TX đến RELEASE. Một mẫu gồm I rồi Q, mỗi thành phần int16 little-endian Q2.14, chia 16.384 để ra giá trị thực. Chỉ vào bốn cặp I/Q trên terminal, đối chiếu phần hữu ích. Hai file khác chiều dài là đúng.

**Điều kiện đạt identity** — Xem 10 dòng DONE, ID 1–10 liên tục không trùng, mỗi dòng 0/256, tổng 0/2.560, không lỗi link, transport hoặc cờ lỗi. Kiểm tra thêm clip và các LED đỏ. Chỉ kết luận chưa quan sát thấy lỗi trên số bit đã thử. Nếu đứt giữa lượt, giữ log, khắc phục, tạo thư mục mới và chạy lại đủ 10 frame liên tục.

### AWGN và đối chiếu phần mềm

```powershell
& $py -m host.bridge @opts --case awgn_20 --first-id 11 --frames 1 --out "$run/awgn20"
if ($LASTEXITCODE) { throw 'Kiểm tra frame AWGN' }
Import-Csv "$run/awgn20/frames.csv" | Format-List
```

Quan sát RX khác TX do nhiễu 20 dB. Có thể vẫn 0/256. Không dùng một frame để kết luận đường cong BER. Nếu muốn minh họa LEDR[1], chạy riêng sau nghiệm thu, chẳng hạn `& $py -m host.bridge @opts --case identity --snr-db 0 --first-id 12 --out "$run/noisy0"`. Ghi rõ đã thêm AWGN 0 dB, xem số lỗi thực tế và clipping, không hứa trước LED nào sẽ sáng.

Chạy đoạn dưới sau AWGN và chạy lại sau mục 6. Dùng đúng RX đã lưu, không sinh nhiễu khác.

```powershell
& $py -c "import sys,json; from model.sweep import compare_runs; print(json.dumps(list(compare_runs([sys.argv[1]]))))" $run |
    ConvertFrom-Json | ForEach-Object { $_ } | Export-Csv "$run/replay.csv" -NoTypeInformation
Import-Csv "$run/replay.csv" | Format-Table frame_id,case,mode,board_bits,model_bits,board_errors,model_errors,model_flags
```

Yêu cầu đủ dòng, nguồn I/Q là dump, không có trường kết quả rỗng, kiểm tra số bit và số lỗi từng ID trong từng thư mục. Nếu lệch, giữ file RX, seed và flags để phân tích. R0 đối chiếu fixed_rx. Khớp bộ đếm chưa chứng minh từng bit quyết định đều trùng.

<a id="p6"></a>

## 6. Mở rộng khi G4 ổn định

Chạy thử trước buổi báo cáo. Sau khi lưu G4, xác nhận không còn frame đang chạy, reset KEY[0], probe lại. Compare mở lượt mới, ID bắt đầu lại từ 1. Giữ nguyên P0 UART.

```powershell
& $py -m host.compare @opts --out "$run/detector"
if ($LASTEXITCODE) { throw 'Đọc comparison.csv trước khi kết luận' }
Import-Csv "$run/detector/comparison.csv" | Format-Table frame_id,case,offset,mode,bit_errors,sync_offset,taps_ok,passed
```

- **G5**. Hai tap tĩnh R0/R1 rồi ba tap Doppler. R0 bỏ qua cân bằng. R1 nhận CSI qua SET_CSI và chạy CG. So READ_TAPS đúng từng trường với CSI gửi, BER, clip, số vòng và cycles với R0 và replay. Cùng ca và offset phải cùng rx_sha256.
- **G6**. Trên ba tap có delay 0/1/2 mẫu và Doppler 0/+500/−1.000 Hz, so R0/R1/R2 tại offset 0, 8, 16. R2 tự đồng bộ bằng 4.096 mẫu training, timing 0xFFFF, không gửi tap thật. Mở summary.json của `doppler_three_tap_s8_r2`, chỉ sync_offset=8 và bảng (delay, phase_inc, I, Q). Đổi phase_inc × 2.000.000 / 2³² ra Hz, I/Q chia 16.384. [host.compare](../../host/compare.py) yêu cầu delay đúng, sai số phase_inc ≤ 2.000, I và Q mỗi thành phần ≤ 60 LSB.
- Tổng 11 dòng, kiểm tra passed=True, bits_checked=256, flags=0. Kênh sạch yêu cầu R1/R2 không lỗi. R0 có thể cũng không lỗi, khi đó chưa chứng minh detector cải thiện BER. Chạy lại replay ở mục 5 và so từng mode. Kiểm tra trace với lệnh sau, kỳ vọng SET_CSI chỉ cho ID 2, 4, 7, 10 (R1), không có cho 5, 8, 11 (R2).

```powershell
& $py -c "import sys; from host.protocol import decode,Op; print([p.frame_id for line in open(sys.argv[1]) if (p:=decode(bytes.fromhex(line.split()[0]))).opcode==Op.SET_CSI])" "$run/detector/uart.hex"
```

P2 thuộc G7. Chỉ đưa vào nếu đã có riêng kiểm thử vector, fit, timing và log board đúng profile. Không đổi .sof giữa buổi chính để thử lần đầu.

<a id="p7"></a>

## 7. Đo oscilloscope tại breakout DB9

### 7.1. Điểm đo và an toàn

Dùng [kết nối RS-232 của Terasic, hình 4-24](https://www.terasic.com.tw/attachment/archive/502/DE2_115_User_manual.pdf#page=57) và [sơ đồ DTE–DCE của NI](https://download.ni.com/support/manuals/370128a.pdf#page=74). Bảng dưới giả sử adapter PC chuẩn DTE và dây thẳng. Đọc số **trên breakout phía adapter**. Mặt hàn và mặt tiếp xúc soi gương nhau. Nếu chưa chắc, ngắt hai thiết bị khỏi dây và kiểm thông mạch 2–2, 3–3, 5–5. Kiểm pinout adapter trước khi nối.

| Đầu dò | Điểm trên DB9 phía PC | Dữ liệu để nhận biết |
|---|---|---|
| Mass cả hai kênh | 5, signal ground đã xác nhận | Chung tham chiếu. Không dùng vỏ giắc thay chân 5 |
| CH1 | 3, TXD của PC | Lệnh đi trước, dữ liệu dài khi WRITE_RX |
| CH2 | 2, RXD của PC | Phản hồi board, dữ liệu dài khi READ_TX |

Theo [hướng dẫn nối đất Tektronix](https://www.tek.com/en/documents/primer/setting-and-using-oscilloscope), vỏ BNC và kẹp mass của scope bàn thường nối chung với đất bảo vệ. Giữ nguyên tiếp địa. Chỉ kẹp khi đã xác nhận signal ground có thể nối đất an toàn. Nếu không rõ chênh thế hoặc có cách ly, dừng và nhờ kỹ thuật viên dùng probe vi sai phù hợp. Không kẹp mass vào TX/RX, không đo giữa hai chân bằng cách kẹp mass vào một dây tín hiệu. Đấu khi tắt nguồn, mass trước, đầu đo sau, kiểm tra không chập rồi cấp nguồn. Nếu vừa tắt board phải nạp lại. Khi tháo, ngắt nguồn, gỡ đầu đo trước mass.

**Cấu hình ban đầu**. Bù probe theo ngõ CAL của máy. Cả probe và menu đặt ×10, input 1 MΩ, DC coupling, 5 V/div, đặt mốc 0 V dễ nhìn, giới hạn băng thông 20 MHz nếu có. Không dùng 50 Ω. Bắt đầu 1 ms/div, Single, trigger cạnh lên CH1 gần 0 V, pre-trigger 10–20%. Đặt ≥ 10 MS/s khi soi bit, kiểm tra lại sample rate khi đổi timebase. Mỗi lần đo bấm Single trước khi chạy lệnh. Nếu không bắt được, chuyển Auto xem mức chờ rồi về Single.

### 7.2. Bốn ảnh nên mang vào báo cáo

**A — Mức điện và một byte.** Nạp P0 UART, reset, chuyển 10 µs/div. Bấm Single rồi chạy `& $py -m host.bridge @opts --probe`. Zoom byte đầu CH1. Đo Vmin, Vmax, Vpp và mức nghỉ. Lặp với trigger CH2. Theo [Analog Devices](https://www.analog.com/en/resources/technical-articles/2022/07/16/07/14/guide-to-selecting-and-using-rs232-rs422-and-rs485-serial-data-standards.html), ở DB9 mức nghỉ/logic 1 âm dưới −3 V, start/logic 0 dương trên +3 V, vùng giữa không xác định ở đầu thu. Ghi mức ổn định giữa bit, không dùng gai nhiễu làm mức logic. DB9 đảo cực so với UART logic trong FPGA.

- Bit danh định 1/115200 ≈ **8,681 µs**. [UART TX RTL](../../rtl/transport/uart_tx.v) chia nguyên 50 MHz cho 115200 được 434 clock/bit, nên CH2 kỳ vọng **8,680 µs**. Dùng cursor trên xung rộng đúng một bit hoặc đo nhiều bit đã biết rồi chia. Sai số (%) = 100 × (T đo / T danh định − 1).
- 8N1 gồm 1 start + 8 dữ liệu LSB trước + 1 stop, khoảng **86,81 µs/byte** nếu liên tục. HELLO đầu tiên có byte COBS 0x03, sau start là hai bit 1 rồi sáu bit 0 và stop 1. Đo từ đầu start đến đầu start kế khi hai byte liền nhau. Không coi mọi khoảng giữa hai cạnh là một bit.
- Nếu có decode, chọn UART 115200 8N1, LSB first, inverted/idle low trên tín hiệu DB9, threshold 0 V, hex. Chỉ đảo một lần. So byte với trace hoặc [gói mẫu đầu tiên](../../runs/20261214_questa/uart/uart.hex). Dây mang COBS, có 00 cuối gói. Không mong thấy chữ HELLO dạng ASCII.

**B — Hỏi và đáp.** Đặt 1–2 ms/div, trigger CH1, chạy lại probe. Chỉ vào HELLO CH1 rồi phản hồi CH2, sau đó GET_STATUS. HELLO request 18 byte ≈ 1,56 ms, reply 31 byte ≈ 2,69 ms khi không có khoảng nghỉ. Đo từ cuối stop cuối request tới start đầu reply. Nếu khó thấy cuối stop, lấy thời điểm start byte cuối cộng 10 bit. Ghi khoảng quay vòng này riêng, không gọi là thời gian chạy OTFS.

**C — Một frame hai chiều.** Đặt 20–50 ms/div, Single CH1, chọn bộ nhớ sâu, chạy lệnh sau khi đã hoàn tất G4. Nếu máy giảm sample rate quá thấp, chụp tổng quan rồi bắt lại riêng từng cụm ở 5–10 ms/div.

```powershell
& $py -m host.bridge @opts --case identity --first-id 21 --out "$run/scope21"
Get-Content "$run/scope21/uart.hex" | ForEach-Object {
    $a,$b = $_ -split '\s+'
    [pscustomobject]@{PC_bytes=$a.Length/2; FPGA_bytes=$b.Length/2}
} | Format-Table
```

Tìm cụm dài CH2 khi PC đọc TX, sau đó cụm dài CH1 khi PC ghi RX. Phần 512 byte riêng đã cần 44,44 ms. Trên dây còn opcode, header, offset, CRC, COBS và delimiter. Lấy số byte thực trong từng cột × 10 / 115200 để so với độ rộng cụm tương ứng. Trace bridge bắt đầu sau probe nội bộ ban đầu, có thể thấy thêm gói ngắn ở đầu ảnh. Đổi thư mục và ID nếu bắt lại.

**D — Vì sao thời gian demo dài hơn thời gian FPGA tính.** Chụp màn hình scope kèm dòng thời gian cùng ID. Đo từ đầu READ_TX đầu tiên đến hết phản hồi READ_TX cuối, rồi từ BEGIN_RX đến hết ACK COMMIT_RX. So với t_uart_tx_s và t_uart_rx_s. Chỉ payload I/Q đã cần tối thiểu **50,00 ms + 61,11 ms**. Host còn chịu chi phí driver, giao thức và lập lịch. Khoảng trống giữa hai chiều có cả PC và USB, không suy ra chính xác t_channel_s từ ảnh. Dùng số host ghi và tính riêng **thời gian FPGA (µs) = cycles / 50** cho từng chiều ở 50 MHz. t_total_s còn tính các lệnh điều khiển.

**Giới hạn của phép đo**. Scope tại DB9 chỉ thấy dữ liệu nối tiếp đã đóng gói. Xem dạng sóng I/Q bằng file .iq, so BER bằng READ_RESULT. Top hiện không xuất GPIO debug, DAC, clock hay tín hiệu busy riêng ra header. Không chọc probe vào chân BGA, thạch anh hoặc đoán chân GPIO. Muốn kiểm tra nội bộ, chuẩn bị bản Signal Tap có core_tx_busy, core_rx_busy, core_rx_done, state và bộ đếm, lấy mẫu CLOCK_50, trigger cạnh lên busy, kiểm lại timing sau compile. Đó là đo logic nội bộ riêng.

<a id="p8"></a>

## 8. Khi demo gặp lỗi

| Triệu chứng | Kiểm tra theo thứ tự |
|---|---|
| Không thấy JTAG hoặc LEDG[0] đứng yên | Nguồn, cáp dữ liệu đúng USB Blaster, SW19 RUN, driver, jtagconfig, đúng file nạp, KEY[0] đã nhả. Chưa sửa baud ở bước này |
| COM bị từ chối hoặc timeout | Rút/cắm xác định USB COM, đóng chương trình giữ cổng, kiểm tra đang nạp de2_115.sof. CH1 im khi probe thì xem cổng/adapter/trigger. CH1 có, CH2 im thì xem dây thẳng, hướng TX/RX, reset và bitstream |
| Có cả hai chiều nhưng decode sai | Kiểm 8N1, đảo cực decoder DB9, mass, mức điện và Tbit. Nếu có LEDR[0], chụp lại và lưu trace. Timeout host 2 s mỗi giao dịch, TIMEOUT_CYC của endpoint là 500.000 clock ≈ 10 ms cho gói dở |
| Board not idle hoặc đứt giữa frame | Lưu ID, state, trace. Không phát lại lệnh hết hạn một cách mù quáng. Xác nhận không còn chương trình điều khiển, reset KEY[0] để bỏ lượt dở, probe lại rồi tạo run mới |
| BER khác 0 ở identity | Không chuyển qua detector. Kiểm tra flags, link_errors, clip, số byte, offset, seed, so RX với model. flags bit 0/1/2 lần lượt là lỗi sync/CSI/CG. Không tính frame lỗi vào BER hợp lệ |
| Scope chưa sẵn sàng | Giữ demo COM và log, ghi phép đo còn thiếu. Nếu chỉ còn selftest hoặc replay, dán nhãn rõ nguồn và mốc chưa đạt |

<a id="p9"></a>

## 9. Lịch chạy đề xuất và phiếu ghi

**Hôm trước** — Dành một buổi chạy từ đầu, kể cả tắt nguồn rồi nạp lại, xác nhận COM sau khi cắm lại, lưu ảnh A–D và log sạch dự phòng. Kiểm thử màn hình máy chiếu và độ lớn font. Trước giờ báo cáo 20 phút, lắp breakout, nạp thử và kiểm trigger. Phân công một người giữ bàn phím, một người chỉ LED và scope nếu đủ người.

| Phút | Thao tác trực tiếp | Câu cần trả lời |
|---|---|---|
| 0–1 | Chỉ dây, board, PC và breakout | JTAG nạp gì, COM chở gì, kênh nằm ở đâu? |
| 1–3 | Selftest, KEY[1], LEDG[5], đổi sang P0 UART | Lõi có tự khôi phục bit khi chưa qua PC không? |
| 3–5 | Probe, bắt ảnh A/B | Ai gửi trước, mức logic và baud có đúng không? |
| 5–7 | Identity 10 frame, chỉ ID 1, tổng BER, ảnh C/D | Bao nhiêu bit đã kiểm, thời gian nằm ở đâu? |
| 7–9 | AWGN, replay, mở CSV | I/Q thay đổi thế nào, model có cùng bộ đếm không? |
| 9–12 | Nếu đã thử đạt, chạy compare, chỉ offset 8 và trace | CSI do ai cung cấp, R2 có tự đồng bộ không? |

Sao chép phiếu dưới vào thư mục lượt đo. Để trống mục chưa đo. Giữ nguyên cả lượt lỗi. Chép riêng thư mục runs đầy đủ sang ổ dự phòng vì Git bỏ qua phần lớn file .iq.

```text
Ngày/giờ, người đo, board/revision, chip, JP7, SW19 =
Quartus, Git revision, hash .sof, adapter, COM, baud =
Scope, probe, hệ số, sample rate, time/div, trigger =
Echo G0 / selftest G3 / HELLO và link_errors =
Ảnh A CH1/CH2: idle, Vmin, Vmax, Vpp, Tbit, Tbyte, sai số =
Ảnh B: thời lượng HELLO, thời gian quay vòng, thời lượng reply =
Ảnh C/D: ID, READ_TX ms, BEGIN_RX đến COMMIT_RX ms =
G4: danh sách ID, lỗi/bit, BER, flags, clip, mất/trùng =
TX/RX cycles và µs, UART TX/RX s, PC channel s, tổng s =
AWGN: SNR, seed, noise_seed, lỗi/bit board và replay =
G5/G6: case, mode, offset đặt/đo, taps, CG, SHA RX, kết quả =
Đường dẫn ảnh, video, summary.json, frames.csv, uart.hex, .iq, replay.csv =
Mốc đạt / chưa đạt / chưa đo và nguyên nhân =
```
