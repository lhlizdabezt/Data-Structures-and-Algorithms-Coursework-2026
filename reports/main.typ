#let faculty = "Khoa Điện Tử Viễn Thông"
#let course = "Thực hành Cấu trúc dữ liệu và giải thuật"
#let class-name = "24DTV_DKD2"
#let teacher = "ThS. Trần Tuấn Kiệt"
#let session = "Ca 1"
#let time = "13g00 - 15g00"
#let weekday = "Thứ bảy"
#let student = "Lương Hải Long"
#let student-id = "22207056"
#let school = "Trường Đại học Khoa học Tự nhiên - ĐHQG TP.HCM"
#let report-date = "17/06/2026"
#let selected = sys.inputs.at("bai", default: "all")

#set document(
  title: "Báo cáo form-style Bài 02 đến Bài 09",
  author: student,
)
#set page(
  paper: "a4",
  margin: (top: 1.3cm, bottom: 1.55cm, left: 1.55cm, right: 1.55cm),
  header: [
    #set text(size: 9.5pt, style: "italic")
    #grid(
      columns: (1fr, 1fr),
      [#align(left)[#faculty]], [#align(right)[#course]],
    )
  ],
  footer: context [
    #set text(size: 9.5pt, style: "italic")
    #grid(
      columns: (1fr, 1fr),
      [#align(left)[MSSV: #student-id]],
      [#align(right)[#counter(page).display()]],
    )
  ],
)
#set text(font: "Times New Roman", size: 12.55pt, lang: "vi")
#set par(
  justify: true,
  leading: 0.88em,
  spacing: 0.58em,
  linebreaks: "optimized",
  justification-limits: (
    spacing: (min: 88%, max: 128%),
    tracking: (min: -0.004em, max: 0.01em),
  ),
)
#set raw(tab-size: 2, theme: none)
#show raw: set text(font: "Consolas", size: 8.4pt)

#let center-bold(body) = align(center)[#text(
  weight: "bold",
  size: 13.8pt,
)[#body]]
#let label-cell(body) = [
  #set par(justify: false, leading: 0.78em, spacing: 0.35em)
  #align(center + horizon)[#text(weight: "bold", size: 12pt)[#body]]
]
#let result-cell(body) = [
  #set par(
    justify: true,
    leading: 0.88em,
    spacing: 0.58em,
    linebreaks: "optimized",
    justification-limits: (
      spacing: (min: 88%, max: 128%),
      tracking: (min: -0.004em, max: 0.01em),
    ),
  )
  #body
]
#let info-label(body) = block(
  width: 100%,
  inset: (top: 2pt, bottom: 2pt),
)[#text(weight: "bold")[#body]]
#let info-value(body) = block(
  width: 100%,
  inset: (top: 2pt, bottom: 2pt),
)[#body]
#let compact-note(body) = block(
  width: 100%,
  breakable: true,
  inset: (x: 7pt, y: 5pt),
  fill: luma(248),
  stroke: 0.35pt + luma(215),
  radius: 2pt,
)[
  #set par(justify: false, leading: 0.78em, spacing: 0.35em)
  #body
]
#let mono(body) = text(font: "Consolas", size: 8.6pt)[#body]

