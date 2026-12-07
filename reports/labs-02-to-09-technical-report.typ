#let faculty = "Khoa Điện Tử Viễn Thông"
#let course = "Thực hành Cấu trúc dữ liệu và giải thuật"
#let class-name = "24DTV_DKD2"
#let teacher = "ThS. Trần Tuấn Kiệt"
#let session = "Ca 1"
#let time = "13g00 - 15g00"
#let weekday = "Thứ bảy"
#let student = "Lương Hải Long"
#let school = "Trường Đại học Khoa học Tự nhiên - ĐHQG TP.HCM"
#let report-date = "17/06/2026"
#let selected = sys.inputs.at("bai", default: "all")

#set document(
  title: "Báo cáo thực hành Cấu trúc dữ liệu - Bài 02 đến Bài 09",
  author: student,
)
#set page(
  paper: "a4",
  margin: (top: 1.45cm, bottom: 1.55cm, left: 1.55cm, right: 1.55cm),
  header: [
    #set text(size: 9.4pt, style: "italic")
    #grid(
      columns: (1fr, 1fr),
      [#align(left)[#faculty]], [#align(right)[#course]],
    )
  ],
  footer: context [
    #set text(size: 9.4pt, style: "italic")
    #grid(
      columns: (1fr, 1fr),
      [#align(left)[#student]],
      [#align(right)[Trang #counter(page).display()]],
    )
  ],
)
#set text(font: "Times New Roman", size: 12pt, lang: "vi")
#set par(
  justify: true,
  leading: 0.83em,
  spacing: 0.62em,
  linebreaks: "optimized",
  justification-limits: (
    spacing: (min: 86%, max: 126%),
    tracking: (min: -0.003em, max: 0.008em),
  ),
)
#set heading(numbering: "1.1")
#set enum(numbering: "1.")
#set raw(tab-size: 2, theme: none)
#show raw: set text(font: "Consolas", size: 8.4pt)

#let info-label(body) = text(weight: "bold")[#body]
#let note(body) = block(
  width: 100%,
  breakable: true,
  inset: (x: 7pt, y: 6pt),
  fill: luma(248),
  stroke: 0.45pt + luma(210),
  radius: 2pt,
)[
  #set par(justify: false, leading: 0.86em, spacing: 0.42em)
  #body
]

#let mono(body) = text(font: "Consolas", size: 8.8pt)[#body]

#let req-table(rows) = figure(
  table(
    columns: (1.35fr, 2.2fr, 1.55fr),
    stroke: 0.45pt + luma(190),
    inset: (x: 5pt, y: 5pt),
    align: (left, left, left),
    fill: (_, y) => if y == 0 { luma(238) },
    table.header(
      [*Yêu cầu đề bài*], [*Cách đáp ứng trong mã nguồn*], [*Minh chứng*]
    ),
    ..rows.map(row => (row.at(0), row.at(1), row.at(2))).flatten(),
  ),
  caption: [Bảng phủ yêu cầu và minh chứng triển khai],
)

#let verify-block(source, build, outputs, note-body) = [
  #note[
    *Mã nguồn đầy đủ:* #mono(source) \
    *Build:* #mono(build) \
    *Kết quả chạy:* #outputs \
    #note-body
  ]
]

