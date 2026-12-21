# Brief làm slide bảo vệ — Thiết kế và triển khai hệ thống thu phát OTFS trên FPGA DE2-115

## 1. Yêu cầu giao cho người làm slide hoặc AI

Hãy tạo một bài thuyết trình PowerPoint bằng tiếng Việt, tỷ lệ 16:9, dành cho giảng viên môn thiết kế FPGA. Dùng thuật ngữ tiếng Anh quen thuộc trên sơ đồ, giải thích chữ viết tắt ở lần xuất hiện đầu tiên. Giả định nhóm có 20–25 phút, chưa tính hỏi đáp. Làm 34 slide chính theo kịch bản dưới đây và phụ lục tra cứu nhanh. Nếu thời lượng ngắn hơn, gộp các slide 4–5, 7–8, 9–11 và chuyển slide 33 sang phụ lục. Giữ thời gian cho kiến trúc, kiểm chứng và demo.

**Bàn giao** bản PPTX sửa được, bản PDF dự phòng và ghi chú thuyết trình trong từng slide. Ghi chú gồm người nói, 2–3 câu diễn giải, câu chuyển ý và nguồn minh chứng. Trong bản nháp, đánh dấu dữ liệu thiếu bằng [CẦN NHÓM CUNG CẤP: tên dữ liệu]. Trước khi xuất bản bảo vệ, bỏ biểu đồ thiếu dữ liệu hoặc chuyển nội dung đó thành kế hoạch kiểm chứng. Không tự tạo waveform, số đo, ảnh board hoặc kết quả PASS.

**Nếu chỉ nhận file này**, có thể dựng bố cục, sơ đồ và nội dung lý thuyết ngay. Các đường dẫn tương đối bên dưới trỏ vào repository của nhóm. Khi không có quyền truy cập, dùng các nguồn công khai ở mục 5 và gửi nhóm danh sách tài liệu còn thiếu ở mục 6.

### Ba câu hỏi xuyên suốt

1. Nhóm giảm khối lượng tính toán và chia sẻ phần cứng OTFS trên Cyclone IV E như thế nào?
2. Với cùng tín hiệu thu, BER và chi phí xử lý thay đổi bao nhiêu khi FPGA tự ước lượng kênh thay cho CSI do PC cung cấp?
3. Khi số symbol mỗi frame tăng 32 lần, thiết kế cần bao nhiêu RAM, bộ nhân và chu kỳ?

### Quy ước hình và số liệu

- Mỗi slide có một thông điệp. Ưu tiên hình lớn, tối đa 3–4 ý ngắn. Tiêu đề 30–36 pt, thân bài 20–24 pt. Vẽ lại sơ đồ bằng khối và mũi tên sửa được. Ghi tên tín hiệu, chiều dữ liệu và đơn vị.
- Xanh dương cho TX, xanh lá cho RX, cam cho PC/kênh, tím cho phần cứng dùng chung, xám cho điều khiển. Dùng nhãn chữ để vẫn đọc được khi in đen trắng.
- Mỗi số liệu gắn nhãn **Mục tiêu / Python / Mô phỏng RTL / Quartus post-fit / Đo trên board**. Ghi profile, điều kiện thử và nguồn ở chân trang. Kết quả của bài báo phải ghi rõ tác giả và nền tảng.
- Mục tiêu 50 MHz là clock FPGA. Tần số lấy mẫu mô hình là 2 MHz. UART chạy 115200 baud, 8N1. Không dùng ba đại lượng này thay thế nhau.
- Dùng một PC và một DE2-115 xuyên suốt. Một số đoạn khảo sát cũ còn ghi PC A/B hoặc TCP, hãy theo setup hiện tại bên dưới.

### Phân vai dự kiến

Xác nhận tên, MSSV và đóng góp thực tế trước khi khóa slide. Ai viết module nào, người đó trình bày kiến trúc, testbench và giải thích code tương ứng.

| Người | Phụ trách | Phần nói đề xuất |
|---|---|---|
| Huy | Lý thuyết OTFS, và các chủ đề liên quan|
| Khôi | Demo, testbench,.. |
| Tùng | Phụ trách phần Sơ đồ hệ thống, kiến trúc các khối RTL |