#let report-head(no, title, subtitle) = [
  #align(center)[
    #text(weight: "bold", size: 16pt)[BÁO CÁO THỰC HÀNH]
    #v(0.12cm)
    #text(weight: "bold", size: 16pt)[BÀI #no: #upper(title)]
    #v(0.08cm)
    #text(weight: "bold")[Nội dung báo cáo: #subtitle]
    #v(0.08cm)
    Giảng viên phụ trách: #teacher
  ]

  #v(0.15cm)
  #align(center)[Ngày: #report-date #h(0.7cm) Giờ: #time]
  #v(0.12cm)

  #grid(
    columns: (2.05cm, 1fr),
    column-gutter: 0.24cm,
    row-gutter: 0.10cm,
    [#info-label[Sinh viên:]],
    [#info-value[#text(weight: "bold")[#student] - MSSV: #student-id]],

    [#info-label[Học phần:]], [#info-value[#course]],
    [#info-label[Lớp:]], [#info-value[#class-name]],
    [#info-label[Ca học:]], [#info-value[#session - #time, #weekday]],
    [#info-label[Đơn vị:]], [#info-value[#school]],
  )

  #v(0.13cm)
]

#let result-table(cells) = table(
  columns: (1.75cm, 1fr),
  stroke: 0.7pt,
  inset: (x: 7pt, y: 6pt),
  align: (center, left),
  table.cell(colspan: 2, inset: 5pt)[#center-bold[BẢNG KẾT QUẢ]],
  ..cells,
)

#let verify(source, build, run, outputs) = [
  #compact-note[
    *Mã nguồn:* #mono(source) \
    *Build:* #mono(build) \
    *Chạy kiểm chứng:* #mono(run) \
    *File kết quả:* #outputs
  ]
]

#let bai02() = [
  #report-head(
    "02",
    "Các thuật toán tìm kiếm",
    [Tìm kiếm trên mảng và danh sách sinh viên],
  )
  #result-table((
    [#label-cell[Đề bài]],
    [#result-cell[
      Viết chương trình thực hiện ba yêu cầu bắt buộc trên mảng một chiều: tìm toàn bộ số nguyên tố, tìm dãy con tăng dài nhất và đếm số đường chạy. Phần nâng cao quản lý mảng sinh viên đọc từ `input.txt`, tìm sinh viên có ngày sinh nhỏ nhất, tìm theo điểm trung bình và tìm MSSV bằng tìm kiếm nhị phân.
    ]],
    [#label-cell[Phân tích]],
    [#result-cell[
      Bài toán được tách thành hai nhóm. Nhóm mảng dùng duyệt tuyến tính vì dữ liệu chưa có thứ tự. Kiểm tra nguyên tố chỉ thử ước đến căn bậc hai; dãy con tăng dài nhất giữ đoạn hiện hành và đoạn tốt nhất; số đường chạy tăng thêm một đơn vị khi xuất hiện điểm gãy `a[i] < a[i-1]`.

      Với sinh viên, tìm ngày sinh và GPA là tìm kiếm tuyến tính. Riêng MSSV dùng binary search nên chương trình sắp xếp mảng sinh viên theo MSSV trước, bảo đảm đúng tiền điều kiện của thuật toán.
    ]],
    [#label-cell[Cài đặt chính]],
    [#result-cell[
      #text(weight: "bold")[Các hàm trọng tâm:] `is_prime`, `longest_increasing_subarray`, `count_increasing_runs`, `read_students`, `find_earliest_birth`, `find_by_gpa`, `binary_search_id`.

      ```c
      while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(students[mid].studentID, id);
        if (cmp == 0) return mid;
        if (cmp < 0) left = mid + 1;
        else right = mid - 1;
      }
      ```

      Độ phức tạp chính: tìm dãy con tăng và đường chạy là $O(n)$; binary search là $O(log n)$ sau bước sắp xếp.
    ]],
    [#label-cell[Kiểm chứng]],
    [#result-cell[
      #verify(
        "Bai_02\\src\\bai02.c",
        "gcc -std=c11 -Wall -Wextra -O2 Bai_02\\src\\bai02.c -o Bai_02\\outputs\\bai02.exe",
        "Bai_02\\outputs\\bai02.exe",
        [`Bai_02\outputs\run.log`, `Bai_02\outputs\bai02.exe`],
      )
      Kết quả chạy ghi nhận các số nguyên tố `3 5 2 7 7 11 13`; dãy tăng dài nhất `1 2 8 9 10`; số đường chạy bằng `3`; tìm được MSSV `22207056` bằng binary search.
    ]],
    [#label-cell[Nhận xét]],
    [#result-cell[
      Cài đặt đúng trọng tâm của bài tìm kiếm: dùng tuyến tính khi dữ liệu chưa sắp, dùng nhị phân khi đã có thứ tự. Mã có kiểm tra lỗi đọc file, giới hạn số lượng sinh viên và so sánh GPA bằng sai số nhỏ để tránh lỗi số thực.
    ]],
  ))
]