#let cover(label, title, scope) = [
  #align(center)[
    #text(weight: "bold", size: 16pt)[BÁO CÁO THỰC HÀNH]
    #v(0.12cm)
    #text(weight: "bold", size: 16pt)[CẤU TRÚC DỮ LIỆU VÀ GIẢI THUẬT]
    #v(0.12cm)
    #text(weight: "bold", size: 15pt)[#label - #upper(title)]
    #v(0.08cm)
    Nội dung: #scope
    #v(0.08cm)
    Giảng viên phụ trách: #teacher
  ]

  #v(0.2cm)

  #grid(
    columns: (2.4cm, 1fr),
    column-gutter: 0.26cm,
    row-gutter: 0.12cm,
    [#info-label[Sinh viên:]],
    [#text(weight: "bold")[#student]],

    [#info-label[Học phần:]], [#course],
    [#info-label[Lớp:]], [#class-name],
    [#info-label[Ca học:]], [#session - #time, #weekday],
    [#info-label[Đơn vị:]], [#school],
    [#info-label[Ngày lập:]], [#report-date],
  )

  #v(0.18cm)

  #table(
    columns: (3.0cm, 1fr),
    stroke: 0.7pt,
    inset: (x: 8pt, y: 7pt),
    align: (center, left),
    table.cell(colspan: 2, align: center)[*Cam kết nội dung*],
    [Phạm vi],
    [Báo cáo dựa trên các bài thực hành và mã nguồn C đã biên dịch, chạy kiểm tra. Đường dẫn `Bai_02` đến `Bai_09` tính từ `labs/foundations` trong kho công khai.],
    [Tiêu chuẩn],
    [Có phân tích yêu cầu, thuật toán/cấu trúc dữ liệu, độ đúng, độ phức tạp, đường dẫn source đầy đủ và kiểm chứng bằng chương trình chạy thật.],
  )

  #pagebreak()
]

#let bai02() = [
  = Bài 02 - Các thuật toán tìm kiếm

  == Tóm tắt yêu cầu

  Bài 02 yêu cầu nắm hai nhóm tìm kiếm cơ bản: tìm kiếm tuyến tính trên dữ liệu chưa sắp xếp và tìm kiếm nhị phân trên dữ liệu đã có thứ tự. Phần bắt buộc xử lý mảng một chiều; phần nâng cao chuyển sang dữ liệu sinh viên, đọc từ file và tìm theo ngày sinh, điểm trung bình, MSSV.

  #req-table((
    (
      [Tìm tất cả số nguyên tố trong mảng.],
      [Dùng `is_prime` loại số nhỏ hơn 2, xử lý riêng số 2, sau đó thử ước lẻ tới căn bậc hai.],
      [`Bai_02\src\bai02.c`, hàm `is_prime`, `print_primes`.],
    ),
    (
      [Tìm dãy con tăng dài nhất.],
      [Quét một lần, duy trì đoạn hiện hành và đoạn tốt nhất. Khi phần tử sau không lớn hơn phần tử trước thì mở đường chạy mới.],
      [`longest_increasing_subarray`; log chạy cho kết quả `1 2 8 9 10`.],
    ),
    (
      [Đếm số đường chạy tăng.],
      [Khởi tạo một đường chạy nếu mảng không rỗng; mỗi lần `a[i] < a[i-1]` thì tăng số đường chạy.],
      [`count_increasing_runs`; kết quả kiểm chứng bằng `3`.],
    ),
    (
      [Đọc và tìm kiếm sinh viên.],
      [Đọc `data/input.txt`, tìm ngày sinh nhỏ nhất bằng so sánh ngày-tháng-năm, tìm GPA tuyến tính, sắp xếp theo MSSV rồi binary search.],
      [`read_students`, `find_earliest_birth`, `find_by_gpa`, `binary_search_id`.],
    ),
  ))

  == Phân tích cài đặt

  Với mảng số nguyên, chương trình tách rõ ba bài toán để tránh trộn logic: kiểm tra nguyên tố là bài toán trên từng phần tử; dãy con tăng dài nhất và số đường chạy là bài toán trên quan hệ giữa hai phần tử kề nhau. Cách quét tuyến tính giúp mã gọn, không cấp phát thừa và dễ chứng minh.

  ```c
  static int count_increasing_runs(const int a[], int n) {
    if (n <= 0) return 0;
    int runs = 1;
    for (int i = 1; i < n; ++i) {
      if (a[i] < a[i - 1]) ++runs;
    }
    return runs;
  }
  ```

  Với sinh viên, chương trình đọc định dạng `MSSV;Họ tên;dd/mm/yyyy;GPA`. Tìm GPA dùng tuyến tính vì đề yêu cầu theo điểm bất kỳ, còn binary search MSSV chỉ được gọi sau khi danh sách đã được sắp xếp tăng theo MSSV. Điều này bảo đảm tiền điều kiện của tìm kiếm nhị phân.

  == Độ đúng và độ phức tạp

  - Kiểm tra nguyên tố đúng vì nếu một số hợp có ước lớn hơn căn thì cũng có ước đối ứng nhỏ hơn căn; chỉ cần kiểm đến `d * d <= x`.
  - Dãy con tăng dài nhất đúng vì tại mọi thời điểm biến `cur_len` là độ dài đường chạy tăng kết thúc tại vị trí đang xét, còn `best_len` lưu nghiệm tốt nhất đã gặp.
  - Binary search đúng với danh sách đã sắp theo MSSV; mỗi bước loại bỏ nửa khoảng không thể chứa khóa.

  Độ phức tạp: nguyên tố trên toàn mảng là $O(n sqrt(m))$ với `m` là giá trị lớn nhất; dãy tăng và đường chạy là $O(n)$; tìm ngày sinh/GPA là $O(n)$; binary search là $O(log n)$ sau bước sắp xếp bằng `qsort`.

  == Kiểm chứng

  #verify-block(
    "Bai_02\\src\\bai02.c",
    "gcc -std=c11 -Wall -Wextra -O2 Bai_02\\src\\bai02.c -o Bai_02\\outputs\\bai02.exe",
    [`Bai_02\outputs\run.log`, `Bai_02\outputs\bai02.exe`],
    [
      Chạy thực tế ghi nhận các số nguyên tố `3 5 2 7 7 11 13`, dãy con tăng dài nhất `1 2 8 9 10`, số đường chạy tăng bằng `3`, và xác nhận tìm được ngày sinh sớm nhất và khóa tra cứu bằng tìm kiếm nhị phân.
    ],
  )
]