## 2. Kịch bản 34 slide

### Chương I · Mở đầu — khoảng 1 phút

**01 · Thiết kế và triển khai hệ thống thu phát OTFS trên FPGA DE2-115**  
Dùng ảnh board thật, tên môn học, giảng viên, nhóm và ngày bảo vệ. Câu mở đầu gợi ý “FPGA có thể tự khôi phục dữ liệu tốt đến đâu khi PC chỉ trả về mẫu tín hiệu đã đi qua kênh đa đường?”

**02 · Mục lục**  
Dùng sơ đồ ngang gồm Bài toán → Khảo sát → Mục tiêu → Kiến trúc → Kiểm chứng và demo → Kết luận. Nhấn câu hỏi về nguồn thông tin kênh để dẫn vào R1/R2.

**03 · Ai thực hiện phần nào?**  
Dùng bảng phân vai trên, thêm MSSV và một sản phẩm kiểm chứng cho mỗi người. Ghi người phụ trách ở chân từng slide kỹ thuật.

### Chương II · Bài toán truyền thông — khoảng 3 phút

**04 · Chuyển động và phản xạ làm tín hiệu thu thay đổi ra sao?**  
Minh họa xe đang chạy, trạm phát và vật phản xạ. Đánh dấu đường trực tiếp, đường vòng và hướng vận tốc. Giải thích độ trải trễ và độ trải Doppler. Đây là bối cảnh ứng dụng, hệ thống demo chỉ mô phỏng kênh số.

**05 · Từ đơn sóng mang đến OFDM và OTFS**  
Ba hình cùng kích thước. Hình 1 là chuỗi symbol theo thời gian của hệ đơn sóng mang. Hình 2 là lưới thời gian–tần số của OFDM. Hình 3 là lưới trễ–Doppler của OTFS. Dùng cùng bốn màu symbol để minh họa vị trí ánh xạ. Nêu OTFS của nhóm xây dựng trên CP-OFDM, xung chữ nhật, CP cho mỗi subsymbol.

**06 · Một đường truyền được mô tả bằng ba tham số**  
Vẽ ba đường từ TX đến RX. Mỗi đường p có độ trễ dₚ theo mẫu, Doppler fₚ theo Hz và hệ số khuếch đại phức hₚ gồm biên độ và pha. Mô hình thu rời rạc trước khi đặt burst vào cửa sổ RX:

$$
y[n] = \sum_{p=0}^{P-1} h_p e^{j2\pi f_p n/F_s} x[n-d_p] + w[n].
$$

x là mẫu phát, y là mẫu thu, w là nhiễu cộng, Fₛ = 2 MHz. SNR và offset đầu burst là cấu hình riêng. Dùng lại ca **doppler_three_tap** ở slide 21, 28 và 30.

| Đường | dₚ (mẫu) | fₚ (Hz) | hₚ |
|---|---:|---:|---|
| 1 | 0 | 0 | 0,85 |
| 2 | 1 | +500 | 0,30 − 0,10j |
| 3 | 2 | −1.000 | 0,18 + 0,12j |

**07 · Khi nào OFDM chịu giao thoa giữa các sóng mang?**  
Vẽ hai phổ cùng tỷ lệ. Bên trái đánh dấu các điểm lấy mẫu trực giao, bên phải minh họa năng lượng rò sang sóng mang lân cận khi kênh biến đổi trong symbol. Nêu ICI là hệ quả của suy giảm trực giao. Tránh giải thích bằng khoảng cách giữa các điểm dữ liệu.

**08 · Ba đỉnh trên hình Delay–Doppler biểu diễn điều gì?**  
Đặt cạnh nhau hai biểu diễn của **cùng đáp ứng kênh**. Bên trái là độ lớn đáp ứng theo thời gian–tần số. Bên phải là ba cọc lý tưởng tại (dₚ, fₚ), chiều cao |hₚ|. Ghi rõ đây là hình tham số kênh lý tưởng. Lưới dữ liệu P0 vẫn chứa 128 symbol QPSK. Độ phân giải Doppler P0 khoảng 13,9 kHz, nên +500 và −1.000 Hz lệch bin. Khi biểu diễn trên lưới hữu hạn, năng lượng có thể lan ra nhiều ô. Không vẽ ba ô sáng rồi chú thích là kết quả đo P0.