#let bai03() = [
  #report-head(
    "03",
    "Các thuật toán sắp xếp đơn giản",
    [Interchange, Selection, Insertion, Bubble và Quick Sort],
  )
  #result-table((
    [#label-cell[Đề bài]],
    [#result-cell[
      Hoàn thành các hàm sắp xếp cơ bản, đọc mảng từ file input và ghi từng kết quả ra output. Phần nâng cao yêu cầu Selection Sort tăng/giảm có đếm so sánh, Insertion Sort có đo thời gian, và sắp xếp danh sách sinh viên theo GPA, ngày sinh, MSSV hoặc tên.
    ]],
    [#label-cell[Phân tích]],
    [#result-cell[
      Năm thuật toán được đặt trong các hàm độc lập để dễ kiểm thử và so sánh. Interchange, Selection, Insertion và Bubble có độ phức tạp xấu nhất $O(n^2)$, phù hợp mục tiêu minh họa thao tác hoán vị. Quick Sort dùng pivot ở giữa đoạn, phân hoạch hai phía rồi đệ quy.

      Với sinh viên, mỗi khóa sắp xếp có hàm xử lý riêng: GPA dùng số thực, ngày sinh so sánh năm-tháng-ngày, MSSV/tên dùng thứ tự từ điển.
    ]],
    [#label-cell[Cài đặt chính]],
    [#result-cell[
      #text(weight: "bold")[Các hàm trọng tâm:] `interchangesort`, `selectionsort`, `selectionsort_count`, `insertsort`, `bubblesort`, `quicksort`, `bubble_sort_students_by_gpa`, `quick_sort_students_by_birth`.

      ```c
      static long long selectionsort_count(int a[], int n, int ascending) {
        long long comparisons = 0;
        for (int i = 0; i < n - 1; ++i) {
          int selected = i;
          for (int j = i + 1; j < n; ++j) {
            ++comparisons;
            if ((ascending && a[j] < a[selected]) ||
                (!ascending && a[j] > a[selected])) selected = j;
          }
          if (selected != i) swap_int(&a[i], &a[selected]);
        }
        return comparisons;
      }
      ```
    ]],
    [#label-cell[Kiểm chứng]],
    [#result-cell[
      #verify(
        "Bai_03\\src\\bai03.c",
        "gcc -std=c11 -Wall -Wextra -O2 Bai_03\\src\\bai03.c -o Bai_03\\outputs\\bai03.exe",
        "Bai_03\\outputs\\bai03.exe",
        [`interchange.txt`, `selection.txt`, `insertion.txt`, `bubble.txt`, `quick.txt`, `students_by_*.txt`, `run.log`],
      )
      Mảng mẫu có 14 phần tử nên Selection Sort đếm được `91` so sánh, đúng công thức $n(n-1)/2$. Chương trình ghi đủ 5 file sắp xếp mảng và 4 file sắp xếp sinh viên.
    ]],
    [#label-cell[Nhận xét]],
    [#result-cell[
      Bài làm giữ được tính so sánh giữa các thuật toán: cùng một input, nhiều output, mỗi thuật toán có file riêng. Cách này thuận lợi khi giáo viên muốn mở output để kiểm tra nhanh mà không cần chạy lại toàn bộ chương trình.
    ]],
  ))
]