#let bai03() = [
  = Bài 03 - Các thuật toán sắp xếp đơn giản

  == Tóm tắt yêu cầu

  Bài 03 tập trung vào Interchange Sort, Selection Sort, Insertion Sort, Bubble Sort và Quick Sort. Đề yêu cầu viết lại các hàm sắp xếp, đọc mảng từ file, ghi kết quả ra file; phần nâng cao yêu cầu đếm so sánh, đo thời gian và sắp xếp danh sách sinh viên theo nhiều khóa.

  #req-table((
    (
      [Cài đặt năm thuật toán sắp xếp cơ bản.],
      [Mỗi thuật toán được tách thành hàm riêng: `interchangesort`, `selectionsort`, `insertsort`, `bubblesort`, `quicksort`.],
      [`Bai_03\src\bai03.c`; các file output `interchange.txt`, `selection.txt`, `insertion.txt`, `bubble.txt`, `quick.txt`.],
    ),
    (
      [Đọc file input và ghi output sau sắp xếp.],
      [Hàm `readfile` đọc toàn bộ số nguyên từ `data/input.txt`; `writefile` ghi mảng đã sắp xếp sang thư mục `outputs`.],
      [`Bai_03\data\input.txt`, `Bai_03\outputs\*.txt`.],
    ),
    (
      [Selection Sort tăng/giảm và đếm so sánh.],
      [Hàm `selectionsort_count` nhận tham số `ascending`, đếm mỗi lần so sánh giữa hai phần tử.],
      [Log chạy: tăng `91` lần, giảm `91` lần.],
    ),
    (
      [Insertion Sort tăng/giảm và đo thời gian.],
      [Dùng `clock()` trước và sau lời gọi sort, in thời gian theo giây.],
      [`run.log` ghi nhận hai phép đo thời gian.],
    ),
    (
      [Quản lý sinh viên và sắp xếp nhiều khóa.],
      [Bubble Sort theo GPA, Quick Sort theo ngày sinh, insertion theo MSSV/tên.],
      [`students_by_gpa.txt`, `students_by_birth.txt`, `students_by_id.txt`, `students_by_name.txt`.],
    ),
  ))

  == Phân tích cài đặt

  Các thuật toán đơn giản được giữ đúng tinh thần bài học: thao tác trực tiếp trên mảng, hoán vị bằng `swap_int`, mỗi hàm có một trách nhiệm. Quick Sort chọn pivot giữa đoạn để giảm rủi ro xấu khi dữ liệu đã gần tăng hoặc giảm.

  ```c
  static void quicksort_range(int a[], int left, int right) {
    int i = left, j = right;
    int pivot = a[left + (right - left) / 2];
    while (i <= j) {
      while (a[i] < pivot) ++i;
      while (a[j] > pivot) --j;
      if (i <= j) {
        swap_int(&a[i], &a[j]);
        ++i; --j;
      }
    }
    if (left < j) quicksort_range(a, left, j);
    if (i < right) quicksort_range(a, i, right);
  }
  ```

  Phần sinh viên dùng cùng dữ liệu mẫu với bài tìm kiếm để bảo đảm dễ đối chiếu. Các khóa sắp xếp được tách thành hàm so sánh riêng: GPA dùng số thực, ngày sinh dùng thứ tự năm-tháng-ngày, MSSV và tên dùng `strcmp`.

  == Độ đúng và độ phức tạp

  Interchange, Selection, Insertion và Bubble Sort có độ phức tạp xấu nhất $O(n^2)$; Quick Sort trung bình $O(n log n)$ và xấu nhất $O(n^2)$. Kết quả đúng vì mỗi thuật toán duy trì bất biến rõ ràng: Selection đặt phần tử nhỏ nhất còn lại về đầu vùng chưa sắp; Insertion giữ đoạn đầu luôn có thứ tự; Bubble đưa phần tử nhỏ dần nổi về phía đầu qua các phép đổi kề; Quick Sort phân hoạch quanh pivot rồi đệ quy.

  == Kiểm chứng

  #verify-block(
    "Bai_03\\src\\bai03.c",
    "gcc -std=c11 -Wall -Wextra -O2 Bai_03\\src\\bai03.c -o Bai_03\\outputs\\bai03.exe",
    [`Bai_03\outputs\run.log`, `Bai_03\outputs\interchange.txt`, `Bai_03\outputs\students_by_birth.txt`],
    [
      Chương trình đã tạo đủ 5 file sắp xếp mảng và 4 file sắp xếp sinh viên. Dữ liệu mẫu có 14 phần tử nên Selection Sort thực hiện `14*13/2 = 91` so sánh, trùng log chạy.
    ],
  )
]