### Chương III · Khảo sát và lựa chọn thiết kế — khoảng 2,5 phút

**09 · Vì sao chọn DE2-115?**  
So sánh ba nền tảng thương mại TM01–03 ở mục 5. Mỗi dòng có hình sản phẩm, khả năng nổi bật, hạn chế và hệ quả đối với thiết kế. DE2-115 có sẵn JTAG/RS-232, UART giới hạn tốc độ demo. Arty A7 dùng hệ công cụ khác. ZCU111 có RFSoC tích hợp ADC/DAC nhưng khác nền tảng và phạm vi triển khai.

**10 · Bài báo nào định hướng kiến trúc và phép đo?**  
B01 làm hình trung tâm, chỉ ra cách tác giả chia TX/RX và đối chiếu VHDL với MATLAB. B02 gợi ý so sánh bộ nhân phức với CORDIC. B08 gợi ý đối chứng CSI thật và ước lượng, trong khi nhóm dùng training riêng. So sánh cùng phạm vi chức năng, ghi rõ khác biệt giữa FPGA. Không quy đổi trực tiếp LUT sang LE.

**11 · Nhóm học gì từ các mã nguồn mở?**  
Chọn GIT01 để kiểm tra cách ánh xạ lưới và CP, GIT02 để thiết kế báo cáo theo ca chạy, GIT08 để tham khảo so sánh nghiệm solver. Ghi hạn chế tương ứng về quy ước trục/scaling, sự phụ thuộc toolbox và khác biệt về prefix. Nêu rõ phần tham khảo, phần tái sử dụng nếu có và phần nhóm tự viết.

**12 · Mỗi quyết định kiến trúc cần bằng chứng nào?**  
Dùng bảng dưới. Phân biệt kỹ thuật kế thừa với phần nhóm triển khai và tối ưu. Chỉ ghi phần trăm cải thiện khi có hai phép đo tương đương.

| Quyết định | Lợi ích cần kiểm tra | Bằng chứng |
|---|---|---|
| Rút gọn biến đổi | Giảm số phép biến đổi | Sơ đồ phép toán, NRMSE và cycles nếu có |
| Chia sẻ FFT/IFFT | Giảm số khối tính toán, có thể tăng thời gian chờ | Lịch sử dụng, báo cáo fit hai phiên bản nếu có |
| Fixed-point | Cân bằng độ chính xác với tài nguyên | Sai số, clipping, BER, RAM và bộ nhân |
| FPGA tự ước lượng CSI | Bỏ phụ thuộc vào bảng tap thật từ PC | Log không có SET_CSI, sai số tap, BER và cycles |

### Chương IV · Specifications — khoảng 1,5 phút

**13 · Hệ thống phải thực hiện những gì?**  
Nêu chuỗi chức năng sinh bit → phát → mô phỏng kênh → thu → đếm lỗi → xuất log. Đặt bảng cấu hình bên cạnh. M là số ô delay, N là số ô Doppler.

| Thông số | P0 cơ sở | P2 mở rộng có điều kiện |
|---|---:|---:|
| Điều chế | QPSK | QPSK |
| M × N | 16 × 8 | 128 × 32 |
| CP mỗi subsymbol | 2 mẫu | 16 mẫu |
| Bit dữ liệu/frame | 256 | 8.192 |
| Mẫu TX dữ liệu gồm CP | 144 | 4.608 |
| Training khi bật | 4.096 mẫu | 4.096 mẫu |
| Độ phân giải Doppler | ≈ 13,9 kHz | ≈ 434 Hz |

**14 · Tiêu chí nghiệm thu và phương pháp đo**  
Chọn bốn dòng trọng tâm trên slide. Đưa bảng đầy đủ vào phụ lục và dùng lại ở slide 34 với cột kết quả thực tế.