#let bai04() = [
  #report-head(
    "04",
    "Sắp xếp phức tạp hơn",
    [Heap, Shell, Merge, Radix và Natural Merge Sort],
  )
  #result-table((
    [#label-cell[Đề bài]],
    [#result-cell[
      Cài Heap Sort, Shell Sort, Merge Sort dạng phân phối/trộn, Radix Sort, xác định đường chạy tăng và Natural Merge Sort. Phần nâng cao quản lý sinh viên: Heap Sort giảm theo MSSV và Shell Sort tăng theo GPA với dãy khoảng cách dạng Knuth.
    ]],
    [#label-cell[Phân tích]],
    [#result-cell[
      Heap Sort dùng max-heap để đưa phần tử lớn nhất về cuối mảng qua từng lượt. Shell Sort dùng insertion sort có bước nhảy để giảm chi phí dịch chuyển. Merge Sort trong bài được cài theo đúng dạng lặp `k = 1, 2, 4, ...`: tách luân phiên vào hai mảng phụ rồi trộn lại. Radix Sort xử lý lần lượt từng chữ số, còn Natural Merge Sort tận dụng các đường chạy tăng có sẵn.
    ]],
    [#label-cell[Cài đặt chính]],
    [#result-cell[
      #text(weight: "bold")[Các hàm trọng tâm:] `heapify`, `buildHeap`, `heapSort`, `shellSort`, `Distribute`, `Merge`, `MergeSort`, `radixSort`, `print_increasing_runs`, `naturalMergeSort`.

      ```c
      static void heapSort(int arr[], int n) {
        buildHeap(arr, n);
        for (int r = n - 1; r > 0; --r) {
          swap_int(&arr[0], &arr[r]);
          heapify(arr, 0, r - 1);
        }
      }
      ```

      Heap/Merge Sort đạt $O(n log n)$; Radix Sort đạt $O(d n)$ với `d` là số chữ số.
    ]],
    [#label-cell[Kiểm chứng]],
    [#result-cell[
      #verify(
        "Bai_04\\src\\bai04.c",
        "gcc -std=c11 -Wall -Wextra -O2 Bai_04\\src\\bai04.c -o Bai_04\\outputs\\bai04.exe",
        "Bai_04\\outputs\\bai04.exe",
        [`heap.txt`, `shell.txt`, `merge.txt`, `radix.txt`, `natural_merge.txt`, `students_*.txt`, `run.log`],
      )
      Log chạy in được các đường chạy tăng ban đầu và chương trình tạo đủ file kết quả cho 5 hướng sắp xếp mảng cùng 2 hướng sắp xếp sinh viên.
    ]],
    [#label-cell[Nhận xét]],
    [#result-cell[
      Bài này được triển khai theo hướng “đủ thuật toán, đủ file kiểm chứng”. Natural Merge Sort và phần đường chạy giúp liên hệ trực tiếp giữa lý thuyết đường chạy tự nhiên và cài đặt thực tế.
    ]],
  ))
]

#let bai05() = [
  #report-head(
    "05",
    "Danh sách liên kết",
    [Danh sách đơn, danh sách kép và tách sinh viên theo GPA],
  )
  #result-table((
    [#label-cell[Đề bài]],
    [#result-cell[
      Cài đặt danh sách liên kết đơn với `GetNode`, thêm đầu, thêm cuối, tìm node, thêm sau node, in danh sách, xóa đầu và xóa cuối. Phần nâng cao chuyển sang danh sách liên kết kép, đọc/ghi file và tách sinh viên có điểm trung bình dưới 5 sang danh sách thứ hai.
    ]],
    [#label-cell[Phân tích]],
    [#result-cell[
      Danh sách đơn dùng `first` và `last` để thêm đầu/cuối nhanh. Tìm kiếm theo MSSV là duyệt tuyến tính. Khi xóa cuối danh sách đơn, phải đi tới node trước `last`. Với danh sách kép, mỗi node có `prev` và `next`, nên việc tháo một node đang biết địa chỉ khỏi danh sách diễn ra trực tiếp, phù hợp yêu cầu tách sinh viên GPA dưới 5.
    ]],
    [#label-cell[Cài đặt chính]],
    [#result-cell[
      #text(weight: "bold")[Các hàm trọng tâm:] `GetNode`, `AddFirst`, `AddLast`, `SearchNode`, `AddAfter`, `RemoveFirst`, `RemoveLast`, `DReadFile`, `DWriteFile`, `MoveStudentsUnderFive`.

      ```c
      if (p->data.GPA < 5.0f) {
        DRemoveNode(source, p);
        DAddLast(below_five, p);
      }
      ```

      Cách tách này không sao chép lại dữ liệu sinh viên; node được tháo khỏi list nguồn và gắn sang list đích.
    ]],
    [#label-cell[Kiểm chứng]],
    [#result-cell[
      #verify(
        "Bai_05\\src\\bai05.c",
        "gcc -std=c11 -Wall -Wextra -O2 Bai_05\\src\\bai05.c -o Bai_05\\outputs\\bai05.exe",
        "Bai_05\\outputs\\bai05.exe",
        [`gpa_ge_5.txt`, `gpa_lt_5.txt`, `run.log`],
      )
      Kết quả chạy thể hiện danh sách đơn thêm/tìm/xóa đúng. Phần danh sách kép tách được 4 sinh viên GPA >= 5 và 3 sinh viên GPA < 5.
    ]],
    [#label-cell[Nhận xét]],
    [#result-cell[
      Mã bám sát thao tác cơ bản của danh sách liên kết và có xử lý nhất quán `first/last` ở các trường hợp rỗng, một phần tử và nhiều phần tử.
    ]],
  ))
]