#let bai04() = [
  = Bài 04 - Các thuật toán sắp xếp phức tạp hơn

  == Tóm tắt yêu cầu

  Bài 04 mở rộng sang Heap Sort, Shell Sort, Merge Sort, Radix Sort, Natural Merge Sort và nhận diện đường chạy tăng. Phần nâng cao yêu cầu áp dụng Heap/Shell Sort trên danh sách sinh viên theo MSSV và GPA.

  #req-table((
    (
      [Heap Sort và Shell Sort trên mảng.],
      [Cài `heapify`, `buildHeap`, `heapSort`; Shell Sort nhận dãy gap.],
      [`heap.txt`, `shell.txt`.],
    ),
    (
      [Merge Sort dạng phân phối/trộn.],
      [Dùng `Distribute` để tách luân phiên nhóm dài `k`, `Merge` để trộn từng cặp, lặp với `k *= 2`.],
      [`merge.txt`; hàm `MergeSort`.],
    ),
    (
      [Radix Sort.],
      [Cài LSD Radix Sort cho số nguyên không âm bằng mảng đếm 10 chữ số, giữ tính ổn định khi duyệt từ phải sang trái.],
      [`radix.txt`; hàm `radixSort`.],
    ),
    (
      [Xác định đường chạy và Natural Merge Sort.],
      [Quét mảng để in các đoạn tăng tự nhiên, sau đó liên tục trộn các cặp run liền kề.],
      [`natural_merge.txt`; log in các đường chạy.],
    ),
    (
      [Sinh viên: Heap giảm MSSV, Shell tăng GPA.],
      [Heap theo `strcmp(id)`, đảo mảng sau heap để được giảm; Shell dùng gap Knuth `3h+1`.],
      [`students_id_desc_heap.txt`, `students_gpa_shell.txt`.],
    ),
  ))

  == Phân tích cài đặt

  Heap Sort tận dụng quan hệ cha-con trên mảng: con trái `2*i+1`, con phải `2*i+2`. Sau khi tạo max-heap, phần tử lớn nhất luôn ở gốc; đổi gốc với cuối heap rồi thu nhỏ heap sẽ tạo mảng tăng dần.

  ```c
  static void heapSort(int arr[], int n) {
    buildHeap(arr, n);
    for (int r = n - 1; r > 0; --r) {
      swap_int(&arr[0], &arr[r]);
      heapify(arr, 0, r - 1);
    }
  }
  ```

  Merge Sort trong bài được cài đúng dạng học trên lớp: không chia đệ quy mà dùng biến `k` là độ dài dãy con hiện hành, tách vào hai mảng phụ rồi trộn trở lại. Natural Merge Sort tận dụng các đường chạy đã tăng sẵn trong dữ liệu, vì vậy có thể nhanh hơn trên mảng gần có thứ tự.

  == Độ đúng và độ phức tạp

  Heap Sort và Merge Sort đạt $O(n log n)$ ổn định theo kích thước dữ liệu; Shell Sort phụ thuộc dãy gap, với gap Knuth thường chạy tốt trên dữ liệu thực tế; Radix Sort đạt $O(d n)$ với `d` là số chữ số. Natural Merge Sort đúng vì sau mỗi lượt, các cặp đường chạy tăng được trộn thành đường chạy dài hơn; quá trình dừng khi chỉ còn một đường chạy.

  == Kiểm chứng

  #verify-block(
    "Bai_04\\src\\bai04.c",
    "gcc -std=c11 -Wall -Wextra -O2 Bai_04\\src\\bai04.c -o Bai_04\\outputs\\bai04.exe",
    [`Bai_04\outputs\run.log`, `Bai_04\outputs\heap.txt`, `Bai_04\outputs\natural_merge.txt`],
    [
      Log chạy in đúng 8 đường chạy tăng ban đầu và ghi đủ kết quả Heap, Shell, Merge, Radix, Natural Merge cùng hai file sinh viên.
    ],
  )
]

