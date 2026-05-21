# BÁO CÁO ĐỒ ÁN: BENCHMARK SORTING ALGORITHMS

## 1. Thông tin chung
* Tên môn học: Cấu trúc dữ liệu và giải thuật
* Thời gian học: Học kỳ 2, Năm học 2025 - 2026
* Họ và tên sinh viên: Lê Tấn Tài
* MSSV: 25120432

---

## 2. Thuật toán cài đặt tốt nhất ở Lần 1 (Phase 1)
Trong lần chạy đầu tiên, ưu tiên hàng đầu là tính đúng đắn và sự ổn định tổng quát để vượt qua bộ test cơ bản của hệ thống. Các thuật toán được chọn lựa bao gồm:

* **Bài A (int - Integer Sort): Quick Sort với Phân hoạch Hoare**
  * *Tối ưu hóa:* Sử dụng hai con trỏ quét ngược chiều (vòng lặp while) thay vì phân hoạch Lomuto, kết hợp kỹ thuật chọn chốt trung vị của 3 phần tử (Median-of-Three).
  * *Lý do tốt nhất:* Phân hoạch Hoare cực kỳ thân thiện với bộ nhớ đệm (Cache L1/L2) của CPU khi duyệt mảng liên tục. Thuật toán hoạt động In-place ($O(1)$ không gian bổ trợ), cắt giảm hoàn toàn thời gian cấp phát và giải phóng bộ nhớ phụ như Merge Sort.

* **Bài B (strlexi) & C (strlenlexi): Merge Sort thao tác trên mảng con trỏ**
  * *Tối ưu hóa:* Thay vì hoán vị cấu trúc hoặc dữ liệu của các chuỗi ký tự lớn, thuật toán chỉ thực hiện hoán vị các con trỏ `string*` (hoặc chỉ số mảng) trỏ đến chuỗi gốc.
  * *Lý do tốt nhất:* Các thuật toán chuỗi thông thường rất dễ bị suy biến thành $O(n^2)$ khi gặp mảng chứa nhiều phần tử trùng lặp hoặc mảng đã có thứ tự. Merge Sort luôn bảo toàn độ phức tạp thời gian $O(n \log n)$ trong mọi kịch bản dữ liệu (Worst-case), đảm bảo tính an toàn cao ở Phase 1.

---

## 3. Chiến thuật sinh Test Case trong mã nguồn tổng hợp
Chương trình sinh dữ liệu kiểm thử được thiết kế dưới dạng một công cụ dòng lệnh tập trung (`./generator <type> <test_num>`). Sử dụng bộ sinh số ngẫu nhiên giả sơn phối hợp động lực học `std::mt19937`, chương trình tạo ra 15 file test bẫy (Killer Tests) nhằm khai thác tối đa điểm yếu cấu trúc phần cứng và thuật toán của đối thủ.

### Bài A (int): Ép suy biến phân hoạch và tràn số nguyên
* **Test 1 (Reverse Order):** Mảng xếp giảm dần từ $10^5$ về 1. Đánh mạnh vào thuật toán Quick Sort chọn pivot sai lầm (đầu/cuối) hoặc Insertion Sort nguyên bản.
* **Test 2 (All Identical):** Toàn bộ $10^5$ phần tử đều mang một giá trị âm lớn cố định (`-123456789`). Phá vỡ các hàm phân hoạch không xử lý tốt phần tử bằng pivot, ép Quick Sort suy biến về $O(n^2)$.
* **Test 3 (Overflow Trap):** Xen kẽ liên tục giữa `INT_MAX` ($2^{31}-1$) và `INT_MIN` ($-2^{31}$). Test này trực tiếp làm sập các hàm so sánh viết thủ công sử dụng phép trừ đại số `(a - b)` gây tràn số nghiêm trọng.
* **Test 4 (Sawtooth/Răng cưa):** Biên độ số tăng tiến tuần hoàn đan xen từ hai đầu (`low++` và `high--`). Làm nhiễu loạn bộ dự đoán rẽ nhánh (Branch Predictor) của CPU và phá vỡ logic chia để trị.
* **Test 5 (Full Random):** Dữ liệu phân phối đồng đều trên toàn bộ dải biểu diễn 32-bit có dấu. Dùng để đánh giá tốc độ xử lý thô và khả năng quản lý số âm của thuật toán.

### Bài B (strlexi): Vắt kiệt hàm so sánh chuỗi và bộ nhớ đệm
* **Test 1 (Reverse Lexicographical):** Tạo chuỗi chữ cái giảm dần tuần hoàn không chứa số, độ dài cố định là 10 ký tự. Kiểm tra tốc độ hoán vị chuỗi gốc.
* **Test 2 (Long Prefix Trap):** Chuỗi đạt độ dài cực đại (100 ký tự) với 99 ký tự đầu tiên giống hệt nhau (`'a'`), chỉ khác ký tự thứ 100. Ép các hàm so sánh chuỗi như `strcmp` bắt buộc phải duyệt qua toàn bộ chiều dài chuỗi mới cho ra kết quả, đẩy chi phí so sánh lên đỉnh điểm.
* **Test 3 (All Identical Bomb):** Gồm $10^5$ chuỗi dài 50 ký tự giống nhau tuyệt đối. Gây cạn kiệt ngăn xếp (Stack Overflow) cho các bộ mã nguồn đệ quy sâu.
* **Test 4 (Max Length Random):** Các chuỗi ngẫu nhiên đạt chiều dài giới hạn tối đa 100 ký tự. Khảo sát năng lực xử lý chuỗi dài của hệ thống.
* **Test 5 (Min Length Random):** Các chuỗi ngẫu nhiên đạt chiều dài giới hạn tối thiểu 10 ký tự. Kiểm tra tính đúng đắn tại các điểm biên của luật format đề bài.