#let bai06() = [
  #report-head(
    "06",
    "Sắp xếp trong danh sách liên kết",
    [Sắp xếp bằng đổi data và đổi link],
  )
  #result-table((
    [#label-cell[Đề bài]],
    [#result-cell[
      Cài Interchange Sort, Bubble Sort, Selection Sort, Quick Sort trên danh sách liên kết; đọc danh sách từ file và ghi từng kết quả ra file. Phần nâng cao bổ sung Merge Sort theo GPA và Radix Sort theo MSSV trên phần liên kết.
    ]],
    [#label-cell[Phân tích]],
    [#result-cell[
      Bài làm thể hiện hai chiến lược. Interchange/Bubble Sort hoán vị dữ liệu trong node, dễ hiểu như mảng. Selection/Quick/Merge/Radix Sort ưu tiên thao tác trên liên kết, đúng tinh thần danh sách liên kết vì không cần truy cập ngẫu nhiên.

      Quick Sort chia list thành ba nhóm `less/equal/greater` theo pivot GPA. Merge Sort tách list bằng con trỏ nhanh/chậm rồi trộn hai nửa đã sắp. Radix Sort đưa node vào 10 bucket theo từng chữ số MSSV từ phải sang trái.
    ]],
    [#label-cell[Cài đặt chính]],
    [#result-cell[
      #text(weight: "bold")[Các hàm trọng tâm:] `InterchangeSortLL`, `BubbleSortLL`, `SelectionSortLL`, `QuickSortLL`, `MergeSortLLByGpa`, `RadixSortLLById`, `ReadFile`, `WriteFile`.

      ```c
      less = QuickSortNodes(less, cmp);
      greater = QuickSortNodes(greater, cmp);
      return Concat3(less, equal, greater);
      ```

      Merge Sort trên list đạt $O(n log n)$ và phù hợp hơn mảng vì thao tác trộn chỉ nối node.
    ]],
    [#label-cell[Kiểm chứng]],
    [#result-cell[
      #verify(
        "Bai_06\\src\\bai06.c",
        "gcc -std=c11 -Wall -Wextra -O2 Bai_06\\src\\bai06.c -o Bai_06\\outputs\\bai06.exe",
        "Bai_06\\outputs\\bai06.exe",
        [`interchange_gpa.txt`, `bubble_age.txt`, `selection_age_link.txt`, `quick_gpa_link.txt`, `merge_gpa_link.txt`, `radix_id_link.txt`, `run.log`],
      )
      Log QuickSortLL cho thứ tự GPA tăng từ Do Giang `6.20` đến Le Dung `9.10`, đúng yêu cầu tăng theo điểm trung bình.
    ]],
    [#label-cell[Nhận xét]],
    [#result-cell[
      Phần output được tách theo từng thuật toán nên dễ chấm. Bài làm cũng làm rõ khi nào nên đổi data và khi nào nên đổi link, đây là điểm quan trọng của sắp xếp trên danh sách liên kết.
    ]],
  ))
]