#let bai05() = [
  = Bài 05 - Danh sách liên kết

  == Tóm tắt yêu cầu

  Bài 05 yêu cầu cài đặt danh sách liên kết đơn với các thao tác thêm, tìm, in, xóa; phần nâng cao chuyển sang danh sách liên kết kép, đọc/ghi file và tách sinh viên có GPA dưới 5 sang danh sách thứ hai.

  #req-table((
    (
      [Định nghĩa `NODE`, `LIST`, `GetNode`.],
      [Dùng node chứa `Student data` và con trỏ `link`; list giữ `first`, `last`.],
      [`Bai_05\src\bai05.c`, kiểu `NODE`, `LIST`.],
    ),
    (
      [Thêm đầu/cuối/sau node, tìm node, in list.],
      [Cài `AddFirst`, `AddLast`, `AddAfter`, `SearchNode`, `PrintList`; cập nhật `last` khi thêm sau node cuối.],
      [Log chạy hiển thị danh sách sau khi thêm và tìm bản ghi theo mã nhập.],
    ),
    (
      [Xóa đầu và cuối.],
      [Cập nhật `first`, `last`; xử lý riêng danh sách rỗng và danh sách một phần tử.],
      [Log sau `RemoveFirst` và `RemoveLast` còn 2 sinh viên.],
    ),
    (
      [Danh sách liên kết kép, đọc/ghi file.],
      [Kiểu `DNODE` có `prev`, `next`; `DReadFile` và `DWriteFile` làm việc với `data/data.txt`.],
      [`gpa_ge_5.txt`, `gpa_lt_5.txt`.],
    ),
    (
      [Tách sinh viên GPA dưới 5.],
      [Duyệt list nguồn, tháo node khỏi list nguồn rồi nối nguyên node sang list thứ hai để không sao chép thừa.],
      [`MoveStudentsUnderFive`; log ghi 3 sinh viên GPA dưới 5.],
    ),
  ))

  == Phân tích cài đặt

  Danh sách đơn phù hợp để minh họa thao tác cơ bản vì mỗi node chỉ cần biết phần tử kế tiếp. Khi xóa cuối danh sách đơn, chương trình phải duyệt tới node trước `last`; đây là chi phí tự nhiên của cấu trúc một chiều.

  ```c
  static void AddAfter(LIST *l, NODE *new_ele, NODE *q) {
    if (q == NULL) {
      AddFirst(l, new_ele);
      return;
    }
    new_ele->link = q->link;
    q->link = new_ele;
    if (q == l->last) l->last = new_ele;
  }
  ```

  Danh sách kép trong phần nâng cao được thiết kế đúng hơn cho thao tác tách node. Hàm `DRemoveNode` cập nhật cả `prev` và `next`, sau đó `DAddLast` gắn node vào danh sách mới. Cách này giữ nguyên dữ liệu sinh viên, hạn chế cấp phát lại và giảm nguy cơ rò bộ nhớ.

  == Độ đúng và độ phức tạp

  Thêm đầu/cuối là $O(1)$ nhờ lưu `first`, `last`; tìm kiếm là $O(n)$; xóa cuối danh sách đơn là $O(n)$; xóa một node đã biết trong danh sách kép là $O(1)$. Hàm tách GPA dưới 5 đúng vì mỗi node được xét đúng một lần, và sau khi tháo node, hai liên kết lân cận của list nguồn được nối lại nhất quán.

  == Kiểm chứng

  #verify-block(
    "Bai_05\\src\\bai05.c",
    "gcc -std=c11 -Wall -Wextra -O2 Bai_05\\src\\bai05.c -o Bai_05\\outputs\\bai05.exe",
    [`Bai_05\outputs\run.log`, `Bai_05\outputs\gpa_ge_5.txt`, `Bai_05\outputs\gpa_lt_5.txt`],
    [
      Kết quả chạy xác nhận danh sách đơn thêm/tìm/xóa đúng; phần danh sách kép tách được 4 sinh viên GPA >= 5 và 3 sinh viên GPA < 5.
    ],
  )
]

#let bai06() = [
  = Bài 06 - Sắp xếp trong danh sách liên kết

  == Tóm tắt yêu cầu

  Bài 06 yêu cầu cài đặt sắp xếp trên danh sách liên kết theo hai hướng: hoán vị dữ liệu trong node và thay đổi liên kết node. Chương trình cần đọc danh sách từ file, sắp xếp theo GPA hoặc tuổi, rồi ghi từng kết quả ra file riêng.

  #req-table((
    (
      [Interchange Sort và Bubble Sort trên phần data.],
      [Hai thuật toán chỉ hoán vị `Student data`, không đổi node. Interchange tăng theo GPA, Bubble tăng theo tuổi.],
      [`interchange_gpa.txt`, `bubble_age.txt`.],
    ),
    (
      [Selection Sort trên link.],
      [Mỗi lượt tách node nhỏ nhất theo tuổi khỏi list gốc và nối vào list kết quả.],
      [`SelectionSortLL`, `selection_age_link.txt`.],
    ),
    (
      [Quick Sort trên link.],
      [Tách list thành ba phần `less`, `equal`, `greater` theo pivot GPA, đệ quy rồi nối lại.],
      [`QuickSortLL`, `quick_gpa_link.txt`.],
    ),
    (
      [Merge Sort trên link.],
      [Tách giữa bằng slow/fast pointer, merge hai list đã sắp theo GPA.],
      [`MergeSortLLByGpa`, `merge_gpa_link.txt`.],
    ),
    (
      [Radix Sort MSSV trên link.],
      [Phân phối node vào 10 bucket theo từng chữ số từ phải sang trái, nối bucket theo thứ tự.],
      [`radix_id_link.txt`.],
    ),
  ))

  == Phân tích cài đặt

  Điểm tốt của bài này là chương trình thể hiện rõ sự khác biệt giữa đổi dữ liệu và đổi liên kết. Với bài cần giữ định danh node hoặc giảm chi phí sao chép dữ liệu lớn, đổi liên kết tốt hơn. Quick Sort list được viết theo dạng chia ba nhóm nên xử lý tốt trường hợp có nhiều khóa bằng nhau.

  ```c
  static NODE *QuickSortNodes(NODE *head, StudentCompare cmp) {
    if (!head || !head->next) return head;
    Student pivot = head->data;
    NODE *less = NULL, *equal = NULL, *greater = NULL;
    /* phân phối node vào less/equal/greater rồi đệ quy */
    return Concat3(QuickSortNodes(less, cmp), equal, QuickSortNodes(greater, cmp));
  }
  ```

  Merge Sort trên list liên kết là lựa chọn rất phù hợp vì thao tác merge chỉ cần đổi con trỏ `next`, không cần truy cập ngẫu nhiên. Radix Sort theo MSSV tận dụng khóa gồm chữ số, ổn định theo từng lượt phân phối.

  == Độ đúng và độ phức tạp

  Interchange và Bubble Sort là $O(n^2)$. Selection Sort bằng cách tách min cũng $O(n^2)$ nhưng minh họa rõ thao tác link. Quick Sort trung bình $O(n log n)$; Merge Sort luôn $O(n log n)$ và phù hợp với list; Radix Sort là $O(d n)$ với `d` là số chữ số MSSV.

  == Kiểm chứng

  #verify-block(
    "Bai_06\\src\\bai06.c",
    "gcc -std=c11 -Wall -Wextra -O2 Bai_06\\src\\bai06.c -o Bai_06\\outputs\\bai06.exe",
    [`Bai_06\outputs\run.log`, `Bai_06\outputs\quick_gpa_link.txt`, `Bai_06\outputs\radix_id_link.txt`],
    [
      Chạy thực tế ghi đủ 6 file kết quả. Log QuickSortLL cho thứ tự GPA tăng từ Do Giang `6.20` đến Le Dung `9.10`, đúng yêu cầu tăng theo điểm trung bình.
    ],
  )
]

