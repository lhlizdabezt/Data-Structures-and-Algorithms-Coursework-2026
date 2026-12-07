#import "@preview/codly:1.3.0": *
#import "@preview/codly-languages:0.1.10": *

#let faculty = "Khoa Điện Tử Viễn Thông"
#let course = "Thực hành Cấu trúc dữ liệu và giải thuật"
#let class-name = "24DTV_DKD2"
#let teacher = "ThS. Trần Tuấn Kiệt"
#let time = "12g50"
#let weekday = "Thứ bảy"
#let student = "Lương Hải Long"
#let school = "Trường Đại học Khoa học Tự nhiên - ĐHQG TP.HCM"
#let report-date = "20/06/2026"
#let body-leading = 0.86em
#let body-spacing = 0.50em

#set document(
  title: "Bài 02 - Các thuật toán tìm kiếm",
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
      [#align(left)[#student]],
      [#align(right)[#counter(page).display()]],
    )
  ],
)
#set text(
  font: "Times New Roman",
  size: 12.6pt,
  lang: "vi",
  top-edge: 0.8em,
  bottom-edge: -0.2em,
)
#set par(
  justify: true,
  leading: body-leading,
  spacing: body-spacing,
  linebreaks: "optimized",
  justification-limits: (
    spacing: (min: 88%, max: 128%),
    tracking: (min: -0.004em, max: 0.01em),
  ),
)
#set raw(tab-size: 2, theme: none)
#show raw: set text(font: "Consolas", size: 8.5pt)
#show raw.where(block: false): box.with(
  fill: luma(244),
  stroke: 0.35pt + luma(220),
  inset: (x: 3pt, y: 1pt),
  outset: (y: 2pt),
  radius: 3pt,
)
#show: codly-init.with()
#codly(
  languages: codly-languages,
  number-format: none,
  display-name: true,
  display-icon: true,
  smart-indent: true,
  breakable: true,
  fill: luma(250),
  zebra-fill: none,
  stroke: 0.55pt + rgb("#777777"),
  radius: 4pt,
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
    first-line-indent: (amount: 0.72cm, all: true),
    leading: body-leading,
    spacing: body-spacing,
    linebreaks: "optimized",
    justification-limits: (
      spacing: (min: 88%, max: 128%),
      tracking: (min: -0.004em, max: 0.01em),
    ),
  )
  #body
]
#let entry-title(body) = block(
  width: 100%,
  breakable: false,
  inset: (bottom: 2pt),
)[
  #set par(
    first-line-indent: 0pt,
    justify: false,
    leading: 0.82em,
    spacing: 0pt,
  )
  #text(size: 13pt, weight: "bold")[#body]
]
#let callout(title, body) = block(
  width: 100%,
  breakable: true,
  inset: 8pt,
  fill: rgb("#f7f7f7"),
  stroke: 0.55pt + rgb("#777777"),
  radius: 4pt,
)[
  #set par(
    first-line-indent: 0pt,
    justify: true,
    leading: body-leading,
    spacing: 0.25em,
  )
  #text(weight: "bold")[#title]
  #v(0.04cm)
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
  #text(weight: "bold", size: 16pt)[BÀI 02 - CÁC THUẬT TOÁN TÌM KIẾM]
  #v(0.08cm)
  #text(weight: "bold")[Nội dung báo cáo: Bài bắt buộc số 3 và bài tập nâng cao]
  #v(0.08cm)
  Giảng viên phụ trách: #teacher
]

#v(0.16cm)
#align(center)[Ngày: #report-date #h(0.7cm) Giờ: #time]
#v(0.12cm)

