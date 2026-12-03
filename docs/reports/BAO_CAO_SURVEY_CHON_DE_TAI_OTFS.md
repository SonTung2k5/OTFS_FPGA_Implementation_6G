# Báo cáo survey chọn đề tài

**Đề tài:** Thiết kế và kiểm chứng bộ thu phát OTFS băng gốc trên FPGA DE2-115 với hai PC, hướng tới ứng dụng truyền thông di động 6G.

**Nhóm:** [Tên nhóm] · **Thành viên:** [Họ tên, MSSV của TV1–TV4] · **Môn học:** [Tên môn học].

Đề xuất chọn một nguyên mẫu chạy theo từng frame: FPGA thực hiện cả TX và RX, PC A điều khiển và chuyển dữ liệu, PC B mô phỏng kênh. Demo trình bày được đường đi của mẫu I/Q, vai trò của từng thiết bị và số lỗi bit do FPGA đếm. **P0 qua hai PC là sản phẩm tối thiểu đề xuất. Detector và tự ước lượng kênh trên P0 là mục tiêu kỹ thuật đầy đủ. P2 là mục tiêu mở rộng có điều kiện.** [Plan kỹ thuật DE2-115 và hai PC, mục 1–7](../design/PLAN_OTFS_DE2_115.md)

## 1. Phạm vi và cách đọc survey

Khảo sát gồm **10 bài báo, 10 repository GitHub và 10 sản phẩm thương mại**. Bảng phân biệt chức năng, chỉ tiêu được đánh giá và giới hạn khi áp dụng. Bài báo có cả mô phỏng và testbed. GitHub cung cấp mã, tài liệu hoặc test công khai. Sản phẩm thương mại gồm kit FPGA, SDR, thiết bị mô phỏng kênh và phần mềm thương mại phục vụ các khối của đề tài. Các cột ưu và nhược điểm đánh giá mức phù hợp với DE2-115.

Đây là báo cáo chọn đề tài. Kết quả nghiên cứu tham khảo và thông số hãng được trích theo cấu hình của từng nguồn. Các mức nghiệm thu ở mục 6 là yêu cầu dự kiến, chưa phải kết quả đo của nhóm.

## 2. Khảo sát 10 bài báo