#let bai07() = [
  = Bài 07 - Stack và Queue

  == Tóm tắt yêu cầu

  Bài 07 yêu cầu cài Stack và Queue bằng danh sách liên kết, sau đó dùng Stack kiểm tra dãy ngoặc và Queue kiểm tra chuỗi palindrome.

  #req-table((
    (
      [Stack bằng danh sách liên kết.],
      [Stack giữ con trỏ `top`; `Push` thêm đầu, `Pop` lấy đầu, `Top` xem đầu, `EmptyStack` kiểm tra rỗng.],
      [Log: `Top stack = 30`, pop ra `30 20 10`.],
    ),
    (
      [Queue bằng danh sách liên kết.],
      [Queue giữ `front`, `rear`; `EnQueue` thêm cuối, `DeQueue` lấy đầu, `Front` xem đầu.],
      [Log: `Front queue = 10`, dequeue ra `10 20 30`.],
    ),
    (
      [Kiểm tra ngoặc đúng.],
      [Duyệt chuỗi, gặp ngoặc mở thì push; gặp ngoặc đóng thì pop và kiểm tra cặp tương ứng.],
      [`{[a + b] * (c + d)}` đúng, `{[(])}` sai.],
    ),
    (
      [Kiểm tra palindrome bằng queue.],
      [Lọc ký tự chữ/số, đưa vào queue, sau đó so sánh lần lượt với mảng ký tự đảo từ cuối về đầu.],
      [`radar` và `Madam` đúng, `data` sai.],
    ),
  ))

  == Phân tích cài đặt

  Stack dùng cơ chế LIFO nên thao tác thêm/xóa ở đầu danh sách là tự nhiên nhất. Queue dùng FIFO nên phải lưu cả `front` và `rear`; nếu sau `DeQueue` danh sách rỗng, `rear` cũng phải được đặt về `NULL` để cấu trúc không treo con trỏ cũ.

  ```c
  static int DeQueue(Queue *q, int *out) {
    if (EmptyQueue(*q)) return 0;
    Node *p = q->front;
    *out = p->data;
    q->front = p->next;
    if (q->front == NULL) q->rear = NULL;
    free(p);
    return 1;
  }
  ```

  Ở bài kiểm tra ngoặc, Stack là lựa chọn đúng vì ký tự đóng gần nhất phải khớp với ký tự mở gần nhất. Ở palindrome, Queue mô phỏng chiều đọc trái sang phải; chương trình so sánh nó với chuỗi đã chuẩn hóa theo chiều phải sang trái.

  == Độ đúng và độ phức tạp

  `Push`, `Pop`, `Top`, `EnQueue`, `DeQueue`, `Front` đều $O(1)$. Kiểm tra ngoặc và palindrome đều $O(n)$ theo độ dài chuỗi, dùng thêm bộ nhớ $O(n)$ trong trường hợp xấu nhất.

  == Kiểm chứng

  #verify-block(
    "Bai_07\\src\\bai07.c",
    "gcc -std=c11 -Wall -Wextra -O2 Bai_07\\src\\bai07.c -o Bai_07\\outputs\\bai07.exe",
    [`Bai_07\outputs\run.log`, `Bai_07\outputs\bai07.exe`],
    [
      Log chạy thể hiện đúng thứ tự LIFO của Stack, FIFO của Queue, phân loại đúng hai biểu thức ngoặc và ba chuỗi palindrome mẫu.
    ],
  )
]