### Bài C (strlenlexi): Phá vỡ logic phân tầng và đánh tráo tiêu chí
* **Test 1 (Length Trap):** Chuỗi ngắn có thứ tự từ điển lớn (`zzzzzzzzzz`) nằm đan xen chuỗi dài có thứ tự từ điển nhỏ (`aaaa...aaaa`). Bẫy các thuật toán ưu tiên sai điều kiện so sánh nội dung trước khi đo đếm chiều dài.
* **Test 2 (Same Max Length, Reverse Lexi):** Toàn bộ chuỗi đều dài tối đa 100 ký tự nhưng có thứ tự từ điển đảo ngược. Vô hiệu hóa tính năng tối ưu dựa vào độ dài chuỗi, ép bài toán quay lại dạng so sánh từ điển thuần túy với chi phí đắt đỏ.
* **Test 3 (Sawtooth Length):** Độ dài các chuỗi biến thiên liên tục theo hình răng cưa đan xen từ 10 đến 100. Kiểm tra độ ổn định và khả năng hoán vị các phần tử lệch kích thước.
* **Test 4 (Long Prefix Trap bài C):** Chuỗi cùng chiều dài 100, đồng nhất 90 ký tự đầu tiên. Ép các thuật toán vượt qua tầng so sánh độ dài phải tốn thêm tài nguyên duyệt sâu từ điển.
* **Test 5 (Full Random Length):** Phân phối ngẫu nhiên hỗn hợp cả về độ dài chuỗi (từ 10 đến 100) lẫn ký tự chữ thường. Đánh giá hiệu năng tổng quát dưới áp lực Entropy dữ liệu cao.

---

## 4. Thuật toán cài đặt tốt nhất ở Lần 2 (Phase 2)
Để triệt hạ toàn bộ các bộ "Killer Tests" đối kháng từ các bạn học khác trong lớp ở Phase 2, hệ thống mã nguồn được nâng cấp lên các thuật toán sắp xếp phi so sánh (Non-comparative sort) hoặc so sánh cục bộ, hướng tới độ phức tạp tiệm cận tuyến tính $O(n)$.

* **Bài A (int): Radix Sort Base 65536 (Cơ số 16-bit)**
  * *Cách thức tối ưu:* Thay vì chia nhỏ số nguyên 32-bit thành 4 khối byte (phải lặp 4 lần duyệt), thuật toán gom dữ liệu thành 2 khối 16-bit. Nhờ đó, mảng $10^5$ số nguyên được định hình thứ tự chỉ trong đúng 2 vòng lặp cố định ($2 \text{ passes}$). Tích hợp toán tử Bitwise XOR để ánh xạ toàn bộ dải số âm sang số không dấu một cách mượt mà.
  * *Sự vượt trội:* Miễn dịch hoàn toàn với bẫy mảng trùng lặp (`All Identical`) và mảng răng cưa. Thời gian thực thi là một hằng số tuyến tính ổn định, nhanh gấp từ 3 - 5 lần so với `std::sort` thông thường.

* **Bài B (strlexi): Multikey Quicksort (3-way String Quicksort)**
  * *Cách thức tối ưu:* Không sử dụng `strcmp` để quét lại toàn bộ chuỗi từ đầu nhiều lần. Thuật toán tiến hành so sánh phân hoạch theo từng ký tự độc lập tại vị trí đang xét. Dữ liệu được phân làm 3 nhánh: nhỏ hơn, bằng, và lớn hơn ký tự chốt. Nhánh "bằng" sẽ dịch con trỏ sang ký tự kế tiếp ở bước sau.
  * *Sự vượt trội:* Triệt tiêu tận gốc bẫy tiền tố chung sâu (`Long Prefix Trap`). Với các ký tự trùng nhau, thuật toán chỉ duyệt qua đúng một lần duy nhất, đưa độ phức tạp từ $O(L \cdot n \log n)$ của Merge Sort xuống tiệm cận $O(n \cdot L)$ trên mảng con trỏ.

* **Bài C (strlenlexi): Bucket Sort kết hợp Multikey Quicksort nội bộ**
  * *Cách thức tối ưu:* Tận dụng giới hạn độ dài chuỗi cố định nhỏ từ 10 đến 100. Thuật toán khởi tạo 91 xô (`Buckets`) đại diện cho các chiều dài. Quét mảng trong một vòng lặp $O(n)$ để đẩy chuỗi vào các xô tương ứng dựa trên chiều dài. Cuối cùng, chỉ áp dụng Multikey Quicksort để làm mịn thứ tự từ điển bên trong những xô có từ 2 phần tử trở lên.
  * *Sự vượt trội:* Loại bỏ hoàn toàn chi phí gọi hàm kiểm tra chiều dài lặp đi lặp lại. Khi kết hợp cùng giải pháp ép kiểu I/O cấp thấp (`fread`/`fwrite`), mã nguồn Phase 2 lướt qua bẫy `Length Trap` và `All Max Length` với thời gian xử lý gần như tuyệt đối, loại bỏ hoàn toàn chi phí overhead từ thư viện chuẩn C++.