| Hạng mục | Tiêu chí | Bằng chứng cần lấy |
|---|---|---|
| Float64 | RMS sai số chuẩn hóa full/reduced ≤ 10⁻¹⁰ trên vector có năng lượng | Python |
| TX P0 | Khớp từng mẫu với reference fixed-point | RTL và vector |
| Loopback G3 | ≥ 10⁶ bit, không quan sát lỗi, có test bơm lỗi riêng | Self-test và log |
| Một COM G4 | 10 frame P0 identity liên tiếp, 0 lỗi/2.560 bit, không thiếu hoặc trùng ID | Log board |
| Giao thức | Chặn CRC, ID, chunk sai, xử lý gói dở, timeout và phục hồi | Test âm và frame hợp lệ kế tiếp |
| R2 | Offset 0/8/16 và delay đúng trên ca sạch, Doppler/gain theo dung sai đã chốt | Bảng tap và reference fixed |
| Timing và tài nguyên | Fit, đạt 50 MHz, báo LE, RAM, bộ nhân và slack | Quartus post-fit |
| Công suất | Báo phương pháp và điều kiện nếu có dữ liệu | Ước tính Power Analyzer hoặc phép đo riêng |

### Chương V · Kiến trúc phần cứng — khoảng 8 phút

**15 · Setup thực nghiệm gồm một PC và một DE2-115**  
Vẽ hai thiết bị, ba mũi tên và nhãn riêng. PC → USB-Blaster/JTAG → FPGA để nạp .sof. FPGA → PC qua UART để trả TX I/Q, trạng thái và bộ đếm. PC → FPGA trên cùng COM để gửi lệnh và RX I/Q. Ghi USB–RS-232, 115200 8N1. Mô hình kênh nằm trong PC. Dùng ảnh chụp dây thật nếu có. [Sơ đồ setup](../../figures/system_topology/01_system_topology.md).

**16 · Ai điều khiển một frame trên FPGA?**  
Phóng to board thành UART RX/TX ↔ FIFO và packet endpoint ↔ frame_ctrl ↔ otfs_core. Phân biệt bus dữ liệu I/Q với tín hiệu điều khiển. Chỉ rõ clock, reset, điều kiện bắt đầu RX và cách xử lý gói lỗi. Chọn một đoạn FSM minh họa từ [frame_ctrl](../../figures/board_and_frame_control/02_frame_ctrl_fsm.md).

**17 · Vì sao TX chỉ cần IFFT theo Doppler?**  
Vẽ đầy đủ ISFFT gồm IFFT theo Doppler và FFT theo delay, tiếp theo là OFDM IFFT theo chiều sóng mang. Đánh dấu cặp FFT/IFFT cùng kích thước triệt tiêu khi trục và chuẩn hóa tương thích. Giữ IFFT theo Doppler, serialize và chèn CP. Trình bày đối chiếu float64 bằng impulse, tone và dữ liệu ngẫu nhiên trên lưới không vuông. [Sơ đồ full và reduced](../../figures/tx_datapath/02_full_vs_reduced_tx.md).

**18 · Theo dấu 256 bit từ PRBS đến TX I/Q**  
PRBS32 → QPSK mapper → grid RAM → otfs_tx dùng IFFT → serialize và cp_insert → TX RAM. Đánh dấu 256 bit → 128 symbol → lưới 16 × 8 → 128 mẫu phức → 144 mẫu có CP. Khi bật training, đặt 4.096 mẫu training **trước** phần dữ liệu. Chỉ một mẫu trên lưới và lần theo địa chỉ tới TX RAM. [TX](../../figures/tx_datapath/01_tx_pipeline.md) · [Cấu trúc burst](../../figures/system_topology/02_tx_burst_structure.md).

**19 · Một FFT core phục vụ cả TX và RX như thế nào?**  
Vẽ một butterfly từ RTL thật, twiddle, RAM, đường nhân phức và FSM theo stage. Bên dưới là lịch TX dùng IFFT, core rảnh, RX dùng FFT. Đánh dấu thời điểm đổi quyền sử dụng và số chu kỳ từ waveform. Nếu chưa có bản hai core để tổng hợp đối chứng, chỉ kết luận về cơ chế dùng chung. Nguồn tra cứu là [RTL common](../../rtl/common/) và [test FFT](../../tb/tb_fft_row_core.v).