#let bai08() = [
  = Bài 08 - Cây nhị phân và cây nhị phân tìm kiếm

  == Tóm tắt yêu cầu

  Bài 08 yêu cầu tạo cây nhị phân từ file preorder, duyệt NLR/LNR/LRN; đồng thời tạo cây nhị phân tìm kiếm, duyệt level-order, tìm node, kiểm tra cây con trái/phải và trả về cây con tương ứng.

  #req-table((
    (
      [Tạo cây nhị phân từ preorder.],
      [Dùng sentinel `-1` để biểu diễn nút rỗng, vì preorder đơn thuần không đủ thông tin để phục hồi cấu trúc cây.],
      [`data/tree_preorder.txt`; hàm `ReadPreorder`.],
    ),
    (
      [Duyệt preorder, inorder, postorder.],
      [Cài ba hàm đệ quy `Preorder`, `Inorder`, `Postorder`.],
      [Log: preorder `10 5 2 7 20 15 30`; inorder `2 5 7 10 15 20 30`.],
    ),
    (
      [Tạo cây nhị phân tìm kiếm từ inorder.],
      [Vì input là dãy inorder tăng, chương trình chọn phần tử giữa làm gốc để dựng BST cân bằng.],
      [`createBinaryTree`, `BuildBalancedFromSorted`.],
    ),
    (
      [Duyệt level-order.],
      [Dùng hàng đợi mảng để thăm từng mức từ gốc xuống.],
      [Log: `10 5 20 2 7 15 30`.],
    ),
    (
      [Tìm node, kiểm tra và trả về cây con.],
      [Tìm khóa bằng đệ quy; `hasLeft`, `hasRight`, `Left`, `Right` bọc cây con vào `BinaryTree`.],
      [Log với khóa `10`: có cả left và right.],
    ),
  ))

  == Phân tích cài đặt

  Điểm cần nói rõ trong báo cáo là dữ liệu preorder cần ký hiệu rỗng. Nếu file chỉ có danh sách preorder các giá trị, có nhiều cây khác nhau cho cùng một thứ tự duyệt. Vì vậy mã dùng `-1` làm sentinel `NULL`, cách làm chuẩn khi tuần tự hóa cây nhị phân.

  ```c
  static Tree ReadPreorder(FILE *f) {
    int x;
    if (fscanf(f, "%d", &x) != 1) return NULL;
    if (x == -1) return NULL;
    Tree root = NewTNode(x);
    root->left = ReadPreorder(f);
    root->right = ReadPreorder(f);
    return root;
  }
  ```

  Với cây nhị phân tìm kiếm từ inorder, chương trình dựng BST cân bằng bằng cách chọn phần tử giữa làm gốc. Cách này giữ tính chất BST và cho chiều cao gần $log n$, giúp tìm kiếm hiệu quả hơn so với cây lệch.

  == Độ đúng và độ phức tạp

  Ba phép duyệt cây đúng theo định nghĩa: NLR thăm gốc-trái-phải, LNR thăm trái-gốc-phải, LRN thăm trái-phải-gốc. Dựng cây từ preorder sentinel và dựng BST cân bằng đều $O(n)$. Duyệt level-order là $O(n)$. Tìm node trong cây tổng quát là $O(n)$; nếu dùng tính chất BST để tìm thì có thể giảm về $O(h)$, nhưng mã hiện tại tìm tổng quát để phù hợp cả cây con.

  == Kiểm chứng

  #verify-block(
    "Bai_08\\src\\bai08.c",
    "gcc -std=c11 -Wall -Wextra -O2 Bai_08\\src\\bai08.c -o Bai_08\\outputs\\bai08.exe",
    [`Bai_08\outputs\run.log`, `Bai_08\data\tree_preorder.txt`, `Bai_08\data\bst_inorder.txt`],
    [
      Log chạy thể hiện đủ ba thứ tự duyệt cây nhị phân, level-order BST, tìm thấy node `10`, và in được cây con trái/phải của node này.
    ],
  )
]

