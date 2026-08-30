#import "@preview/codly:1.3.0": *
#import "@preview/codly-languages:0.1.10": *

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
#let date = "13/06/2026"
#let assignment = "Bài tập tuần 1"

#set document(
  title: "Bài tập tuần 1 - Câu 1 và Câu 4",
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
#set text(font: "Times New Roman", size: 12.6pt, lang: "vi")
#set par(
  justify: true,
  leading: 0.96em,
  spacing: 0.72em,
  linebreaks: "optimized",
  justification-limits: (
    spacing: (min: 88%, max: 128%),
    tracking: (min: -0.004em, max: 0.01em),
  ),
)
#set raw(tab-size: 2, theme: none)
#show raw: set text(font: "Consolas", size: 8.8pt)
#show: codly-init.with()
#codly(
  languages: codly-languages,
  number-format: none,
  display-name: true,
  display-icon: true,
  smart-indent: true,
  breakable: true,
  fill: luma(249),
  zebra-fill: none,
  stroke: 0.45pt + luma(205),
  radius: 3pt,
  inset: (x: 8pt, y: 2.5pt),
)

#let center-bold(body) = align(center)[#text(
  weight: "bold",
  size: 13.8pt,
)[#body]]
#let label-cell(body) = [
  #set par(justify: false, leading: 0.86em, spacing: 0.45em)
  #align(center + horizon)[#text(weight: "bold", size: 12pt)[#body]]
]
#let result-cell(body) = [
  #set par(
    justify: true,
    leading: 0.96em,
    spacing: 0.72em,
    linebreaks: "optimized",
    justification-limits: (
      spacing: (min: 88%, max: 128%),
      tracking: (min: -0.004em, max: 0.01em),
    ),
  )
  #body
]
#let key-result(body, pass: false) = block(
  width: 100%,
  breakable: true,
  inset: (x: 2pt, y: 3pt),
)[
  #set par(justify: false)
  #text(size: 14.4pt, weight: "bold")[#body]
]
#let compact-note(body) = block(
  width: 100%,
  breakable: true,
  inset: (x: 7pt, y: 6pt),
  fill: luma(248),
)[
  #set par(justify: false, leading: 0.9em, spacing: 0.45em)
  #body
]
#let info-label(body) = block(
  width: 100%,
  inset: (top: 2.1pt, bottom: 2.1pt),
)[#text(weight: "bold")[#body]]
#let info-value(body) = block(
  width: 100%,
  inset: (top: 2.1pt, bottom: 2.1pt),
)[#body]

#align(center)[
  #text(weight: "bold", size: 16pt)[BÁO CÁO THỰC HÀNH]
  #v(0.14cm)
  #text(weight: "bold", size: 16pt)[
    #upper(assignment): BÀI 01 - ÔN TẬP KỸ THUẬT LẬP TRÌNH
  ]
  #v(0.08cm)
  #text(weight: "bold")[Nội dung báo cáo: Câu 1 và Câu 4]
  #v(0.08cm)
  Giảng viên phụ trách: #teacher
]

#v(0.16cm)

#align(center)[Ngày: #date #h(0.7cm) Giờ: #time]

#v(0.12cm)