**20 · Tổ chức RAM và kiểm soát sai số fixed-point**  
Nửa trái minh họa chỉ số lưới, địa chỉ tuyến tính, thứ tự serialize và vùng CP. Nửa phải theo một phép toán từ đầu vào signed đến tích, cộng, dịch, làm tròn và giới hạn biên. Ghi chính xác số bit từng điểm theo RTL. Grid RAM trong spec dùng iq24, 48 bit mỗi từ phức. Phân biệt dữ liệu nội bộ và dữ liệu truyền UART. [Độ rộng](../../figures/data_formats_and_memory/01_data_width_and_precision_flow.md) · [Địa chỉ](../../figures/data_formats_and_memory/03_grid_indexing_ifft_and_cp.md).

**21 · PC biến TX I/Q thành RX I/Q như thế nào?**  
Dùng sequence diagram theo thời gian. PC yêu cầu TX, đọc từng chunk bằng READ_TX, ghép đúng thứ tự, áp dụng ba bộ (d, f, h) ở slide 6, cộng nhiễu nếu bật, đặt burst vào cửa sổ RX dài hơn 32 mẫu, trả I/Q cùng frame_id và đọc kết quả. Minh họa một cặp mẫu I/Q trước/sau kênh từ log. Chỉ ra COBS, CRC32 và kiểm tra offset chunk. Phân biệt tham số PC dùng để tạo kênh với bảng CSI chỉ nạp cho R1. [Chuỗi lệnh](../../figures/uart_transport/03_frame_command_sequence.md) · [Gói tin](../../figures/uart_transport/02_packet_anatomy_and_validation.md).

**22 · Bộ thu khôi phục bit theo thứ tự nào?**  
Vẽ đúng thứ tự theo spec mục 8.5. RX RAM → xác định vị trí dữ liệu → cp_remove và reshape → grid RAM miền delay–time → cg_solver ở R1/R2 hoặc bypass ở R0 → otfs_rx FFT theo Doppler → QPSK demapper → BER counter. Vẽ nhánh training → frame_sync và channel_estimator → tap RAM → solver. Đưa ref_bit_ram vào bộ đếm. **Detector chạy trước FFT thu.** [Sơ đồ RX](../../figures/rx_datapath/01_rx_pipeline.md).

**23 · R0, R1, R2 khác nhau ở đâu?**  
Dùng lại sơ đồ 22, chỉ đổi màu nhánh đang hoạt động. [Ba chế độ](../../figures/system_topology/03_receiver_progression.md).

| Chế độ | Nguồn thông tin kênh (CSI) | Phát hiện | Câu hỏi kiểm chứng |
|---|---|---|---|
| R0 | Không dùng | Bypass | Đường TX/RX cơ bản đúng chưa? |
| R1 | PC gửi tap thật qua SET_CSI | LMMSE-CG | Detector làm việc ra sao khi biết kênh? |
| R2 | FPGA tự đồng bộ và ước lượng từ 4.096 mẫu training | LMMSE-CG | Tự ước lượng làm thay đổi kết quả bao nhiêu? |

**24 · Từ training đến nghiệm LMMSE-CG**  
Chia hai cột. Cột trái là đồng bộ, ước lượng delay/Doppler/gain và lưu tap. Cột phải là giải hệ (HᴴH + λI)z = Hᴴy bằng Conjugate Gradient trên miền delay–time. H là toán tử kênh, λ là hệ số điều chuẩn, z là nghiệm trước FFT thu. Vẽ chan_apply, chan_adjoint, cg_solver và các phép toán vector. Ghi số vòng và cycles nếu đo được. Đưa đồ thị FSM, trường hợp CG_FAIL và phép chia fixed-point sang phụ lục.

### Chương VI · Verification — khoảng 2,5 phút

**25 · Từ mô hình chuẩn đến board thật**  
Python float full/reduced → fixed-point → golden vector → RTL từng khối → simulation top → board. Bên dưới mỗi tầng ghi lỗi cần phát hiện. Ví dụ sai thứ tự trục, sai rounding, lệch một mẫu sau CP, lỗi bắt tay hoặc mất chunk. Nêu cách tái lập bằng seed, profile, SNR, frame_id và phiên bản bitstream.

