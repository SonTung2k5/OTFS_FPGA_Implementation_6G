# Prompt chỉnh sửa slide

## Yêu cầu chung

Chỉnh sửa slide dựa trên file có sẵn trên máy: `Group10_OTFS-Transceiver-on-FPGA-DE2-115.pptx`, giữ đúng format (layout, font, màu, phong cách) của slide hiện có.

- Slide đầu (trang bìa) không sửa. Tên thành viên và các thông tin liên quan giữ nguyên.
- Với những phần khó hiểu, luôn có hình vẽ minh họa đi kèm.
- Viết ngắn gọn, dễ hiểu, tránh diễn đạt quá học thuật.

## Flow tổng thể

| Phần | Nội dung |
|---|---|
| 01 | Giới thiệu đề tài và phân công |
| 02 | Bối cảnh, bài toán và nguyên lý OTFS |
| 03 | Khảo sát và đề xuất cải tiến |
| 04 | Mục tiêu, specifications và yêu cầu thiết kế |
| 05 | Kiến trúc hệ thống và thiết kế phần cứng |
| 06 | Verification & Testbench |
| 07 | Demo và đánh giá kết quả |
| 08 | Kết luận và hướng phát triển |

---

## Phần 1: Giới thiệu đề tài và phân công

Phần này chỉ gồm mục lục và phân chia công việc, khoảng 2 slide.

Phân công:

- **Tùng**: sơ đồ khối hệ thống, RTL Design, ...
- **Huy**: lý thuyết OFDM, OTFS và các chủ đề liên quan; mô phỏng kênh truyền trên PC.
- **Khôi**: demo, testbenches.

Có thể dựa vào nội dung slide hiện có để cập nhật và tự bổ sung cho đầy đủ.

---

## Phần 2: Bối cảnh bài toán và nguyên lý OTFS

### Slide 2.1: Từ FDM đến OFDM, rồi đến OTFS (gói trong 1 slide)

Slide gồm 3 ý, đi theo thứ tự, sau đó đặt ra bài toán. Mỗi ý có 1 hình minh họa.

1. **Trước OFDM (FDM)**: muốn truyền đồng thời các sóng mang f0, f1, ... thì phổ của các thành phần tần số phải cách nhau một khoảng guard band. Cách này quá lãng phí băng thông, nên OFDM ra đời để giải quyết vấn đề này.
   - Hình minh họa: phổ các sóng mang tách rời nhau bởi guard band.
2. **OFDM**: các phổ được cho trực giao với nhau, nên chồng lấn được mà không gây nhiễu lẫn nhau; bộ thu dùng một thuật toán xử lý (FFT) để tách từng thành phần ra. OFDM lý tưởng khi bên phát và bên thu đứng yên.
   - Hình minh họa: phổ các sóng mang trực giao, chồng lấn nhau.
3. **Khi RX di chuyển** thì sao? Từ câu hỏi này dẫn đến OTFS.

### Slide 2.2: Vấn đề của OFDM khi có Doppler

Phân tích vấn đề của OFDM:

- Chuỗi bit được gộp thành symbol (ví dụ 2 bit thành 1 symbol) rồi map lên constellation map.
- Khi gặp nhiễu Doppler, symbol nhận thêm thành phần $e^{j\varphi}$. Thành phần này làm xoay pha tín hiệu, gây sai symbol, và làm mất tính trực giao của OFDM.
- Hình minh họa: constellation map trước và sau khi bị xoay pha.

### Slide 2.3: So sánh biểu diễn OFDM và OTFS

- **Hình OFDM**: trục tung là các tần số f1, f2, ...; trục hoành là thời gian t = 0, t = 1, ... Mỗi ô là một symbol (ví dụ ô giữa là `00`), phía trên có dạng sóng sin cho thấy symbol suy ra từ constellation map. Từ hình thấy các bit nằm rất sát nhau, nên khi gặp nhiễu thì toàn bộ dữ liệu liên quan cùng bị hỏng.
- **Hình OTFS**: chỉ còn 3 điểm trên mặt phẳng delay-Doppler. Từ hình này dẫn sang 3 tham số của kênh ở slide sau.

### Slide 2.4: Kênh đa đường và 3 tham số của kênh

- Hình kênh truyền đa đường (multipath).
- Phương trình tín hiệu thu ở RX. Cần cân nhắc đặt ở slide này hay slide khác cho hợp lý.
- Nêu rõ 3 tham số cần quan tâm: **gain**, **delay**, **Doppler**.
- Kết luận: thay vì dùng OFDM, hệ thống dùng đúng 3 điểm như trên hình OTFS.

---

## Phần 3: Khảo sát và đề xuất cải tiến

So sánh các project của người khác với đề tài của nhóm, và chỉ ra đề tài có những cải tiến gì.

---

## Phần 4: Specifications và chỉ tiêu phi chức năng

Nêu specifications và chỉ tiêu phi chức năng của đề tài. Viết dễ hiểu, không dùng diễn đạt quá khó.

---

## Phần 5: Kiến trúc hệ thống và thiết kế phần cứng

Có thể lấy các ảnh đã có trong slide hiện tại để thay vào. Bổ sung cho đầy đủ.

1. Tổng quan kiến trúc hệ thống (setup).
2. Phân tích kiến trúc khối `otfs_core.v` và các khối liên quan.
3. Sau các thiết kế phần cứng, đầu ra cuối cùng là TX I/Q, được gửi lên PC qua UART.
4. Cách PC xử lý dữ liệu FPGA gửi về và gửi lại FPGA. Dùng các ảnh `VDPC1.png` đến `VDPC4.png` trong thư mục `docs\diagrams`. Trình bày từng bước cho dễ hiểu.

---

## Phần 6: Verification & Testbench

Chỉ nêu các nhóm test chính và trình bày dạng bảng.

---

## Phần 7: Demo và đánh giá kết quả

Tạm thời chưa có, để sau.

---

## Phần 8: Kết luận và hướng phát triển

Chưa có yêu cầu cụ thể. Tóm tắt kết quả và đề xuất hướng phát triển.
