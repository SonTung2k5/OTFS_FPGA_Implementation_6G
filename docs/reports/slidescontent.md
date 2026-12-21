Nội dung slide tôi muốn làm sẽ theo flow như này:
| Phần | Nội dung 
|---|---|---:|---:|
| 01 | Giới thiệu đề tài và phân công 
| 02 | Bối cảnh, bài toán và nguyên lý OTFS 
| 03 | Khảo sát và đề xuất cải tiến 
| 04 | Mục tiêu, specifications và yêu cầu thiết kế 
| 05 | Kiến trúc hệ thống và thiết kế phần cứng 
| 06 | Verification & Testbench 
| 07 | Demo và đánh giá kết quả 
| 08 | Kết luận và hướng phát triển 

Chỉnh sửa slide dựa trên file đã có trên máy: `C:\Users\Admin\Downloads\Group10_OTFS-Transceiver-on-FPGA-DE2-115.pptx`, đúng format như slide này. Slide đầu thì không phải sửa, tên thành viên các thứ giữ nguyên

Với phần 1: Giới thiệu đề tài và phân công
Phần này sẽ chỉ bao gồm mục lục và phân chia công việc. Tầm 2 slide.
Tùng sẽ phụ trách sơ đồ khối hệ thống, RTL Design, ...
Huy sẽ phụ trách lý thuyết OFDM, OTFS, và các chủ đề liên quan, mô phỏng trên kênh truyền trên PC.
Khôi sẽ phụ trách demo, testbenches.

Bạn có thể dựa vào nội dung của slide để cập nhật theo, tự bổ sung.

Với phần 2: Bối cảnh bài toán và nguyên lý OTFS
Tôi muốn phần này sẽ gồm có 3 phần trước khi suy ra đặt ra bài toán, ví dụ:
1. Trước khi có OFDM, muốn truyền sóng f0,f1 chẳng hạn thì phổ của các thành phần tần số phải cách nhau 1 khoảng là guard band, nhưng do cách này quá lãng phí tần số, nên đã có được OFDM ra đời để giải quyết vấn đề này.
Tôi muốn có 1 cái ảnh để minh họa cái này
2. Đến với OFDM, thì người ta đã giải quyết bằng cách cho các phổ trực giao với nhau, và các thành phần giao sẽ được 1 thuật toán xử lý để làm gì đó, và ofdm sẽ ideal khi bên phát và bên thu đứng yên. Tương tự với slide 1. tôi cũng muốn có 1 hình để minh họa.
3. Nhưng với trường hợp RX di chuyển thì sẽ ra sao, từ đó ta tìm đến OTFS. 
Tôi muốn các nội dung này chỉ trong 1 slide. 

Sau đó trong slide sau sẽ phân tích vấn đề mà OFDM gặp phải là khi truyền 1 dãy bit, thì 2bit sẽ gộp lại thành 1 symbol và map lên constellation map. Xong khi gặp nhiễu doppler sẽ có thêm thành phần e^jphi. sẽ gây nên sai tín hiệu, gây xoay pha-> mất tính trực giao của OFDM. 
Tất cả những phần khó hiểu như này tôi sẽ muốn có hình vẽ minh họa nhé.

- Sau đó bạn vẽ cho tôi cái hình của OFDM, ví dụ trục tung sẽ là f1, f2, f... và trục hoành sẽ là t = 0, t = 1, thì ô giữa sẽ là 00, xong đó sẽ có hình sin ở trên, chứng tỏ là suy ra được từ constellation map. Từ hình này mình có thể thấy được là các bit sẽ rất gần nhau, data quá gần nhau, do nên khi gặp nhiễu thì sẽ gặp phải hỏng tất cả data liên quan.
Và đến hình của OTFS chinh là cái hình có 3 điểm đó. THì sau đó sẽ dẫn sang 3 tham số chuyển bị nói ở slide sau. 

Ở slide tiếp theo
Tôi muốn có nên để hình multipath, và để phương trình bộ thu RX ở đây hay để chỗ nào khác, và có thể cho người ta thấy là sẽ có 3 tham số mà mình sẽ phải quan tâm là gain, delay , doppler. 
Sau đó kết luận là thay vì OFDM, mình sẽ sử dụng đúng 3 điểm như trên hình.

Với phần 3: khảo sát và đề xuất cải tiến
ở phần này slide sẽ nói về so sánh giữa các project của người khác và so sánh xem đề tài của mình có cải tiến gì. 

Với phần 4: specs và chỉ tiêu phi chức năng
Phần này sẽ có nội dung về specifications và chỉ tiêu phi chức năng của đề tài. Nên viết cho dễ hiểu thôi, đừng viết quá khó hiểu

Với phần 5: Kiến trúc hệ thống và thiết kế phần cứng
Với phần này bạn có thể lấy các ảnh đã có tronbg slide ở trên và thay vào. 
Phần này sẽ có slide về 1. tổng quan kiến trúc hệ thống setup, 2. Phân tích kiến trúc khối otfs_core.v và các khối liên quan. 
Bạn có thể bổ sung cho đầy đủ nhé.

Sau các thiết kế về phần cứng các khối thì cuối cùng sẽ ra được TX I/Q. sẽ được qua UART và gửi lên PC.

Bây giườ slide sẽ về Cách PC xử lý data từ FPGA gửi về và gửi lại FPGA như thế nào. tôi có thể ảnh ở `E:\RadioComm\OTFS_FPGA_Implementation_6G\docs\diagrams` là các file VDPCx
Bạn trình bày sao cho dễ hiểu nhé.

Với phần 6. Sẽ về phần testbench
Tôi nghĩ slide này sẽ chỉ nêu những nhóm test chính và lập bảng. 

Với phần 7. Demo và đánh giá kết quả
Tạm thời chưa có để sau.