**26 · Testbench từng module kiểm tra gì?**  
Chọn hai waveform, ví dụ FFT khớp từng mẫu và BER khi bơm một lỗi. Khoanh cạnh clock, tín hiệu valid/ready, expected và actual. Ghi điều kiện PASS, số mẫu và kết quả thực từ log. Bảng sau dùng cho phụ lục. Tên file trong [tb/](../../tb/) là điểm bắt đầu, cần kiểm tra nội dung trước khi xác nhận độ phủ.

| Khối | Testbench | Ca cần minh họa |
|---|---|---|
| PRBS, QPSK | tb_prbs32.v, tb_qpsk_mapper.v | Seed và bốn tổ hợp bit |
| FFT và CP | tb_fft_row_core.v, tb_cp_insert.v, tb_cp_remove.v | Vector, scaling, thứ tự mẫu |
| TX, core | tb_otfs_tx.v, tb_otfs_core.v | TX P0, stall, reset |
| RX, BER | tb_qpsk_demapper.v, tb_ber_counter.v | Không lỗi và bơm một lỗi |
| UART và packet | tb_uart_tx.v, tb_uart_rx.v, tb_packet_endpoint.v | Byte và gói sai |
| Detector | tb_cg_solver.v, tb_vectors_cg.v | Nghiệm so với fixed reference |
| Đồng bộ và CSI | tb_frame_sync.v, tb_channel_estimator.v | Offset, tap và training hỏng |

**27 · Top-level có phục hồi sau lỗi không?**  
Dùng tb_top_selftest.v, tb_top_g4.v và tb_host_uart.v theo phạm vi thực tế. Lập bảng ca thử → kỳ vọng → quan sát → trạng thái. Có identity, lỗi CRC, sai frame ID, thiếu hoặc sai offset chunk, đọc gói từng phần, timeout, reset và ABORT. Minh họa một lần từ chối gói sai rồi nhận thành công frame kế tiếp. Tách cột test Python, RTL và board.

### Chương VII · Demo và kết quả — khoảng 5 phút

**28 · Demo trực tiếp một vòng FPGA → PC → FPGA**  
Giữ slide này như bảng chỉ dẫn. Phóng to ứng dụng khi chạy. Theo [hướng dẫn lab](../guide/12_demo_de2_115.md), chuẩn bị video và log dự phòng. Chỉ diễn trực tiếp các ca đã chạy thử ổn định.

| Lượt | Thao tác | Chỉ cho người xem |
|---|---|---|
| 1 | P0 identity R0, 10 frame | ID liên tiếp, tổng lỗi/tổng bit và trạng thái COM |
| 2 | AWGN 20 dB rồi 0 dB, giữ dữ liệu phát | Mẫu I/Q thay đổi và bộ đếm lỗi |
| 3 | Ba đường ở slide 6, không thêm nhiễu, offset 8 | R0 so với R1, giữ đầu vào tương ứng |
| 4 | Phát lại cùng RX I/Q có training cho R1 và R2 | Log lệnh, sync_offset, bảng tap và BER |

**29 · BER thay đổi theo SNR như thế nào?**  
Trục ngang SNR (dB), trục dọc BER theo thang log. So các mode trên đầu vào ghép cặp, tách profile và loại kênh. BER = tổng bit sai / tổng bit hợp lệ. Ghi lỗi/tổng bit tại mỗi điểm. Với 0 lỗi ghi 0/N trong bảng hoặc chú thích riêng, không đặt 0 lên trục log. Không có bit hợp lệ thì ghi “Không có dữ liệu”. Thống kê riêng lỗi transport, sync, CSI và CG. Nếu chỉ có vài ca, dùng bảng thay đồ thị.

**30 · R2 lệch bao nhiêu so với R1?**  
Giữ cùng mẫu RX có training, seed, SNR, tap, offset và cấu hình CG. Xác minh R2 không nhận SET_CSI. Ghép tap theo delay trên fixture có delay khác nhau. Bảng 1 gồm tap thật, tap ước lượng, |Δdelay| theo mẫu, |ΔDoppler| theo Hz và |ĥ − h|. Bảng 2 gồm BER R1, BER R2, ΔBER = BER R2 − BER R1, cycles và sai lệch offset. Dùng thêm các ca offset 0 và 16. Sai đồng bộ cũng có thể làm BER thay đổi, cần nêu nếu xảy ra.