| ID | Bài báo | Chức năng và chỉ tiêu được xét | Ưu điểm | Nhược điểm hoặc giới hạn áp dụng |
|---|---|---|---|---|
| B01 | Isik và cộng sự, 2023. [FPGA Implementation of OTFS Modulation for 6G Communication Systems](https://arxiv.org/html/2310.09671) | TX/RX OTFS trên Zynq RFSoC, đối chiếu VHDL–MATLAB. Báo tài nguyên, clock, công suất và độ trễ thiết kế 12,17 µs. | Có sơ đồ khối, kích thước luồng và bảng tài nguyên để làm mẫu báo cáo. | Phần cứng và phạm vi đo khác Cyclone IV E. Tác giả để tích hợp RF cho bước sau. |
| B02 | Kumar & Kumar, 2026. [Hardware Implementation and Analysis of OTFS Transceiver on FPGA](https://cris.bgu.ac.il/en/publications/hardware-implementation-and-analysis-of-otfs-transceiver-on-fpga/) | Thu phát OTFS trên Artix-7 với FFT radix-2 R2MDC. So bộ nhân phức với CORDIC theo LUT/FF, tần số, độ trễ và công suất. | Có đối chứng kiến trúc khi cần giảm tài nguyên hoặc cải thiện timing. | Bản tóm tắt công khai có lỗi hiển thị một số phần trăm. Cần đo lại bằng LE, RAM, DSP của DE2-115. |
| B03 | Thaj & Viterbo, 2019. [OTFS Modem SDR Implementation and Experimental Study of Receiver Impairment Effects](https://engit.monash.edu/profiles/wp-content/uploads/2017/09/icc19Tharaj.pdf) | Testbed USRP/LabVIEW, đồng bộ, CFO và DC offset. Đo BER/FER theo gain phát cho 4-QAM/16-QAM, trung bình 10.000 frame mỗi mức gain. | Minh họa cách chia nhiệm vụ radio và host, cách ghi mẫu số và so OTFS/OFDM cùng thiết bị. | Các lỗi RF và gain phát không tương đương nhiễu số và lỗi UART/TCP của đề tài. |
| B04 | Yap và cộng sự, 2023. [A Proof of Concept for OTFS Resilience in Doubly-Selective Channels by GPU-Enabled Real-Time SDR](https://arxiv.org/html/2309.12861) | USRP và GPU thực hiện thu phát, ước lượng kênh và MP. So throughput chuẩn hóa theo Doppler ở cùng điều chế, code rate, SNR. | Chỉ ra cách kiểm soát điều kiện thử và tính ảnh hưởng của overhead pilot/CP. | Setup RF/GPU và kênh TDL 23 tap khác cấu hình board và bộ ca thử ít tap. |
| B05 | Hadani và cộng sự, 2018. [Orthogonal Time Frequency Space Modulation](https://arxiv.org/abs/1808.00519) | Dạng sóng delay–Doppler với bộ cân bằng. So BLER mô phỏng với OFDM ở các ca Doppler cao, gói ngắn hoặc nhiều anten. | Giải thích lý do chọn OTFS cho bài toán kênh biến đổi theo thời gian. | Kết quả phụ thuộc equalizer và thiết lập mô phỏng, chưa cho ngân sách RTL hoặc đường host–board. |
| B06 | Farhang và cộng sự, bản tác giả 2017. [Low Complexity Modem Structure for OFDM-based OTFS](https://arxiv.org/pdf/1710.00655) | Gộp các biến đổi OTFS với điều chế/giải điều chế OFDM. So số phép nhân phức của hai đường. | Cơ sở cho đường rút gọn dùng FFT/IFFT theo Doppler và test đầy đủ–rút gọn của G1. | Số phép toán là kết quả phân tích. Scaling, số bit và timing vẫn cần kiểm trên thiết kế nhóm. |
| B07 | Raviteja và cộng sự, 2018. [Interference Cancellation and Iterative Detection for OTFS](https://ecse.monash.edu/staff/eviterbo/papers/twc18Raviteja.pdf) | Phân tích giao thoa và dùng MP cho phát hiện ký hiệu. Xét BER, hội tụ, phép toán và bộ nhớ. | Gợi ý đo đồng thời độ đúng, số vòng và chi phí detector. | MP có cấu trúc khác LMMSE-CG trong plan. Số vòng hội tụ của MP không áp dụng trực tiếp cho CG. |
| B08 | Raviteja, Phan & Hong, 2019. [Embedded Pilot-Aided Channel Estimation for OTFS in Delay-Doppler Channels](https://arxiv.org/pdf/1808.08360) | Pilot/guard nhúng, ước lượng theo ngưỡng và MP. So BER với CSI lý tưởng và tính overhead theo Doppler. | Mẫu để thiết kế phép thử đối chứng CSI thật với CSI ước lượng. | Pilot nhúng khác training riêng 4.096 mẫu của đề tài, nên không dùng nguyên tỷ lệ overhead của bài. |
| B09 | Thaj & Viterbo, 2020. [Low Complexity Iterative Rake Decision Feedback Equalizer for Zero-Padded OTFS Systems](https://arxiv.org/abs/2005.02192) | Dùng rake/MRC và phản hồi quyết định cho ZP-OTFS. Xét BER, độ phức tạp và tốc độ hội tụ. | Có đối chứng để thấy lợi ích và chi phí của cân bằng lặp. | Khai thác cấu trúc zero padding. Muốn dùng thuật toán với CP mỗi subsymbol phải kiểm chứng mô hình lại. |
| B10 | Li & Yu, IEEE TCOM 2023. [Doubly-Iterative Sparsified MMSE Turbo Equalization for OTFS Modulation](https://arxiv.org/abs/2207.00866) | DI-S-MMSE turbo, dùng cấu trúc thưa. Xét BER và độ phức tạp, mô phỏng báo suy giảm 0,2 dB do thưa hóa tại BER 10⁻⁴. | Có mã tái lập và cách đối chiếu giữa BER với độ phức tạp. | Turbo, GMRES và FSPAI khác CG trong plan. Số liệu BER chỉ đại diện cho cấu hình của bài. |

## 3. Khảo sát 10 repository GitHub

| ID | Repository | Tính năng và bằng chứng công khai | Ưu điểm | Nhược điểm hoặc giới hạn áp dụng |
|---|---|---|---|---|
| GIT01 | [textremo/Phy_Mod_OTFS](https://github.com/textremo/Phy_Mod_OTFS) | MATLAB/Python, lưới DD, điều chế, kênh Doppler, pilot và MP. Có test loại xung, NMSE và SER. | Có cả ví dụ theo khối và kịch bản đầy đủ. | Kiểm lại trục DD, CP, thứ tự serialize và scaling trước khi dùng làm nguồn vector. |
| GIT02 | [JRW-lab/Common_Wireless_Simulator](https://github.com/JRW-lab/Common_Wireless_Simulator) | GUI và profile waveform. Ghi BER, SER, FER, throughput và số vòng detector theo ca. | Mẫu cho cấu hình chạy và hình kết quả có kèm số frame. | Phụ thuộc MATLAB/toolbox. Chỉ số mô phỏng không bao gồm đường board hoặc UART. |
| GIT03 | [Alga53/DISMMSE-Turbo-Equalizer-for-OTFS](https://github.com/Alga53/DISMMSE-Turbo-Equalizer-for-OTFS) | Script MATLAB tái lập LMMSE, DI-S-MMSE và turbo, cho cấu hình số vòng. | Dễ lần từ script về phép đo BER của B10. | Đi cùng B10 nên dùng chung bằng chứng, và thuật toán khác solver fixed-point của nhóm. |
| GIT04 | [CanZheng0331/EP_Channel_Estimation_OTFS](https://github.com/CanZheng0331/EP_Channel_Estimation_OTFS) | Ước lượng pilot nhúng, vẽ đáp ứng DD, NMSE theo SNR pilot và BER theo SNR dữ liệu. | Có ví dụ trực quan để trình bày Doppler phân số. | Estimator dùng pilot nhúng, cần tự tạo vector cho chuỗi training của P0. |
| GIT05 | [gyL-communication/OTFS-channel-estimation](https://github.com/gyL-communication/OTFS-channel-estimation) | Python từ sinh dữ liệu, điều chế đến huấn luyện và đánh giá estimator. README có hình kênh và pilot. | Tham khảo cách tổ chức luồng và minh họa kênh. | README không nêu ngưỡng định lượng. Huấn luyện mô hình vượt phạm vi estimator của nhóm. |
| GIT06 | [FuqiZheng/OTFS](https://github.com/FuqiZheng/OTFS) | MATLAB mô phỏng TX/RX, đa đường, MP và BER, làm môi trường cho điều chế thích nghi. | Có ví dụ đo BER trong ca kênh thay đổi. | Bối cảnh điều chế thích nghi dưới nước khác kịch bản lab của đề tài. |
| GIT07 | [shateiely/OTFS-and-OFDM-Transceivers](https://github.com/shateiely/OTFS-and-OFDM-Transceivers) | Flowgraph GNU Radio, demo truyền tệp theo README. | Cách bố trí khối TX/RX dễ dùng khi giải thích demo. | README chưa công bố benchmark BER/latency. Demo của nhóm ưu tiên PRBS để xác minh từng bit. |
| GIT08 | [cabal312512/WaveForge-X](https://github.com/cabal312512/WaveForge-X) | Receiver dùng LMMSE đặc, PCG và mô phỏng Monte Carlo ghép cặp. | Gợi ý cách cố định đầu vào và đối chiếu nghiệm solver. | Reduced prefix khác CP mỗi subsymbol. Đây là tham chiếu phương pháp đo, chưa thay thế golden model P0. |
| GIT09 | [alexforencich/verilog-uart](https://github.com/alexforencich/verilog-uart) | UART Verilog, `valid/ready`, lỗi stop bit/overrun, testbench cocotb. | Hữu ích để thiết kế phép thử UART, stall và byte lỗi. | Repo đã ngừng bảo trì. CRC, COBS và điều khiển frame vẫn phải kiểm theo giao thức của nhóm. |
| GIT10 | [cmcqueen/cobs-c](https://github.com/cmcqueen/cobs-c) | COBS/COBS-R bằng C, test C/Python, mô tả overhead và delimiter 0x00. | Có ví dụ byte gốc/mã hóa để đối chiếu Python và RTL. | Cần dùng COBS thường đúng đặc tả. Kiểm CRC và trạng thái frame ở tầng giao thức của nhóm. |

## 4. Khảo sát 10 sản phẩm thương mại

| ID | Sản phẩm và nguồn hãng | Tính năng hoặc thông số công bố | Ưu điểm cho bài toán | Nhược điểm hoặc giới hạn |
|---|---|---|---|---|
| TM01 | [Terasic DE2-115](https://www.terasic.com.tw/cgi-bin/page/archive.pl?CategoryNo=17&Language=English&No=502) · [Manual](https://www.terasic.com.tw/wiki/images/f/ff/DE2_115_User_manual_2013.pdf) | Cyclone IV E EP4CE115, 114.480 LE, khoảng 3,9 Mbit RAM, 266 bộ nhân theo hãng. Có USB-Blaster và DB9 RS-232. | Board nhóm đang có. Tách rõ dây nạp và dây I/Q, phù hợp trình bày P0 theo từng frame. | UART 115200 8N1 giới hạn tốc độ demo theo cấu hình chọn. P2 cần xác nhận fit, timing và chạy thật. |
| TM02 | [Digilent Arty A7-100T](https://digilent.com/shop/arty-a7-100t-artix-7-fpga-development-board/) | Artix-7, USB-JTAG/UART, DDR3L, Ethernet. | Kit tham chiếu cho demo FPGA và luồng công cụ Xilinx. | Đổi board đòi hỏi Vivado, đổi pin, constraints, IP và chạy lại kiểm chứng. |
| TM03 | [AMD ZCU111 RFSoC Evaluation Kit](https://www.amd.com/en/products/adaptive-socs-and-fpgas/evaluation-boards/zcu111.html) | RFSoC tích hợp ADC/DAC tốc độ cao, CPU Arm và programmable logic. | Nền tảng tham chiếu sát phần cứng trong B01, hỗ trợ nghiên cứu từ FPGA đến RF. | Cần bộ kit và luồng phát triển RFSoC riêng. Chênh lệch tài nguyên làm các số liệu khó so trực tiếp với DE2-115. |
| TM04 | [Ettus USRP B210](https://www.ettus.com/all-products/ub210-kit/) | SDR hai kênh, 70 MHz–6 GHz, USB 3.0 và băng thông RF tức thời tối đa 56 MHz theo hãng. | Thuận tiện để mở rộng thành demo RF có host PC. | Cần SDR, UHD và xử lý sample stream. Phải bổ sung modem và phép thử RF cho đề tài. |
| TM05 | [Ettus USRP X310](https://kb.ettus.com/X300/X310) | Kintex-7, hai khe daughterboard RF, giao tiếp PCIe/10 GigE, nền tảng hỗ trợ đến 160 MHz baseband theo cấu hình. | Nền tảng testbed băng rộng, có thể tham khảo cách tách phần radio và host của B04. | Dải tần/băng thông phụ thuộc daughterboard. Tích hợp cần hạ tầng mạng và đồng bộ phù hợp. |
| TM06 | [NI Ettus USRP X410](https://www.ettus.com/all-products/usrp-x410/) | Zynq RFSoC, 4 kênh TX/RX, băng thông tối đa 400 MHz theo hãng. | Tài nguyên và RF phù hợp nghiên cứu băng rộng, đa kênh. | Phức tạp hơn nhu cầu SISO băng gốc. Băng thông thiết bị không xác định goodput của modem OTFS. |
| TM07 | [Analog Devices ADALM-PLUTO](https://www.analog.com/en/resources/evaluation-hardware-and-software/evaluation-boards-kits/adalm-pluto.html) | SDR giáo dục 1 TX/1 RX, 325 MHz–3,8 GHz, đến 20 MHz băng thông tức thời, USB 2.0, libiio. | Hợp với một hướng demo RF SISO và có hệ sinh thái GNU Radio/Python. | Luồng USB 2.0 và băng thông RF là hai chỉ tiêu riêng. Dùng thiết bị này cần thêm tích hợp và đo đường RF. |
| TM08 | [Keysight F8800B PROPSIM F64](https://www.keysight.com/ie/en/assets/3122-2164/data-sheets/F8800B-PROPSIM-F64-Radio-Channel-Emulator.pdf) | Bộ giả lập kênh RF, có cấu hình đa cổng cho fading, mesh và MIMO. | Tham khảo cách xây ca kênh kiểm soát được và lặp lại được. | Cần thiết bị lab chuyên dụng. Số đường thực hiện phụ thuộc băng thông và cấu hình kênh. |
| TM09 | [Rohde & Schwarz SMW200A](https://www.rohde-schwarz.com/us/product/smw200a-productstartpage_63493-38656.html) | Máy phát vector, băng thông điều chế tối đa 2 GHz, tùy chọn giả lập fading đến 800 MHz theo hãng. | Tham khảo cách kiểm thử đầu thu bằng tín hiệu chuẩn và ca fading đã biết. | Các khả năng phụ thuộc option, và để đo lỗi vẫn cần đầu thu cùng phép đo riêng. |
| TM10 | [MathWorks Communications Toolbox](https://www.mathworks.com/products/communications.html) · [Ví dụ OTFS](https://www.mathworks.com/help/comm/ug/otfs-modulation.html) | Bộ công cụ thương mại để mô phỏng link. Ví dụ OTFS minh họa kênh có Doppler, ước lượng và cân bằng, so với OFDM. | Dễ xem sơ đồ, đối chiếu kết quả và tạo hình minh họa. | Cần license và phiên bản phù hợp. Kết quả float phải được đối chiếu với quy ước fixed-point của RTL. |

## 5. Lựa chọn hướng thực hiện và cải tiến

| Hướng | Giá trị và chi phí | Vai trò trong môn học |
|---|---|---|
| Mô phỏng Python/MATLAB | Chạy nhiều seed và điểm SNR nhanh, đối chiếu được thuật toán. Chưa kiểm được dây, frame, timing hay tài nguyên FPGA. | Dùng làm golden model, sinh vector và chạy sweep. |
| **DE2-115 + hai PC, mô phỏng kênh số** | Có RTL và board thật, tái lập kênh theo seed, thấy rõ UART/TCP. Truyền theo frame vì UART giới hạn tốc độ. | **Chọn làm cấu hình bàn giao.** Tận dụng board hiện có và kiểm riêng thuật toán, phần cứng, giao thức. |
| SDR/RF hoặc đổi sang RFSoC | Thử được hiệu ứng RF thật, cần thêm thiết bị, công cụ, đồng bộ và phép đo. | Hướng mở rộng sau khi xác nhận nguyên mẫu băng gốc. |

Các cải tiến dưới đây là nội dung nhóm đề xuất thực hiện hoặc làm rõ trong demo, so với các cách làm đã khảo sát.

| Ưu tiên | Cải tiến và cơ sở | Bằng chứng bàn giao |
|---|---|---|
| 1 | **Truy vết frame trên board thật.** Kết hợp cách biểu diễn flowgraph của GIT07 và cách ghi kết quả theo profile của GIT02. Gắn cùng `frame_id` vào các sự kiện UART/TCP và số đếm BER. | Màn hình demo thấy đúng thiết bị, giao thức, chiều, số mẫu/byte và trạng thái. Đối chiếu timeline với log PC A/PC B. |
| 2 | **Giảm chi phí biến đổi bằng đường FFT/IFFT rút gọn và dùng chung core TX/RX.** Dựa trên B01/B02/B06, khóa thứ tự mẫu và scaling. | So full/reduced trên float, đối chiếu mẫu fixed-point/RTL và lưu báo cáo Quartus cùng cycles. |
| 3 | **Đối chứng bypass, CSI host và CSI tự ước lượng.** Dựa trên cách đánh giá detector của B07–B10 và GIT08, giữ cùng mẫu I/Q, seed và cấu hình kênh khi so sánh. | Bảng BER có mẫu số, số vòng, cycles, offset và bảng tap. Với cùng I/Q, R1/R2 tách rõ nguồn CSI. |
| 4 | **Định vị lỗi và độ trễ theo tầng.** Dựa trên GIT09/GIT10 và cách đo hệ thống của B03/B04, đo UART, TCP, PC B và FPGA riêng. | Ca CRC lỗi, sai ID, sai offset/thiếu chunk và reset. Log chỉ rõ nơi lỗi xảy ra, không đưa frame lỗi vào mẫu số BER hợp lệ. |

## 6. Specs và tiêu chí nghiệm thu

### 6.1. Phân vai và giao thức

| Đường truyền | Chiều và nội dung | Công việc của thiết bị |
|---|---|---|
| USB-Blaster/JTAG | PC A nạp bitstream `.sof` xuống DE2-115. | Quartus Programmer nạp logic trước phiên chạy. |
| USB–RS-232 qua DB9, UART 115200 8N1 | **PC A → FPGA:** lệnh, seed, chunk I/Q RX, CSI nếu R1. **FPGA → PC A:** status, chunk I/Q TX, kết quả và tap nếu được yêu cầu. | PC A mở COM, điều phối theo request/response. FPGA kiểm COBS, delimiter `0x00`, CRC32, số thứ tự và trạng thái frame. |
| TCP/LAN cổng 51020 theo plan | **PC A → PC B:** JSON cấu hình + I/Q TX. **PC B → PC A:** JSON kết quả + I/Q RX cùng `frame_id`. | PC B áp kênh số lên mẫu miền thời gian, lượng tử hóa và trả kết quả. PC A kiểm ID và kích thước trước khi ghi FPGA. |
| Bên trong DE2-115 | PRBS → QPSK → OTFS TX → RAM TX. RAM RX → đồng bộ/bỏ CP → OTFS RX → quyết định ký hiệu → bit và bộ đếm. | FPGA giữ bit tham chiếu theo frame. PC A đọc bộ đếm và tổng hợp BER. |

UART dùng `COBS(header || payload || crc32_le) || 0x00`. TCP dùng `meta_len:u32be || JSON UTF-8 || iq_bytes`. Mỗi mẫu I/Q có hai số signed 16 bit với 14 bit phần lẻ, little-endian, tổng 4 byte. FPGA xử lý một frame tại một thời điểm. [Plan, mục 2–3 và 6](../design/PLAN_OTFS_DE2_115.md)

### 6.2. Yêu cầu chức năng

| ID | Yêu cầu | Điều kiện nghiệm thu | Mức |
|---|---|---|---|
| F1 | TX/RX SISO QPSK, CP mỗi subsymbol trên một DE2-115. | P0: lưới delay × Doppler 16 × 8, CP 2 mẫu, 144 mẫu TX dữ liệu có CP và 256 bit/frame. Board thực hiện sinh và khôi phục bit. | Tối thiểu, G0–G4 |
| F2 | Điều phối frame và kênh qua PC A/PC B. | Demo thấy `START_TX → READ_TX → TCP request/result → BEGIN_RX/WRITE_RX/COMMIT_RX → START_RX → READ_RESULT`. Có identity và AWGN ở R0. | Tối thiểu, G4 |
| F3 | Kênh đa đường tĩnh và có Doppler, detector LMMSE-CG trên FPGA. | R1 nạp CSI host, chạy fixture SNR cao đã khóa, có đối chứng với bypass và reference. | Đầy đủ, G5 |
| F4 | FPGA tự đồng bộ và ước lượng tap từ training. | R2 dùng 4.096 mẫu training, tìm offset, ước lượng delay/Doppler/gain và đọc về bảng tap. Kịch bản chạy không cấp CSI thật cho FPGA. | Đầy đủ, G6 |
| F5 | Demo và xuất kết quả theo frame. | Trên PC A hiện đường đi, giao thức và payload, I/Q trước/sau kênh, số bit lỗi/tổng bit, trạng thái và thời gian. Xuất CSV/JSON theo phiên. | Tối thiểu cho flow R0, bổ sung R1/R2 khi đạt G5/G6 |
| F6 | Tăng kích thước lưới lên P2. | Lưới 128 × 32, CP 16 mẫu, 4.608 mẫu dữ liệu TX có CP, 8.192 bit/frame. Kiểm fit, timing và chạy board. | Mở rộng có điều kiện, G7 |

### 6.3. Yêu cầu phi chức năng

| ID | Chỉ tiêu | Mức đạt hoặc cách đo |
|---|---|---|
| N1 | Độ đúng thuật toán | Golden model float64 đầy đủ/rút gọn có RMS chuẩn hóa ≤ 10⁻¹⁰ trên vector có năng lượng. TX RTL P0 khớp từng mẫu reference fixed-point với cùng quy ước scale, rounding và thứ tự. |
| N2 | Độ đúng end-to-end | G4 chạy **10 frame identity P0 liên tiếp** theo đúng đường qua hai PC, **0 lỗi quan sát trên 2.560 bit**, không mất/lặp frame. G3 đo riêng loopback nội bộ với mục tiêu ≥ 10⁶ bit không lỗi quan sát và có ca bơm lỗi xác minh bộ đếm. |
| N3 | Độ tin cậy giao thức | Kiểm CRC sai, sai ID, thiếu/sai offset chunk và reset. FPGA chỉ bắt đầu RX khi đủ burst hợp lệ. Sau `ABORT` hoặc reset, frame hợp lệ tiếp theo phải hoàn thành. |
| N4 | Chất lượng thu và ước lượng | So BER R0/R1/R2 trên fixture áp dụng cho từng chế độ, giữ cùng I/Q khi đối chứng. G6 dùng offset 0, 8, 16 mẫu và các tap có delay khác nhau. Yêu cầu đúng offset/delay trên fixture sạch. Chốt dung sai Doppler/gain bằng reference fixed-point trước khi đo board. |
| N5 | Timing, tài nguyên và hiệu năng | Báo cáo Quartus post-fit với ràng buộc clock **50 MHz**, kiểm timing ở các đường được ràng buộc, ghi LE, RAM và DSP/bộ nhân. Ghi riêng chu kỳ TX/RX, UART mỗi chiều, TCP round-trip, thời gian PC B và tổng thời gian/frame. |
| N6 | Tái lập | Lưu profile, seed, SNR, tap, `frame_id`, phiên bản code/bitstream, trạng thái và bộ đếm. Công bố BER bằng tổng lỗi chia tổng bit hợp lệ. Đếm riêng frame lỗi transport hoặc sync/CSI/CG. Nếu không có bit hợp lệ, hiển thị **Không có dữ liệu** cho BER. |
| N7 | Dễ hiểu khi trình bày | Từ màn hình demo, người xem xác định được ai sinh bit, ai mô phỏng kênh, ai khôi phục bit, đường JTAG và hai đường dữ liệu. Một frame có thể đối chiếu từ màn hình tới CSV/JSON bằng ID. |

**Giới hạn đo:** 115200 baud với 8N1 cho tối đa 11.520 byte/s trước overhead. P2 bật training cần chuyển qua UART 69.760 byte I/Q hai chiều, tương đương **tối thiểu khoảng 6,06 s/frame** chỉ cho payload. **2 MS/s** là tốc độ mẫu của mô hình kênh. Vì vậy lấy P0 làm ca demo chính và lấy số chu kỳ FPGA trực tiếp từ bộ đếm trên board. [Plan, mục 1 và 7](../design/PLAN_OTFS_DE2_115.md)

### 6.4. Non-specs — ngoài phạm vi cam kết

- Phát RF qua anten, USRP, đo phổ/công suất RF, tích hợp mạng di động hoặc chứng nhận tuân thủ chuẩn 6G.
- Streaming liên tục 2 MS/s qua UART, nhiều frame đồng thời, giao tiếp Ethernet trực tiếp vào FPGA hoặc xây MAC/PHY riêng.
- MIMO, đa người dùng, 16/64-QAM, FEC/LDPC, điều chế thích nghi, pilot nhúng trên lưới DD, CFO riêng, delay phân số hoặc nhiều tap có cùng delay trong estimator hiện tại.
- Chứng minh OTFS luôn vượt OFDM, cam kết một BER chung cho mọi SNR hoặc đạt số throughput/công suất của bài báo. Đối chứng chính của đề tài là **bypass ↔ R1 ↔ R2** trên cùng ca phù hợp.
- Bắt buộc P2 phải fit hoặc chạy thật để chấp nhận P0. Kết quả G7 ghi rõ giới hạn tài nguyên, timing hoặc tiến độ nếu gặp.

## 7. Kế hoạch thực hiện từng tuần và phân công

**Giả định lập lịch:** 8 tuần kể từ tuần họp chốt đề tài, 4 thành viên. Các mã TV1–TV4 là ô điền tên/MSSV. Kế hoạch kiểm theo đầu ra mỗi tuần, nên có thể đổi ngày bắt đầu khi thầy xác nhận lịch.

| Người | Phụ trách chính | Đầu ra cá nhân |
|---|---|---|
| TV1 · [Tên/MSSV] | Board, Quartus, UART RTL và OTFS TX | Bitstream, QSF/SDC, test TX, số liệu fit/timing. |
| TV2 · [Tên/MSSV] | Golden model float/fixed và kênh PC B | Python model, vector theo stage, server và ca kênh tái lập. |
| TV3 · [Tên/MSSV] | RTL RX, bộ đếm BER, detector và estimator | Testbench RX, log loopback, kết quả R1/R2 và bảng tap. |
| TV4 · [Tên/MSSV] | PC A, tích hợp, demo và điều phối báo cáo | Bridge UART/TCP, log theo frame, giao diện demo, hướng dẫn trình bày và bản nộp. |

| Tuần / mốc | TV1 | TV2 | TV3 | TV4 | Đầu ra để kiểm |
|---|---|---|---|---|---|
| **1 · Survey + G0** | Xác nhận part, cáp và clock, tạo QSF/SDC, nạp LED, làm UART echo. | Kiểm 10 nguồn bài báo, chốt P0 và viết TCP echo PC B. | Rà 10 repo, chốt quy ước I/Q và chuẩn bị test UART/HELLO. | Tổng hợp 10 sản phẩm, chạy TCP echo PC A, chuẩn bị/nộp báo cáo theo lịch đã xác nhận. | Báo cáo survey, sơ đồ dây, log LED/echo/HELLO và TCP round-trip. |
| **2 · G1** | Thiết kế lịch TX, PRBS/QPSK và RAM theo profile. | Viết golden TX/RX đầy đủ và rút gọn, identity/AWGN, sinh vector P0 và kiểm P2 float. | Viết scoreboard, kiểm trục, impulse, tone, random và dữ liệu không vuông. | Khóa hợp đồng UART/TCP, fixture packet, log theo frame. | P0 identity khôi phục bit, full/reduced đạt N1, có manifest và vector dùng chung. |
| **3 · G2** | RTL FFT/IFFT, mapper, TX, chèn CP. | Reference fixed cho TX, khóa word length, scale và rounding. | Test TX từng mẫu, stall/reset và bộ nhớ tham chiếu BER. | Driver COM, COBS/CRC32, chunk và truy vấn status. | TX P0 bit-exact theo từng mẫu với reference fixed và báo cáo tổng hợp đầu tiên. |
| **4 · G3** | Tích hợp core dùng chung, nạp bitstream P0. | Sinh vector RX identity, zero pad và ca bơm lỗi bit. | Bỏ CP, FFT, slicer, kiểm bit và self-test nội bộ. | Đọc bộ đếm, ghi cycles, chuẩn bị màn hình và log. | Đạt loopback nội bộ, kiểm ca lỗi và ghi số bit tổng. |
| **5 · G4** | Ghép UART packet endpoint, RAM và FSM. | Chạy server PC B, kiểm identity/AWGN trên đúng I/Q nhận. | Test lỗi CRC, ID, chunk, reset và khôi phục. | Ghép hai PC, chạy 10 frame P0, trình diễn flow R0 và xuất log. | **Demo tối thiểu chạy board thật**, đạt N2 và N3 cho G4. |
| **6 · G5** | Ghép đường dữ liệu toán tử kênh và theo dõi RAM/timing. | Kiểm adjoint, so dense–CG P0, khóa các fixture và mẫu fixed. | RTL LMMSE-CG, chạy R1 cho đa đường tĩnh/Doppler. | Thêm so sánh bypass/R1 theo cùng dữ liệu, hiện số vòng và cycles. | R1 đối chiếu với reference, có bảng BER và chi phí trên các ca khóa. |
| **7 · G6** | Ghép training TX, kiểm RAM và timing khi tích hợp. | Sinh các ca offset 0/8/16 và tap đúng, khóa dung sai Doppler/gain. | Ghép đồng bộ, estimator, R2 và đọc bảng tap. | Ghi nguồn CSI, thử demo R2 và so sánh bảng tap. | Chạy R2 trên P0, có bằng chứng đúng offset/delay và so tap trong dung sai đã khóa. |
| **8 · G7 + bàn giao** | Thử Quartus P2, lưu báo cáo fit/timing và tài nguyên. | Chạy sweep Python và chọn các điểm tiêu biểu đối chiếu board. | Chạy regression P0, thử P2 trên board nếu đủ điều kiện. | Chạy thử kịch bản trình bày, lưu hướng dẫn, log và tổng hợp báo cáo. | Source, bitstream, báo cáo post-fit, CSV/JSON, hướng dẫn chạy, bảng kết quả theo mốc. |

**Phụ thuộc để xếp việc:** G0 và G1 có thể làm song song. G2 dùng vector đã khóa ở G1. G3 dùng TX và reference fixed của G2. G4 cần loopback nội bộ và hai link đã kiểm. G5 kiểm solver với CSI host trước khi G6 thêm estimator. Mỗi tuần người phụ trách lưu lệnh chạy, cấu hình, log pass/fail và vấn đề đang vướng. Nếu chưa đạt G4, ưu tiên sửa để có demo P0 qua hai PC trước khi mở P2.

## 8. Nộp báo cáo, họp với thầy và kịch bản demo

**Mốc theo thông báo lớp:** “TN Turn in báo cáo và họp lại với thầy buổi học thứ 3 tuần sau 2/11.” Giữ nguyên mốc để đối chiếu trên lớp/Turn in. Thông báo chưa ghi năm hoặc giờ nộp. Nếu hiểu là **02/11/2026**, mốc này đã qua tại thời điểm tổng hợp **16/11/2026**. TV4 là người phụ trách kiểm tra lịch và thực hiện nộp theo kế hoạch nhóm.

| Thời điểm | Người thực hiện | Nội dung |
|---|---|---|
| Trước khi nộp | TV1 và TV3 | Kiểm lại pin/cáp, vai trò FPGA, R0/R1/R2 và ngưỡng nghiệm thu. |
| Trước khi nộp | TV2 | Kiểm đủ 30 nguồn, điều kiện số đo và sự khác nhau giữa kết quả mô phỏng, thông số hãng và tiêu chí nhóm. |
| Hạn Turn in đã xác nhận | TV4 | Điền tên/MSSV, định dạng theo yêu cầu môn học, nộp báo cáo và lưu trạng thái nộp. |
| Buổi học thứ 3 theo lịch đã xác nhận | Cả nhóm, TV4 ghi biên bản | Trình bày lý do chọn hướng băng gốc, ba kết nối, mốc P0, mục tiêu G5/G6 và điều kiện mở P2. Xin thầy chốt mức bắt buộc và lịch tuần. |

**Kịch bản demo cuối kỳ**

1. Chỉ dây USB-Blaster/JTAG, dây USB–RS-232/DB9 và LAN giữa hai PC. PC A đọc `HELLO` để hiện profile board.
2. Chạy P0 identity. Theo dõi cùng một `frame_id` từ FPGA TX đến PC B rồi quay về FPGA RX. Hiện số mẫu theo chiều, dữ liệu trước/sau kênh và kết quả kỳ vọng **0/256** đối với frame đạt.
3. Khi G5 đạt, chạy một ca đa đường có Doppler đã kiểm trước và đối chứng bypass/R1 bằng cùng I/Q. Khi G6 đạt, minh họa thêm R2 với offset và bảng tap FPGA tự ước lượng so với cấu hình PC B.
4. Chỉ rõ kết quả quan sát: log lỗi bit, số bit hợp lệ, trạng thái frame, cycles FPGA và thời gian chuyển dữ liệu. Nếu dùng replay để minh họa một nhánh chưa trình diễn trực tiếp, ghi rõ nguồn của log trên màn hình.

**Trạng thái tại lúc lập báo cáo:** phân vai TV1–TV4 và lịch 8 tuần là đề xuất. Các repo chưa được nhóm chạy lại trong lần khảo sát này. Kết quả BER, timing và tài nguyên của đề tài cần log kiểm chứng ở từng mốc.