#grid(
  columns: (2.05cm, 1fr),
  column-gutter: 0.24cm,
  row-gutter: 0.13cm,
  [#info-label[Sinh viên:]],
  [#info-value[#text(weight: "bold")[#student]]],

  [#info-label[Học phần:]], [#info-value[#course]],
  [#info-label[Lớp:]], [#info-value[#class-name]],
  [#info-label[Ca học:]], [#info-value[12 giờ 50, chiều #weekday]],
  [#info-label[Đơn vị:]], [#info-value[#school]],
)

#v(0.14cm)

#table(
  columns: (1.65cm, 1fr),
  stroke: 0.7pt,
  inset: (x: 8pt, y: 7pt),
  align: (center, left),
  table.cell(colspan: 2, inset: 5pt)[#center-bold[BẢNG KẾT QUẢ]],

  [#label-cell[Đề bài]],
  [#result-cell[
    #set par(first-line-indent: 0pt)
    #text(weight: "bold")[Bài tập bắt buộc số 3:] viết hàm đếm số đường chạy của mảng một chiều `a` có `n` phần tử.

    #text(weight: "bold")[Bài tập nâng cao:] khai báo dữ liệu sinh viên, đọc danh sách từ `input.txt`, tìm ngày sinh nhỏ nhất, tìm theo điểm trung bình và tìm MSSV bằng thuật toán tìm kiếm nhị phân.
  ]],

  [#label-cell[BT 3]],
  [#result-cell[
    #entry-title[Đếm số đường chạy]

    Một đường chạy là một đoạn liên tiếp tối đại có giá trị không giảm. Mảng rỗng có 0 đường chạy. Nếu mảng có phần tử, số đường chạy ban đầu là 1. Mỗi vị trí thỏa `a[i] < a[i-1]` là điểm bắt đầu của một đường mới. Hai giá trị bằng nhau vẫn nằm trong cùng đường chạy.

    ```c
    int count_runs(const int a[], int n) {
      if (n <= 0) {
        return 0;
      }

      int runs = 1;
      for (int i = 1; i < n; ++i) {
        if (a[i] < a[i - 1]) {
          ++runs;
        }
      }
      return runs;
    }
    ```

    Mảng mẫu được chia thành ba đường chạy:

    $ (3, 4, 5) | (1, 2, 8, 9, 10) | (6, 7, 7, 11, 13) $

    Hàm duyệt đúng một lần nên thời gian xử lý là $O(n)$ và bộ nhớ phụ là $O(1)$.
  ]],

  [#label-cell[Câu 1]],
  [#result-cell[
    #entry-title[Đọc mảng sinh viên từ `input.txt`]

    ```c
    typedef struct {
      unsigned int day, month, year;
    } Date;
    typedef struct {
      Date birth;
      char student_id[11];
      char full_name[21];
      float gpa;
    } Student;
    ```

    Mảng `student_id` có 11 ô nhớ để chứa tối đa 10 chữ số và ký tự kết thúc chuỗi `\0`. `full_name` có 21 ô nhớ vì đề cho tối đa 20 ký tự họ tên.

    #callout[Quy ước lưu một sinh viên][
      `dd/mm/yyyy;MSSV;Họ và tên;Điểm trung bình` \
      Ví dụ: `01/02/2004;10000001;Student One;8.25`
    ]

    Dấu chấm phẩy và ký tự xuống dòng là quy ước được chọn cho bài này, không phải định dạng bắt buộc duy nhất. Có thể dùng dấu phẩy, dấu `$` hoặc ghi nhiều sinh viên trên cùng một dòng, nhưng hàm đọc phải dùng đúng dấu phân cách và đúng thứ tự trường đã chọn. Ở đây, mỗi dòng chứa một sinh viên để dễ đọc và dễ kiểm tra dữ liệu.

    ```c
    int read_students(const char filename[], Student students[], int capacity) {
      FILE *file = fopen(filename, "r");
      if (file == NULL) {
        return -1;
      }

      char line[256];
      int count = 0;
      while (count < capacity && fgets(line, sizeof(line), file) != NULL) {
        Student s;
        int fields = sscanf(
          line,
          "%u/%u/%u;%10[^;];%20[^;];%f",
          &s.birth.day, &s.birth.month, &s.birth.year,
          s.student_id, s.full_name, &s.gpa
        );
        if (fields != 6) {
          fclose(file);
          return -1;
        }
        students[count++] = s;
      }

      fclose(file);
      return count;
    }
    ```

    Hàm đọc lần lượt từ đầu đến cuối file. Mỗi lần `fgets` lấy đúng một dòng, sau đó `sscanf` tách dòng đó theo thứ tự ngày sinh, MSSV, họ tên và điểm trung bình. Bản ghi chỉ được đưa vào mảng khi đọc đủ sáu thành phần: ngày, tháng, năm, MSSV, họ tên và điểm. Nếu quy ước lưu thay đổi thì mẫu đọc cũng phải thay đổi tương ứng.
  ]],

  [#label-cell[Câu 2]],
  [#result-cell[
    #entry-title[Tìm sinh viên có ngày sinh nhỏ nhất]

    Sau Câu 1, dữ liệu đã nằm trong mảng `Student` ở bộ nhớ. Thuật toán được chọn là #text(weight: "bold")[tìm phần tử nhỏ nhất bằng duyệt tuyến tính]. Ngày sinh nhỏ nhất là giá trị ngày tháng năm nhỏ nhất, không phải người ít tuổi nhất và cũng không phải người có riêng giá trị `day` nhỏ nhất.

    Hai ngày được so sánh theo thứ tự năm, tháng, rồi ngày. Cách so sánh này tương đương với việc tạo khóa số `year * 10000 + month * 100 + day`; khóa nhỏ hơn biểu diễn ngày sinh sớm hơn.

    ```c
    int compare_date(Date a, Date b) {
      if (a.year != b.year) return a.year < b.year ? -1 : 1;
      if (a.month != b.month) return a.month < b.month ? -1 : 1;
      if (a.day != b.day) return a.day < b.day ? -1 : 1;
      return 0;
    }

    int find_earliest_birth(const Student students[], int n) {
      if (n <= 0) return -1;

      int min_index = 0;
      for (int i = 1; i < n; ++i) {
        if (compare_date(students[i].birth,
                         students[min_index].birth) < 0) {
          min_index = i;
        }
      }
      return min_index;
    }
    ```

    Sinh viên đầu tiên được chọn làm mốc. Mỗi sinh viên còn lại được so sánh với mốc hiện tại; nếu có ngày sinh nhỏ hơn thì cập nhật vị trí mốc. Cách này mất $O(n)$ thời gian và $O(1)$ bộ nhớ phụ. Câu 2 không cần sắp xếp toàn bộ mảng; bước sắp xếp được thực hiện ở Câu 4 để thỏa tiền điều kiện của tìm kiếm nhị phân. Với dữ liệu tổng hợp đi kèm bản công khai, kết quả là `Student Five`, mã `10000005`, ngày sinh `09/11/2001`.
  ]],

  [#label-cell[Câu 3]],
  [#result-cell[
    #entry-title[Tìm sinh viên theo điểm trung bình]

    Danh sách chưa được sắp theo điểm và có thể có nhiều sinh viên cùng điểm. Vì vậy, #text(weight: "bold")[tìm kiếm tuyến tính] được dùng để kiểm tra toàn bộ mảng và in tất cả kết quả khớp. Hai số thực được xem là bằng nhau khi độ lệch nhỏ hơn `0.001`.

    ```c
    void find_students_by_gpa(const Student students[], int n, float target) {
      const float epsilon = 0.001f;
      for (int i = 0; i < n; ++i) {
        float difference = students[i].gpa - target;
        if (difference < 0) {
          difference = -difference;
        }
        if (difference < epsilon) {
          print_student(&students[i]);
        }
      }
    }
    ```

    Khi nhập `7.50`, kết quả gồm `Student Two` và `Student Six`. Thời gian tìm kiếm là $O(n)$.
  ]],

  [#label-cell[Câu 4]],
  [#result-cell[
    #entry-title[Tìm MSSV bằng tìm kiếm nhị phân]

    #callout[Tiền điều kiện][
      Tìm kiếm nhị phân chỉ đúng khi mảng đã được sắp theo cùng khóa dùng để tìm.
    ]

    Bài này chọn #text(weight: "bold")[Insertion Sort] để sắp tăng theo MSSV. Thuật toán phù hợp với mảng dữ liệu nhỏ của bài thực hành và đã được học ở phần sắp xếp. Cả bước sắp xếp lẫn bước tìm kiếm đều dùng `strcmp`, nên thứ tự dữ liệu và quy tắc so sánh hoàn toàn nhất quán. Các MSSV trong dữ liệu có cùng độ dài, vì vậy thứ tự chuỗi cũng trùng với thứ tự các chữ số.

    ```c
    void insertion_sort_by_student_id(Student students[], int n) {
      for (int i = 1; i < n; ++i) {
        Student key = students[i];
        int j = i - 1;

        while (j >= 0 &&
               strcmp(students[j].student_id, key.student_id) > 0) {
          students[j + 1] = students[j];
          --j;
        }
        students[j + 1] = key;
      }
    }

    int binary_search_student_id(const Student students[], int n,
                                 const char target[]) {
      int left = 0;
      int right = n - 1;

      while (left <= right) {
        int middle = left + (right - left) / 2;
        int order = strcmp(students[middle].student_id, target);

        if (order == 0) return middle;
        if (order < 0) left = middle + 1;
        else right = middle - 1;
      }
      return -1;
    }

    int find_student_by_id(Student students[], int n,
                           const char target[]) {
      insertion_sort_by_student_id(students, n);
      return binary_search_student_id(students, n, target);
    }
    ```

    Giai đoạn tiền xử lý dùng Insertion Sort, có độ phức tạp $O(n^2)$. Sau khi mảng đã sắp tăng theo MSSV, mỗi lần tìm bằng binary search mất $O(log n)$. Nếu cần tìm nhiều MSSV, mảng chỉ phải sắp xếp một lần rồi có thể dùng lại cho các lần tìm sau. Với mã mẫu `10000002`, kết quả trả về bản ghi `Student Two`.
  ]],
)