**31 · Tài nguyên, timing và thời gian một frame**  
Biểu đồ thanh cho LE, RAM và bộ nhân theo phần trăm khả dụng. Ghi tên build, clock mục tiêu, worst slack và nguồn Fitter/TimeQuest. Tách công suất ước tính khỏi số đo vật lý. Dùng thanh thời gian riêng cho TX FPGA, UART đi, PC xử lý kênh, UART về, RX FPGA và phần chi phí điều khiển nếu có. Quy đổi cycles theo clock thực tế. Chỉ kết luận nút thắt sau khi có số đo.

**32 · P0 → P2 khi số symbol tăng 32 lần**  
So 128 với 4.096 symbol. Bảng gồm RAM, LE, bộ nhân, slack, cycles/frame, cycles/bit và BER kèm mẫu số. Nêu cùng điều kiện đo và điểm khác nhau về CP, thời gian frame và độ phân giải Doppler. P2 là mở rộng G7. Chỉ công bố chạy được trên board khi có fit, timing và log board tương ứng.

**33 · OFDM và OTFS trong cùng điều kiện kênh — đối chứng bổ sung**  
Nếu đã có dữ liệu, dùng BER theo SNR ở Doppler cố định hoặc BER theo Doppler ở SNR cố định. Kiểm soát điều chế, băng thông, số bit, năng lượng, kênh, CSI, equalizer và overhead CP/training. Nêu rõ đối chứng bằng phần mềm hay FPGA. Nếu OFDM còn thiết kế, chuyển slide sang phụ lục với nhãn “Kế hoạch thí nghiệm”. Giữ R0/R1/R2 là đối chứng chính.

### Chương VIII · Kết luận — khoảng 1 phút

**34 · Hệ thống đã đáp ứng những mục tiêu nào?**  
Quay lại slide 14, thêm số đo, trạng thái đạt/chưa đạt/chưa đo và nguồn. Chọn tối đa ba con số có minh chứng để trả lời ba câu hỏi mở đầu. Nêu một giới hạn và một hướng cải tiến cụ thể. Nếu thiếu kết quả P2, ghi rõ mốc xa nhất đã xác nhận. Kết thúc bằng ảnh board và lời mời đặt câu hỏi.

## 3. Phụ lục chuẩn bị vấn đáp

- **A1–A6 · Khảo sát đầy đủ.** Chia 10 sản phẩm, 10 bài báo và 10 GitHub thành sáu bảng, mỗi bảng năm dòng. Mỗi dòng có nguồn, ưu điểm, hạn chế và quyết định của nhóm. Lấy đúng dữ liệu trong báo cáo survey mục 2–4.
- **A7–A9 · Kiến trúc.** Sơ đồ FSM và port top, bảng định dạng fixed-point, ví dụ địa chỉ RAM và phép butterfly. Gắn tên file, module và số dòng theo phiên bản bàn giao.
- **A10–A13 · Verification.** Một trang cho mỗi người, gồm lệnh chạy đã thử, input, expected, waveform/log, một thay đổi nhỏ và cách chạy lại. Mỗi thành viên chuẩn bị laptop cá nhân có mã nguồn, simulator, vector và bài giảng mở được offline.
- **A14–A15 · Bằng chứng.** Ảnh Quartus, log có frame_id truy được tới CSV/JSON, bảng tap, điều kiện đo và phiên bản build.
- **A16 · Kiến thức môn học.** Hoàn thiện bảng dưới bằng tài liệu thật của thầy. Không tự điền số trang khi chưa kiểm tra.

| Kiến thức cần giải thích | Nơi tra trong dự án | Tên bài giảng và trang |
|---|---|---|
| Logic tổ hợp, case, tránh latch | QPSK mapper | [Điền] |
| Cạnh clock, reset, gán non-blocking | PRBS và bộ đếm BER | [Điền] |
| FSM và điều kiện chuyển trạng thái | frame_ctrl | [Điền] |
| Thanh ghi dịch, đếm chu kỳ | UART RX/TX | [Điền] |
| Signed, mở rộng dấu, dịch, làm tròn | complex_mac và iq_quant | [Điền] |
| RAM đồng bộ, địa chỉ, valid/ready | frame_ram và luồng I/Q | [Điền] |
| Setup, hold, slack | SDC và TimeQuest | [Điền] |