#grid(
  columns: (2.05cm, 1fr),
  column-gutter: 0.24cm,
  row-gutter: 0.13cm,
  [#info-label[Sinh viên:]],
  [#info-value[#text(weight: "bold")[#student] - MSSV: #student-id]],

  [#info-label[Học phần:]], [#info-value[#course]],

  [#info-label[Lớp:]], [#info-value[#class-name]],

  [#info-label[Ca học:]], [#info-value[#session - #time, #weekday]],

  [#info-label[Đơn vị:]], [#info-value[#school]],
)

#v(0.14cm)

#table(
  columns: (1.65cm, 1fr),
  stroke: 0.7pt,
  inset: (x: 8pt, y: 8pt),
  align: (center, left),
  table.cell(
    colspan: 2,
    inset: 5pt,
  )[#center-bold[BẢNG KẾT QUẢ]],

  [#label-cell[Đề bài]],
  [#result-cell[
    Báo cáo chỉ trình bày #text(weight: "bold")[Câu 1] và #text(weight: "bold")[Câu 4] của Bài 01.

    #v(0.08cm)
    #text(weight: "bold")[Câu 1 - Đọc/ghi file số nguyên:] đọc danh sách số nguyên từ file văn bản, lưu vào mảng bằng con trỏ, sắp xếp tăng dần, ghi mảng đã sắp xếp ra file khác và in ra màn hình.

    #v(0.08cm)
    #text(weight: "bold")[Câu 4 - Mảng, đệ quy, Quick Sort:] nhập mảng số nguyên, tính tổng phần tử mảng bằng đệ quy, sắp xếp tăng dần bằng Quick Sort và con trỏ, sau đó in mảng đã sắp xếp.
  ]],

  [#label-cell[Câu 1]],
  [#result-cell[
    #text(weight: "bold")[a. Đọc danh sách số nguyên từ file văn bản] \
    Chương trình khai báo con trỏ tập tin `FILE *f` và mở file bằng `fopen(filename, "r")`. Vòng lặp đọc từng số bằng `fscanf`; mỗi lần đọc thành công thì số được đưa vào vùng nhớ động. Cách này phù hợp với file văn bản vì dữ liệu trong `data/numbers.txt` được lưu theo dạng các số cách nhau bởi khoảng trắng.

    ```c
    while (fscanf(f, "%d", &x) == 1) {
      a[count++] = x;
    }
    ```

    #v(0.1cm)
    #text(weight: "bold")[b. Lưu các số nguyên vào mảng sử dụng con trỏ] \
    Mảng số nguyên được cấp phát động bằng `malloc`, biến `a` là con trỏ trỏ tới phần tử đầu tiên của vùng nhớ. Khi số lượng phần tử vượt quá sức chứa hiện tại, chương trình dùng `realloc` để mở rộng vùng nhớ. Tham số `int **out` được dùng để trả lại địa chỉ mảng cho hàm gọi, còn `int *n` trả lại số phần tử thật sự đọc được.

    ```c
    int *a = (int *)malloc((size_t)capacity * sizeof(int));
    ...
    int *tmp = (int *)realloc(a, (size_t)capacity * sizeof(int));
    ...
    *out = a;
    *n = count;
    ```

    #v(0.1cm)
    #text(weight: "bold")[c. Sắp xếp mảng theo thứ tự tăng dần] \
    Sau khi đọc xong, hàm gọi `quick_sort_int(a, a + n - 1)`. Hai đối số truyền vào là con trỏ tới phần tử đầu và phần tử cuối của mảng. Thuật toán chọn chốt ở giữa, dịch con trỏ trái sang phải khi giá trị nhỏ hơn chốt, dịch con trỏ phải sang trái khi giá trị lớn hơn chốt, rồi hoán đổi hai phần tử sai vị trí. Sau bước chia, hàm tiếp tục sắp xếp hai đoạn con.

    #compact-note[
      Trong bài này, thứ tự tăng dần được kiểm tra bằng dữ liệu: \
      `15 7 3 9 1 12 5 5 20 0 -4 8` \
      Kết quả sau sắp xếp: \
      `-4 0 1 3 5 5 7 8 9 12 15 20`
    ]

    #v(0.1cm)
    #text(weight: "bold")[d. Ghi mảng đã sắp xếp vào file khác] \
    Kết quả được ghi vào `outputs/numbers_sorted.txt`.

    #v(0.1cm)
    #text(weight: "bold")[e. In mảng đã sắp xếp ra màn hình] \
    Khi chạy chương trình, màn hình hiển thị: `Mang sau sap xep: -4 0 1 3 5 5 7 8 9 12 15 20`.
  ]],

  [#label-cell[Câu 4]],
  [#result-cell[
    #text(weight: "bold")[a. Nhập mảng số nguyên từ bàn phím] \
    Chương trình đọc số phần tử `n`, cấp phát động mảng qua con trỏ `a`, rồi nhập lần lượt từng phần tử. Điều kiện `n <= 0` và kết quả `malloc` được kiểm tra trước khi tiếp tục xử lý.

    ```c
    int n;
    scanf("%d", &n);
    if (n <= 0) return;
    int *a = (int *)malloc((size_t)n * sizeof(int));
    if (a == NULL) return;
    for (int i = 0; i < n; ++i) {
      scanf("%d", a + i);
    }
    ```

    Trong phần kiểm chứng của báo cáo, mảng mẫu `{9, 4, 8, 1, 3, 7}` được dùng để đối chiếu kết quả. Sau khi mảng đã nằm trong bộ nhớ, cách tính tổng đệ quy và Quick Sort bằng con trỏ không thay đổi.

    #v(0.1cm)
    #text(weight: "bold")[b. Sử dụng đệ quy để tính tổng mảng] \
    Hàm `recursive_array_sum` chia bài toán tổng mảng thành hai phần: lấy phần tử đầu tiên và cộng với tổng của phần còn lại. Điều kiện dừng là khi số phần tử còn lại `n <= 0`, hàm trả về `0`. Mỗi lời gọi mới truyền con trỏ `a + 1`, tức là bỏ qua phần tử đầu hiện tại và chuyển sang phần tử kế tiếp.

    ```c
    static long long recursive_array_sum(const int *a, int n) {
      if (n <= 0) {
        return 0;
      }
      return a[0] + recursive_array_sum(a + 1, n - 1);
    }
    ```

    Công thức xử lý là:
    $ S(a, n) = a_0 + S(a + 1, n - 1) $
    với điều kiện dừng:
    $ S(a, 0) = 0 $

    Với mảng kiểm thử `{9, 4, 8, 1, 3, 7}`, kết quả:
    #key-result[$ S = 9 + 4 + 8 + 1 + 3 + 7 = 32 $]

    #v(0.1cm)
    #text(weight: "bold")[c. Sử dụng con trỏ để sắp xếp dạng Quick Sort] \
    Hàm `quick_sort_int` không cần chỉ số mảng trong bước phân hoạch chính. Hai con trỏ `left` và `right` xác định đoạn cần sắp xếp; hai con trỏ chạy `i` và `j` lần lượt quét từ trái và phải. Giá trị chốt được lấy bằng phép toán con trỏ `*(left + (right - left) / 2)`, tức là phần tử giữa đoạn.

    ```c
    int *i = left;
    int *j = right;
    int pivot = *(left + (right - left) / 2);

    while (*i < pivot) {
      ++i;
    }
    while (*j > pivot) {
      --j;
    }
    ```

    Khi `i <= j`, chương trình gọi `swap_int(i, j)`. Vì `i` và `j` là địa chỉ của hai phần tử trong mảng, hàm hoán đổi trực tiếp giá trị ở hai ô nhớ đó. Sau mỗi lần đổi, `++i` và `--j` làm hai con trỏ tiến vào giữa mảng. Cuối cùng, Quick Sort gọi đệ quy cho hai đoạn còn lại: `quick_sort_int(left, j)` và `quick_sort_int(i, right)`.

    #compact-note[
      #text(weight: "bold")[d. In mảng đã sắp xếp] \
      Kết quả chạy Câu 4 trong chương trình kiểm thử: \
      Tổng mảng = `32` \
      Mảng sau Quick Sort = `1 3 4 7 8 9`
    ]
  ]],
)