#let bai07() = [
  #report-head(
    "07",
    "Stack và Queue",
    [Cài đặt bằng danh sách liên kết và ứng dụng kiểm tra chuỗi],
  )
  #result-table((
    [#label-cell[Đề bài]],
    [#result-cell[
      Viết các thao tác cơ bản của Stack bằng danh sách liên kết: `Push`, `Pop`, `Empty`, `Top`; viết các thao tác Queue: `EnQueue`, `DeQueue`, `Empty`, `Front`. Phần nâng cao dùng Stack kiểm tra ngoặc đúng và Queue kiểm tra chuỗi palindrome.
    ]],
    [#label-cell[Phân tích]],
    [#result-cell[
      Stack hoạt động theo LIFO nên thêm/xóa ở đầu danh sách là tự nhiên nhất. Queue hoạt động theo FIFO nên cần giữ cả `front` và `rear`; khi lấy phần tử cuối cùng ra, cả hai con trỏ đều phải về `NULL`.

      Kiểm tra ngoặc dùng Stack vì ngoặc đóng phải khớp với ngoặc mở gần nhất. Kiểm tra palindrome dùng Queue để đọc chuỗi theo chiều trái sang phải rồi so sánh với mảng ký tự đã chuẩn hóa theo chiều ngược lại.
    ]],
    [#label-cell[Cài đặt chính]],
    [#result-cell[
      #text(weight: "bold")[Các hàm trọng tâm:] `Push`, `Pop`, `Top`, `EnQueue`, `DeQueue`, `Front`, `is_balanced_parentheses`, `is_palindrome_by_queue`.

      ```c
      if (q->front == NULL) {
        q->rear = NULL;
      }
      ```

      Các thao tác Stack/Queue cơ bản đều đạt $O(1)$; hai bài kiểm tra chuỗi đạt $O(n)$.
    ]],
    [#label-cell[Kiểm chứng]],
    [#result-cell[
      #verify(
        "Bai_07\\src\\bai07.c",
        "gcc -std=c11 -Wall -Wextra -O2 Bai_07\\src\\bai07.c -o Bai_07\\outputs\\bai07.exe",
        "Bai_07\\outputs\\bai07.exe",
        [`Bai_07\outputs\run.log`, `Bai_07\outputs\bai07.exe`],
      )
      Stack pop ra `30 20 10`, Queue dequeue ra `10 20 30`. Biểu thức `{[a + b] * (c + d)}` đúng, `{[(])}` sai; `radar` và `Madam` là palindrome.
    ]],
    [#label-cell[Nhận xét]],
    [#result-cell[
      Bài làm thể hiện rõ bản chất LIFO/FIFO và có ứng dụng thực tế vừa đủ. Các hàm trả mã thành công/thất bại để tránh lỗi khi pop/dequeue từ cấu trúc rỗng.
    ]],
  ))
]

#let bai08() = [
  #report-head(
    "08",
    "Cây nhị phân và cây nhị phân tìm kiếm",
    [Duyệt cây, tìm node và lấy cây con],
  )
  #result-table((
    [#label-cell[Đề bài]],
    [#result-cell[
      Tạo cây nhị phân từ file preorder, duyệt preorder, inorder, postorder. Với cây nhị phân tìm kiếm, tạo cây từ file inorder, duyệt level-order, tìm node có khóa `x`, kiểm tra cây con trái/phải và trả về cây con tương ứng.
    ]],
    [#label-cell[Phân tích]],
    [#result-cell[
      Preorder đơn thuần không đủ thông tin để phục hồi duy nhất một cây nhị phân, nên chương trình dùng sentinel `-1` để biểu diễn node rỗng. Đây là cách tuần tự hóa cây phổ biến và minh bạch.

      Với dãy inorder của BST, chương trình dựng cây cân bằng bằng cách chọn phần tử giữa làm gốc, nửa trái làm cây con trái và nửa phải làm cây con phải. Level-order dùng hàng đợi mảng để duyệt theo từng mức.
    ]],
    [#label-cell[Cài đặt chính]],
    [#result-cell[
      #text(weight: "bold")[Các hàm trọng tâm:] `ReadPreorder`, `createTree`, `Preorder`, `Inorder`, `Postorder`, `createBinaryTree`, `TraversalLevel`, `SearchNode`, `hasLeft`, `hasRight`, `Left`, `Right`.

      ```c
      if (x == -1) return NULL;
      Tree root = NewTNode(x);
      root->left = ReadPreorder(f);
      root->right = ReadPreorder(f);
      ```
    ]],
    [#label-cell[Kiểm chứng]],
    [#result-cell[
      #verify(
        "Bai_08\\src\\bai08.c",
        "gcc -std=c11 -Wall -Wextra -O2 Bai_08\\src\\bai08.c -o Bai_08\\outputs\\bai08.exe",
        "Bai_08\\outputs\\bai08.exe",
        [`tree_preorder.txt`, `bst_inorder.txt`, `run.log`],
      )
      Log chạy: preorder `10 5 2 7 20 15 30`, inorder `2 5 7 10 15 20 30`, postorder `2 7 5 15 30 20 10`, level-order BST `10 5 20 2 7 15 30`.
    ]],
    [#label-cell[Nhận xét]],
    [#result-cell[
      Cài đặt giải thích rõ giả định sentinel, tránh lỗi thường gặp khi chỉ dùng preorder. Phần BST cân bằng giúp cây có chiều cao tốt hơn so với chèn tuần tự vào một dãy đã sắp.
    ]],
  ))
]