**Câu hỏi luyện tập**  
Vì sao ba đường truyền không nhất thiết tạo ba ô sáng? Vì sao rút gọn được biến đổi? Detector làm việc ở miền nào? Dùng chung FFT mất thêm bao nhiêu chu kỳ? Nếu delay vượt CP thì sao? Training 4.096 mẫu chiếm bao nhiêu phần burst P0? Làm sao chứng minh R2 không biết tap thật? Có thể kết luận gì từ 0 lỗi trên 2.560 bit? Module nào giới hạn timing? Cải tiến nào đã có số đo đối chứng?

## 4. Nguồn nội bộ và thứ tự ưu tiên

1. [Spec v0.3](../design/OTFS_FPGA_SPEC_v0.3.md) mục 3–8 quyết định port, quy ước dữ liệu, kiến trúc và hành vi block.
2. [Kế hoạch DE2-115](../design/PLAN_OTFS_DE2_115.md) dùng cho giao thức, fixture và tiêu chí G0–G7.
3. [Báo cáo khảo sát](BAO_CAO_SURVEY_CHON_DE_TAI_OTFS.md) dùng cho bảng so sánh, nguồn và yêu cầu môn học.
4. [Phân chia module](../guide/09_phan_chia_du_an.md) · [Phân công theo mốc](../guide/10_phan_chia_cong_viec.md) · [Hướng dẫn demo](../guide/12_demo_de2_115.md).
5. [Sơ đồ](../../figures/) · [RTL](../../rtl/) · [Mô hình](../../model/) · [Host](../../host/) · [Testbench](../../tb/) · [Kết quả chạy](../../runs/) · [Quartus](../../fpga/de2_115/).

## 5. Nguồn công khai tuyển chọn từ survey

- Sản phẩm — [TM01 Terasic DE2-115](https://www.terasic.com.tw/cgi-bin/page/archive.pl?CategoryNo=17&Language=English&No=502), [TM02 Arty A7](https://digilent.com/shop/arty-a7-100t-artix-7-fpga-development-board/), [TM03 ZCU111](https://www.amd.com/en/products/adaptive-socs-and-fpgas/evaluation-boards/zcu111.html).
- Bài báo — [B01 Isik và cộng sự, OTFS trên FPGA](https://arxiv.org/abs/2310.09671), [B02 Kumar & Kumar, so sánh kiến trúc](https://cris.bgu.ac.il/en/publications/hardware-implementation-and-analysis-of-otfs-transceiver-on-fpga/), [B08 Raviteja và cộng sự, ước lượng kênh](https://arxiv.org/abs/1808.08360).
- Mã nguồn — [GIT01 Phy_Mod_OTFS](https://github.com/textremo/Phy_Mod_OTFS), [GIT02 Common_Wireless_Simulator](https://github.com/JRW-lab/Common_Wireless_Simulator), [GIT08 WaveForge-X](https://github.com/cabal312512/WaveForge-X).

## 6. Checklist trước khi bàn giao

- [ ] Xác nhận tên môn, giảng viên, ngày, thành viên, MSSV, phân công và thời lượng.
- [ ] Có ảnh board thật, dây JTAG/RS-232 và ảnh ứng dụng kèm frame_id.
- [ ] Có waveform từng khối chính, top, lệnh chạy và bằng chứng test lỗi.
- [ ] Đối chiếu số đo BER, tap, thời gian, tài nguyên và timing với log đúng cấu hình.
- [ ] Mỗi hình có nhãn trục, đơn vị, chú thích nguồn. Tách hình minh họa khỏi dữ liệu đo.
- [ ] Các trang P2, OFDM, công suất và tối ưu hóa phản ánh đúng mức độ hoàn thành.
- [ ] Kiểm tra font tiếng Việt, công thức, liên kết phụ lục và khả năng đọc khi chiếu. Xóa mọi chỗ trống của bản nháp khỏi bản trình chiếu.
- [ ] Chạy thử trên từng laptop, diễn tập chuyển người nói và chuẩn bị bản PDF, video dự phòng.
