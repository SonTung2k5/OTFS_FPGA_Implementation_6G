# Câu 1. Đặc tả yêu cầu hệ thống OTFS

Hệ thống thu phát OTFS băng gốc trên một FPGA DE2-115. PC A chuyển mẫu I/Q giữa FPGA và PC B. PC B mô phỏng kênh truyền. FPGA khôi phục dữ liệu và đếm số bit lỗi.

## Yêu cầu chức năng

| Mã | Yêu cầu |
|---|---|
| F1 | FPGA phát và thu tín hiệu QPSK-OTFS. P0 dùng lưới trễ–Doppler **16 × 8**, tiền tố tuần hoàn (CP) dài **2 mẫu** và **256 bit dữ liệu mỗi khung**. |
| F2 | PC A trao đổi mẫu I/Q với FPGA qua RS-232 và với PC B qua TCP/LAN. Ở R0, PC B giữ nguyên mẫu (kênh identity) hoặc thêm nhiễu trắng Gauss (AWGN). |
| F3 | Ở R1, bộ phát hiện LMMSE-CG trên FPGA khôi phục dữ liệu qua kênh đa đường bằng thông tin trạng thái kênh (CSI) do máy tính cung cấp. |
| F4 | Ở R2, FPGA dùng **4.096 mẫu huấn luyện** để xác định vị trí đầu khung và ước lượng độ trễ, độ dịch Doppler và hệ số kênh. |
| F5 | PC A hiển thị mẫu I/Q, số bit lỗi, số bit đã kiểm tra, trạng thái và thời gian của từng khung. PC A xuất kết quả dưới dạng CSV hoặc JSON. |
| F6 | Cấu hình mở rộng P2 dùng lưới **128 × 32**, CP dài **16 mẫu** và **8.192 bit dữ liệu mỗi khung**. |

## Yêu cầu phi chức năng

| Mã | Tiêu chí kiểm chứng |
|---|---|
| N1 | Với đầu vào có năng lượng khác 0, sai số RMS chuẩn hóa giữa phép biến đổi đầy đủ và rút gọn phải **≤ 10⁻¹⁰**. Khối phát P0 phải tạo từng mẫu I/Q khớp với mô hình số cố định. |
| N2 | Trong thử nghiệm kênh identity, **10 khung P0 liên tiếp** phải đi qua cả hai PC, không mất hoặc lặp khung, với **0 lỗi quan sát trên 2.560 bit**. Vòng lặp nội bộ FPGA có mục tiêu kiểm tra **ít nhất 10⁶ bit** mà không quan sát thấy lỗi. |
| N3 | FPGA từ chối dữ liệu có CRC hoặc mã khung sai và chỉ bắt đầu thu khi các đoạn dữ liệu đầy đủ, đúng vị trí. Sau lệnh `ABORT` hoặc khi đặt lại hệ thống, khung hợp lệ tiếp theo phải xử lý thành công. |
| N4 | Dùng cùng bộ mẫu I/Q để so sánh tỷ lệ lỗi bit (BER) giữa các chế độ R0, R1 và R2 khi phù hợp. Với tín hiệu không nhiễu, R2 phải xác định đúng vị trí đầu khung ở các độ lệch **0, 8 và 16 mẫu** và đúng độ trễ của từng đường truyền. |
| N5 | Dùng báo cáo Quartus sau khi bố trí và định tuyến để kiểm tra ràng buộc thời gian ở **50 MHz** và mức sử dụng LE, RAM, DSP. Ghi riêng số chu kỳ xử lý trên FPGA và thời gian truyền qua UART/TCP. |
| N6 | Lưu cấu hình, giá trị khởi tạo (seed), SNR, tham số kênh, mã khung và phiên bản bitstream. Tính BER trên các bit hợp lệ đã kiểm tra và thống kê riêng các khung lỗi. |
| N7 | Màn hình demo thể hiện vai trò của từng thiết bị, đường nạp JTAG và các đường truyền dữ liệu. Dùng mã khung để đối chiếu kết quả trên màn hình với tệp CSV hoặc JSON. |

**G4 là mốc nghiệm thu demo tối thiểu.** G5 kiểm chứng R1 và G6 kiểm chứng R2. Tại G7, nhóm đánh giá P2 dựa trên mức sử dụng tài nguyên, kết quả kiểm tra thời gian và thử nghiệm trên FPGA.

[Nền tảng OTFS — bài báo, Hình 1](https://github.com/SonTung2k5/OTFS_FPGA_Implementation_6G/blob/12d5c36/References/2310.09671v1.pdf) · [Yêu cầu — báo cáo, mục 6.2–6.3](https://github.com/SonTung2k5/OTFS_FPGA_Implementation_6G/blob/12d5c36/BAO_CAO_SURVEY_CHON_DE_TAI_OTFS.md) · [Nghiệm thu — kế hoạch, mục 7.1](https://github.com/SonTung2k5/OTFS_FPGA_Implementation_6G/blob/12d5c36/PLAN_OTFS_DE2_115_2PC.md)