#let bai09() = [
  = Bài 09 - Ôn tập tổng hợp

  == Tóm tắt yêu cầu

  Bài 09 gồm 20 câu lý thuyết và 8 câu thực hành, bao quát quản lý sinh viên, sắp xếp mảng, sắp xếp danh sách liên kết kép, thao tác file 10.000 số nguyên và so sánh thuật toán. Mã nguồn được tổ chức thành một chương trình tổng hợp để chạy toàn bộ yêu cầu chính.

  #req-table((
    (
      [Quản lý sinh viên và tìm/cập nhật theo MSSV.],
      [Kiểu `Student` gồm tên, MSSV, 5 điểm; tính trung bình, tìm tuyến tính, cập nhật tên và ghi file.],
      [`students_updated.txt`; log xác nhận tìm theo mã.],
    ),
    (
      [Heap Sort, Merge Sort theo điểm trung bình.],
      [Cả hai dùng hàm `average` và tie-break bằng MSSV.],
      [`students_heap_avg.txt`, `students_merge_avg.txt`.],
    ),
    (
      [Radix Sort theo MSSV.],
      [LSD Radix Sort theo từng chữ số ID, giữ ổn định qua mỗi lượt.],
      [`students_radix_id.txt`.],
    ),
    (
      [Tạo, đọc và sắp xếp 10.000 số nguyên.],
      [Tạo file bằng `rand`, đọc vào mảng động, Shell Sort Knuth gap, ghi file đã sắp.],
      [`random_10000.txt`, `random_10000_sorted.txt`.],
    ),
    (
      [Danh sách liên kết kép: thao tác và sắp xếp.],
      [Cài thêm đầu/cuối, xóa đầu/cuối, tìm MSSV, Quick/Merge/Insertion Sort theo điểm trung bình.],
      [`dlist_quick_avg.txt`, `dlist_merge_avg.txt`, `dlist_insertion_avg.txt`.],
    ),
    (
      [Trả lời 20 câu lý thuyết.],
      [Tóm tắt từng câu trong `ly_thuyet.md`, tập trung vào cấu trúc dữ liệu, thuật toán và so sánh độ phức tạp.],
      [`Bai_09\ly_thuyet.md`.],
    ),
  ))

  == Phân tích cài đặt

  Điểm trung bình là khóa trung tâm của nhiều yêu cầu, nên mã đặt hàm `average` riêng và tái sử dụng trong Heap, Merge, Quick, Insertion Sort. Điều này làm kết quả giữa các thuật toán nhất quán và tránh sai lệch do mỗi nơi tính một kiểu.

  ```c
  static float average(Student s) {
    float sum = 0.0f;
    for (int i = 0; i < SUBJECTS; ++i) sum += s.scores[i];
    return sum / SUBJECTS;
  }
  ```

  Phần file 10.000 số nguyên dùng cấp phát động để không phụ thuộc kích thước cố định quá nhỏ. Shell Sort dùng gap Knuth `1, 4, 13, ...`, sau đó giảm dần về `1` để hoàn tất như Insertion Sort có bước nhảy.

  Phần danh sách liên kết kép dùng `prev` và `next`, nhờ vậy xóa đầu/cuối là $O(1)$ và các thuật toán sort theo list có thể cập nhật liên kết hai chiều sau khi trộn/chèn. Merge Sort list kép đặc biệt phù hợp vì chỉ cần tách và nối node.

  == Lý thuyết trọng tâm

  Các câu lý thuyết được trả lời trong `Bai_09\ly_thuyet.md`. Nội dung chính:

  - Dữ liệu sinh viên nên đóng gói trong `struct`, điểm 5 môn lưu bằng mảng `float scores[5]`, điểm trung bình tính qua hàm riêng.
  - Heap/Merge/Quick thường phù hợp dữ liệu lớn; Insertion Sort phù hợp dữ liệu nhỏ hoặc gần sắp.
  - Radix Sort mạnh khi khóa là MSSV dạng chữ số cố định, vì đạt $O(d n)$ và ổn định.
  - Danh sách liên kết kép thuận lợi cho thao tác thêm/xóa ở hai đầu và sắp xếp bằng đổi liên kết.

  == Độ đúng và độ phức tạp

  Heap Sort và Merge Sort theo GPA đều $O(n log n)$. Radix Sort MSSV là $O(d n)$, với `d` là số chữ số MSSV. Shell Sort 10.000 số phụ thuộc gap nhưng thực tế tốt hơn nhiều so với Insertion Sort thuần. Quick Sort list kép trung bình $O(n log n)$, Merge Sort list kép $O(n log n)$ ổn định hơn về trường hợp xấu, Insertion Sort list kép $O(n^2)$ nhưng dễ cài và tốt cho dữ liệu gần có thứ tự.

  == Kiểm chứng

  #verify-block(
    "Bai_09\\src\\bai09.c",
    "gcc -std=c11 -Wall -Wextra -O2 Bai_09\\src\\bai09.c -o Bai_09\\outputs\\bai09.exe",
    [`Bai_09\outputs\run.log`, `Bai_09\outputs\random_10000_sorted.txt`, `Bai_09\ly_thuyet.md`],
    [
      Chạy thực tế đọc 7 sinh viên, tìm và cập nhật bản ghi theo mã, tạo và sắp xếp đúng `10000` số nguyên, xác nhận tra cứu trong danh sách kép và ghi đủ các file kết quả.
    ],
  )
]

#let render-one(no, title, body) = [
  #cover("Bài " + no, title, [Báo cáo riêng cho Bài #no])
  #body
]

#let render-all() = [
  #cover("Bài 02-09", "Báo cáo tổng hợp", [Báo cáo từ Bài 02 đến Bài 09])
  = Mục lục
  #outline(title: none, depth: 2)
  #pagebreak()
  #bai02()
  #pagebreak()
  #bai03()
  #pagebreak()
  #bai04()
  #pagebreak()
  #bai05()
  #pagebreak()
  #bai06()
  #pagebreak()
  #bai07()
  #pagebreak()
  #bai08()
  #pagebreak()
  #bai09()
]

#if selected == "02" {
  render-one("02", "Các thuật toán tìm kiếm", bai02())
} else if selected == "03" {
  render-one("03", "Các thuật toán sắp xếp đơn giản", bai03())
} else if selected == "04" {
  render-one("04", "Các thuật toán sắp xếp phức tạp hơn", bai04())
} else if selected == "05" {
  render-one("05", "Danh sách liên kết", bai05())
} else if selected == "06" {
  render-one("06", "Sắp xếp trong danh sách liên kết", bai06())
} else if selected == "07" {
  render-one("07", "Stack và Queue", bai07())
} else if selected == "08" {
  render-one("08", "Cây nhị phân và cây nhị phân tìm kiếm", bai08())
} else if selected == "09" {
  render-one("09", "Ôn tập tổng hợp", bai09())
} else {
  render-all()
}