#let bai09() = [
  #report-head(
    "09",
    "Ôn tập",
    [Tổng hợp quản lý sinh viên, sort, file và danh sách kép],
  )
  #result-table((
    [#label-cell[Đề bài]],
    [#result-cell[
      Trả lời 20 câu lý thuyết và hoàn thành 8 câu thực hành: quản lý sinh viên có 5 điểm, tìm/cập nhật theo MSSV, Heap Sort và Merge Sort theo điểm trung bình, Radix Sort theo MSSV, tạo/đọc/sắp xếp file 10.000 số nguyên, và sắp xếp danh sách liên kết kép bằng Quick/Merge/Insertion Sort.
    ]],
    [#label-cell[Phân tích]],
    [#result-cell[
      Kiểu `Student` lưu tên, MSSV và mảng 5 điểm. Hàm `average` được dùng chung cho tất cả thuật toán sắp xếp theo điểm trung bình để bảo đảm kết quả nhất quán. Với MSSV gồm chữ số cố định, Radix Sort là lựa chọn hợp lý. Với danh sách liên kết kép, `prev/next` giúp thêm/xóa hai đầu và sắp xếp bằng đổi liên kết thuận tiện hơn.
    ]],
    [#label-cell[Cài đặt chính]],
    [#result-cell[
      #text(weight: "bold")[Các nhóm hàm trọng tâm:] quản lý sinh viên (`read_students`, `find_student_by_id`, `update_name_by_id`), sắp xếp mảng sinh viên (`heap_sort_by_avg`, `merge_sort_by_avg`, `radix_sort_by_id`), file 10.000 số (`create_random_file`, `read_int_file`, `shell_sort_int`) và danh sách kép (`QuickSortDList`, `MergeSortDList`, `InsertionSortDList`).

      ```c
      static float average(Student s) {
        float sum = 0.0f;
        for (int i = 0; i < SUBJECTS; ++i) sum += s.scores[i];
        return sum / SUBJECTS;
      }
      ```
    ]],
    [#label-cell[Lý thuyết]],
    [#result-cell[
      File `Bai_09\ly_thuyet.md` trả lời đủ 20 câu theo dạng ngắn gọn: cài struct sinh viên, nhập/tìm/cập nhật MSSV, Heap/Merge/Radix/Shell Sort, thao tác danh sách kép, thao tác file và so sánh thuật toán. Trọng tâm là liên hệ đúng cấu trúc dữ liệu với yêu cầu xử lý.
    ]],
    [#label-cell[Kiểm chứng]],
    [#result-cell[
      #verify(
        "Bai_09\\src\\bai09.c",
        "gcc -std=c11 -Wall -Wextra -O2 Bai_09\\src\\bai09.c -o Bai_09\\outputs\\bai09.exe",
        "Bai_09\\outputs\\bai09.exe",
        [`students_updated.txt`, `students_heap_avg.txt`, `students_merge_avg.txt`, `students_radix_id.txt`, `random_10000_sorted.txt`, `dlist_*.txt`, `run.log`],
      )
      Chạy thực tế đọc 7 sinh viên, tìm/cập nhật MSSV `22207056`, tạo và sắp xếp đúng `10000` số nguyên, tìm được MSSV `22207033` trong danh sách kép và ghi đủ các file output.
    ]],
    [#label-cell[Nhận xét]],
    [#result-cell[
      Đây là bài tổng hợp nên mã được tổ chức theo nhóm chức năng. Cách tách output theo từng thuật toán giúp đối chiếu kết quả rõ ràng và phù hợp khi nộp kèm toàn bộ thư mục source.
    ]],
  ))
]

#let render-one(no) = {
  if no == "02" {
    bai02()
  } else if no == "03" {
    bai03()
  } else if no == "04" {
    bai04()
  } else if no == "05" {
    bai05()
  } else if no == "06" {
    bai06()
  } else if no == "07" {
    bai07()
  } else if no == "08" {
    bai08()
  } else if no == "09" {
    bai09()
  }
}

#let render-all() = [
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

#if selected == "all" {
  render-all()
} else {
  render-one(selected)
}
