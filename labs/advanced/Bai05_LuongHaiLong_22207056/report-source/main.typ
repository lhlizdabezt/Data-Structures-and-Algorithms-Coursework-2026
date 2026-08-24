#import "@preview/codly:1.3.0": *
#import "@preview/codly-languages:0.1.10": *

#let faculty = "Khoa Điện tử - Viễn thông"
#let course = "Thực hành Cấu trúc dữ liệu và giải thuật"
#let class-name = "24DTV_DKD2"
#let teacher = "ThS. Trần Tuấn Kiệt"
#let student = "Lương Hải Long"
#let student-id = "22207056"
#let school = "Trường Đại học Khoa học Tự nhiên, ĐHQG TP.HCM"
#let report-date = "11/07/2026"
#let body-leading = 0.86em
#let body-spacing = 0.48em
#let source-file = "Bai05_LuongHaiLong_22207056.cpp"

#set document(
  title: "Bài 05 - Danh sách liên kết",
  author: student,
)
#set page(
  paper: "a4",
  margin: (top: 1.3cm, bottom: 1.55cm, left: 1.55cm, right: 1.55cm),
  header: [
    #set text(size: 9.2pt, style: "italic")
    #grid(
      columns: (1fr, 1fr),
      [#align(left)[#faculty]], [#align(right)[#course]],
    )
  ],
  footer: context [
    #set text(size: 9.2pt, style: "italic")
    #grid(
      columns: (1fr, 1fr),
      [#align(left)[MSSV: #student-id]],
      [#align(right)[#counter(page).display()]],
    )
  ],
)
#set text(
  font: "Times New Roman",
  size: 12.4pt,
  lang: "vi",
  top-edge: 0.8em,
  bottom-edge: -0.2em,
)
#set par(
  justify: true,
  leading: body-leading,
  spacing: body-spacing,
  first-line-indent: (amount: 1cm, all: true),
  linebreaks: "optimized",
  justification-limits: (
    spacing: (min: 88%, max: 128%),
    tracking: (min: -0.004em, max: 0.01em),
  ),
)
#set raw(tab-size: 2, theme: none)
#let accent-embed = rgb("#0028d9")
#show raw: set text(font: "Consolas", size: 8.3pt)
#show raw.where(block: false): set text(fill: accent-embed)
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
#show figure: set block(breakable: true)
#set figure(numbering: "1")
#set figure.caption(separator: [: ])
#show figure.caption: c => [
  #context text(weight: "bold", size: 10.7pt)[
    #c.supplement #c.counter.display(c.numbering)
  ]
  #c.separator #c.body
  #v(0.22cm)
]
#show heading.where(level: 1): it => block(
  width: 100%,
  above: 0.18cm,
  below: 0.10cm,
)[
  #set text(size: 14pt, weight: "bold")
  #it.body
]
#show heading.where(level: 2): it => block(
  width: 100%,
  above: 0.14cm,
  below: 0.08cm,
)[
  #set text(size: 12.5pt, weight: "bold")
  #it.body
]

#let info-label(body) = text(weight: "bold")[#body]
#let cell(body) = [
  #set par(
    first-line-indent: 0pt,
    justify: false,
    leading: 0.86em,
    spacing: 0.22em,
  )
  #body
]
#let head(body) = [
  #set par(first-line-indent: 0pt, justify: false)
  #text(weight: "bold")[#body]
]
#let compact-table(body, size: 10.6pt) = block(
  width: 100%,
  breakable: true,
)[
  #set text(size: size)
  #show raw: set text(font: "Consolas", size: size)
  #set par(
    first-line-indent: 0pt,
    justify: false,
    leading: 0.86em,
    spacing: 0.2em,
  )
  #body
]

#align(center)[
  #text(weight: "bold", size: 16pt)[BÁO CÁO THỰC HÀNH]
  #v(0.12cm)
  #text(weight: "bold", size: 16pt)[BÀI 05 - DANH SÁCH LIÊN KẾT]
  #v(0.08cm)
  #text(weight: "bold")[Nội dung: Bài tập bắt buộc và Bài tập nâng cao 3]
  #v(0.08cm)
  Giảng viên phụ trách: #teacher
]

#v(0.16cm)

#grid(
  columns: (2.25cm, 1fr),
  column-gutter: 0.2cm,
  row-gutter: 0.10cm,
  [#info-label[Sinh viên:]],
  [#text(weight: "bold")[#student] - MSSV: #student-id],

  [#info-label[Học phần:]], [#course],
  [#info-label[Lớp:]], [#class-name],
  [#info-label[Đơn vị:]], [#school],
  [#info-label[Ngày làm:]], [#report-date],
)

= Phạm vi thực hiện

Tệp mã nguồn #raw(source-file) hoàn thành các hàm của phần bắt buộc bằng danh sách liên kết đơn. Bài tập nâng cao 3 cũng dùng hai danh sách liên kết đơn: một danh sách nguồn và một danh sách nhận các sinh viên có GPA dưới 5. Dữ liệu được tạo trực tiếp trong `main`, phù hợp với lời dặn trên lớp rằng bài này không bắt buộc đọc tệp khi đề mục đang thực hiện không yêu cầu thao tác đó.

@tbl:requirements đối chiếu các yêu cầu cần nộp với luồng chạy đã kiểm tra. Các trạng thái trong báo cáo lấy từ lần chạy cùng bộ dữ liệu được khai báo trong `main`; transcript đầy đủ của lần chạy được lưu ở `outputs/run.log`.

#figure(
  compact-table[
    #table(
      columns: (3.65cm, 8.0cm, 5.75cm),
      stroke: 0.55pt,
      inset: (x: 4.5pt, y: 3.8pt),
      align: (left, left, left),
      table.header(
        head([Yêu cầu]),
        head([Cài đặt và lời gọi trong main]),
        head([Kết quả được trình bày]),
      ),
      cell([Khởi tạo, tạo node, thêm, tìm, duyệt và xóa trong danh sách đơn]),
      cell([
        `NODE` chỉ có `link`; `LIST` giữ `first`, `last`. `main` gọi `InitList`, `GetNode`, `AddFirst`, `AddLast`, `SearchNode`, `AddAfter`, `PrintList`, `RemoveFirst`, `RemoveLast` và `ClearList`.
      ]),
      cell(
        [Các mốc [1] đến [14] ghi danh sách rỗng ban đầu và trạng thái sau từng thao tác.],
      ),
      cell([Xóa node sau q theo phần lý thuyết]),
      cell(
        [`RemoveAfter` được gọi ở mốc [10] sau khi `SearchNode` trả về node q có MSSV `22207022`.],
      ),
      cell(
        [Node `22207099` bị tháo; chuỗi từ `first` đến `last` được in lại ngay sau lời gọi.],
      ),
      cell([Nâng cao 3: lọc sinh viên có GPA dưới 5]),
      cell([
        `MoveStudentsBelowFive` duyệt danh sách nguồn, tháo chính node thỏa điều kiện và nối node đó vào cuối danh sách thứ hai.
      ]),
      cell(
        [Bảy lần thêm được in tại các mốc [16]–[22]; mốc [23] in hai danh sách sau lọc.],
      ),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Đối chiếu yêu cầu Bài 05 với luồng thực thi và đầu ra đã kiểm tra],
) <tbl:requirements>

= Dữ liệu, khóa tìm kiếm và luồng của main

Mỗi sinh viên gồm họ tên, ngày sinh, MSSV và GPA. MSSV trong dữ liệu có tám chữ số nên mã nguồn khai báo `char studentID[9]`: tám byte cho chữ số và một byte cho ký tự kết thúc chuỗi `\0`. Họ tên được giữ nguyên để in kết quả; không dùng làm khóa tìm kiếm.

`SearchNode` so MSSV bằng `strcmp`. Hàm này trả về `0` khi từng ký tự của hai chuỗi, kể cả vị trí kết thúc `\0`, giống nhau. Vì vậy `22207011` chỉ khớp với đúng chuỗi `22207011`; chương trình không chuyển MSSV sang số nguyên và không so sánh tên sinh viên.

@lst:main-flow trích các lời gọi đặt trực tiếp trong `main`. Sau mỗi lời gọi làm thay đổi danh sách, `main` gọi `PrintList` để in trạng thái hiện thời. Với lời gọi tìm kiếm, `main` in kết quả tìm thấy trước khi dùng node q ở thao tác kế tiếp.

#figure(
  raw(read("listings/main_flow.cpp"), block: true, lang: "cpp"),
  kind: "code",
  supplement: [Đoạn mã],
  caption: [Các lời gọi trực tiếp trong main cho phần bắt buộc và Nâng cao 3],
) <lst:main-flow>

= Flow phần bắt buộc: danh sách liên kết đơn

`main` tạo năm record riêng cho phần bắt buộc. Sau `InitList`, cả `first` và `last` đều rỗng. Các mốc [2]–[8] lần lượt minh họa thêm đầu, thêm cuối, chèn sau node giữa và chèn sau node cuối. @fig:singly-tail cho thấy trạng thái ngay sau mốc [8]: node `22207077` đứng sau node cuối cũ `22207099`, vì thế `last` đổi sang `22207077`.

#figure(
  align(center)[
    #set text(font: "Consolas", size: 8.7pt)
    #raw(
      "first\n  |\n  v\n[22207056] -> [22207011] -> [22207022] -> [22207099] -> [22207077] -> NULL\n                                                                     ^\n                                                                     |\n                                                                    last",
      block: true,
    )
  ],
  kind: "diagram",
  supplement: [Hình],
  caption: [Danh sách đơn sau khi chèn 22207077 sau node q là 22207099],
) <fig:singly-tail>

@tbl:singly-trace ghi trạng thái sau từng lời gọi liên quan trong phần bắt buộc. Các chuỗi node được ghi theo chiều `first` đến `last`, đúng thứ tự mà `PrintList` duyệt qua `link`. Những mốc tìm kiếm không đổi liên kết, nhưng tạo ra node q hoặc `found` cho lời gọi tiếp theo.

#figure(
  compact-table(size: 10.2pt)[
    #table(
      columns: (2.85cm, 9.15cm, 5.55cm),
      stroke: 0.5pt,
      inset: (x: 4pt, y: 2.5pt),
      align: (left, left, left),
      table.header(
        head([Mốc gọi hàm]),
        head([Chuỗi node từ first đến last sau lời gọi]),
        head([Kết quả hoặc thay đổi liên kết]),
      ),
      cell([1. InitList]), cell([rỗng]), cell([first = last = NULL.]),
      cell([2. AddFirst]), cell([22207011]), cell([first = last = 22207011.]),
      cell([3. AddLast]),
      cell([22207011 -> 22207099]),
      cell([22207011.link = 22207099; last = 22207099.]),
      cell([4. AddFirst]),
      cell([22207056 -> 22207011 -> 22207099]),
      cell([22207056.link = 22207011; first = 22207056.]),
      cell([5. SearchNode]), cell([không đổi]), cell([q = 22207011.]),
      cell([6. AddAfter]),
      cell([22207056 -> 22207011 -> 22207022 -> 22207099]),
      cell([22207022.link = 22207099; q.link = 22207022.]),
      cell([7. SearchNode]), cell([không đổi]), cell([q = 22207099.]),
      cell([8. AddAfter]),
      cell([22207056 -> 22207011 -> 22207022 -> 22207099 -> 22207077]),
      cell([q.link = 22207077; last = 22207077.]),
      cell([9. SearchNode]), cell([không đổi]), cell([q = 22207022.]),
      cell([10. RemoveAfter]),
      cell([22207056 -> 22207011 -> 22207022 -> 22207077]),
      cell([Xóa 22207099; 22207022.link = 22207077; last không đổi.]),
      cell([11. SearchNode]),
      cell([không đổi]),
      cell([found = 22207011; in record Nguyễn An.]),
      cell([12. RemoveFirst]),
      cell([22207011 -> 22207022 -> 22207077]),
      cell([Xóa 22207056; first = 22207011.]),
      cell([13. RemoveLast]),
      cell([22207011 -> 22207022]),
      cell([Xóa 22207077; last = 22207022; last.link = NULL.]),
      cell([14. ClearList]),
      cell([rỗng]),
      cell([Lặp RemoveFirst; cuối cùng first = last = NULL.]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Trạng thái danh sách đơn sau từng lời gọi liên quan trong main],
) <tbl:singly-trace>

Ở mốc [9], `SearchNode` trả về node `22207022`. Mốc [10] gọi `RemoveAfter(singlyList, q)`, nên node ngay sau q là `22207099` bị tháo khỏi danh sách. `22207022` nối trực tiếp với `22207077`; node cuối vẫn là `22207077`. Đầu ra thực tế tại mốc [10] là `22207056 -> 22207011 -> 22207022 -> 22207077 -> NULL`, đúng như @tbl:singly-trace.

@lst:remove-after là hàm dùng cho mốc [10]. Việc xóa được thực hiện sau khi đã có node q từ mốc [9], nên không cần tìm lại q trong lời gọi xóa.

#figure(
  raw(read("listings/remove_after.cpp"), block: true, lang: "cpp"),
  kind: "code",
  supplement: [Đoạn mã],
  caption: [Hàm xóa node đứng ngay sau q trong danh sách liên kết đơn],
) <lst:remove-after>

== Tìm node bằng MSSV

Ở mốc [5], danh sách đang có thứ tự `22207056 -> 22207011 -> 22207099`. `SearchNode` duyệt từ `first`: lần so sánh đầu tiên với `22207056` không bằng, lần thứ hai với `22207011` cho giá trị `0` từ `strcmp`, nên trả về node Nguyễn An. Mốc [6] dùng chính node đó làm q để chèn `22207022` vào đúng vị trí sau Nguyễn An. @lst:search ghi lại phép tìm theo quy tắc chuỗi này.

#figure(
  raw(read("listings/search_node.cpp"), block: true, lang: "cpp"),
  kind: "code",
  supplement: [Đoạn mã],
  caption: [Hàm tìm node bằng phép so sánh chính xác chuỗi MSSV],
) <lst:search>

= Nâng cao 3: lọc GPA dưới 5 bằng hai danh sách đơn

Phần nâng cao khởi tạo hai danh sách đơn rỗng trong `main`: `allStudents` là danh sách nguồn, `belowFive` là danh sách thứ hai. Bảy record ở @tbl:advanced-input được tạo trực tiếp bằng `CreateStudent`, sau đó lần lượt đưa vào cuối danh sách nguồn. Cả hai danh sách dùng cấu trúc `NODE` và liên kết `link`.

#figure(
  compact-table(size: 10.6pt)[
    #table(
      columns: (2.25cm, 5.65cm, 3.3cm, 3.1cm, 3.1cm),
      stroke: 0.5pt,
      inset: (x: 3.8pt, y: 3.2pt),
      align: (center, left, center, center, center),
      table.header(
        head([MSSV]),
        head([Họ và tên]),
        head([Ngày sinh]),
        head([GPA]),
        head([Điều kiện]),
      ),
      cell([22207056]),
      cell([Luong Hai Long]),
      cell([20/07/2004]),
      cell([8.20]),
      cell([>= 5]),
      cell([22207011]),
      cell([Nguyen An]),
      cell([02/01/2003]),
      cell([4.40]),
      cell([< 5]),
      cell([22207099]),
      cell([Tran Binh]),
      cell([15/09/2004]),
      cell([8.90]),
      cell([>= 5]),
      cell([22207022]),
      cell([Pham Chi]),
      cell([30/12/2002]),
      cell([3.90]),
      cell([< 5]),
      cell([22207077]),
      cell([Le Dung]),
      cell([05/05/2005]),
      cell([9.10]),
      cell([>= 5]),
      cell([22207033]),
      cell([Hoang Em]),
      cell([12/03/2004]),
      cell([7.80]),
      cell([>= 5]),
      cell([22207044]),
      cell([Do Giang]),
      cell([01/01/2004]),
      cell([4.95]),
      cell([< 5]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Bảy sinh viên được tạo trực tiếp trong main cho Nâng cao 3],
) <tbl:advanced-input>

@tbl:advanced-build trình bày kết quả tại từng mốc [15]–[22]. Sau mỗi `AddLast`, node mới trở thành `last` của danh sách nguồn. Danh sách thứ hai vẫn rỗng cho đến khi hàm lọc được gọi ở mốc [23].

#figure(
  compact-table(size: 10.2pt)[
    #table(
      columns: (4.15cm, 9.55cm, 3.85cm),
      stroke: 0.5pt,
      inset: (x: 3.8pt, y: 2.9pt),
      align: (left, left, left),
      table.header(
        head([Mốc và dữ liệu đưa vào]),
        head([Danh sách nguồn sau lời gọi]),
        head([Danh sách thứ hai]),
      ),
      cell([15. InitList cho hai danh sách]), cell([rỗng]), cell([rỗng]),
      cell([16. AddLast: 22207056, GPA 8.20]), cell([`56`]), cell([rỗng]),
      cell([17. AddLast: 22207011, GPA 4.40]), cell([`56 -> 11`]), cell([rỗng]),
      cell([18. AddLast: 22207099, GPA 8.90]),
      cell([`56 -> 11 -> 99`]),
      cell([rỗng]),
      cell([19. AddLast: 22207022, GPA 3.90]),
      cell([`56 -> 11 -> 99 -> 22`]),
      cell([rỗng]),
      cell([20. AddLast: 22207077, GPA 9.10]),
      cell([`56 -> 11 -> 99 -> 22 -> 77`]),
      cell([rỗng]),
      cell([21. AddLast: 22207033, GPA 7.80]),
      cell([`56 -> 11 -> 99 -> 22 -> 77 -> 33`]),
      cell([rỗng]),
      cell([22. AddLast: 22207044, GPA 4.95]),
      cell([`56 -> 11 -> 99 -> 22 -> 77 -> 33 -> 44`]),
      cell([rỗng]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Trạng thái sau từng lời gọi khởi tạo và thêm sinh viên vào danh sách nguồn],
) <tbl:advanced-build>

Ở mốc [23], `MoveStudentsBelowFive` duyệt danh sách nguồn theo `link`. Với mỗi node có GPA dưới 5, hàm nối node đứng trước với node đứng sau trong danh sách nguồn, đặt `link` của node vừa tháo về `NULL`, rồi thêm chính node đó vào cuối `belowFive`. Vì không cấp phát node mới ở bước này, dữ liệu không bị sao chép.

@tbl:filter-trace theo dõi ba node thỏa điều kiện. Với `22207011` và `22207022`, node nằm giữa danh sách nguồn nên liên kết trước–sau được nối lại. `22207044` là node cuối, do đó sau khi tháo node này, `last` của nguồn đổi thành `22207033`.

#figure(
  compact-table(size: 10.3pt)[
    #table(
      columns: (3.4cm, 7.45cm, 4.55cm, 2.15cm),
      stroke: 0.5pt,
      inset: (x: 3.6pt, y: 3.0pt),
      align: (left, left, left, left),
      table.header(
        head([Sau bước]),
        head([Danh sách nguồn]),
        head([Danh sách thứ hai]),
        head([Cập nhật biên]),
      ),
      cell([Trước lọc]),
      cell([`56 -> 11 -> 99 -> 22 -> 77 -> 33 -> 44`]),
      cell([rỗng]),
      cell([first = 56; last = 44]),
      cell([Chuyển 22207011, GPA 4.40]),
      cell([`56 -> 99 -> 22 -> 77 -> 33 -> 44`]),
      cell([`11`]),
      cell([Đích: first = last = 11]),
      cell([Chuyển 22207022, GPA 3.90]),
      cell([`56 -> 99 -> 77 -> 33 -> 44`]),
      cell([`11 -> 22`]),
      cell([Nguồn: last vẫn là 44]),
      cell([Chuyển 22207044, GPA 4.95]),
      cell([`56 -> 99 -> 77 -> 33`]),
      cell([`11 -> 22 -> 44`]),
      cell([Nguồn: last = 33; đích: last = 44]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Biến đổi hai danh sách đơn trong quá trình lọc GPA dưới 5],
) <tbl:filter-trace>

Ở lời gọi [23], node được chuyển không được tạo lại; `AddLast` chỉ nối node vừa tháo vào cuối danh sách thứ hai. @tbl:filter-trace đã thể hiện từng lần đổi liên kết, vì vậy phần này tập trung vào kết quả của flow thay vì diễn giải từng dòng mã.

@tbl:filter-result chép lại các record thực tế được `PrintList` in sau lời gọi [23]. Danh sách nguồn giữ bốn sinh viên có GPA từ 5 trở lên; danh sách thứ hai giữ đúng ba sinh viên có GPA dưới 5.

#figure(
  compact-table(size: 10.4pt)[
    #table(
      columns: (4.0cm, 2.6cm, 6.2cm, 4.75cm),
      stroke: 0.5pt,
      inset: (x: 3.6pt, y: 3.1pt),
      align: (left, center, left, center),
      table.header(
        head([Danh sách sau lọc]), head([MSSV]), head([Họ và tên]), head([GPA])
      ),
      cell([Nguồn, GPA >= 5]),
      cell([22207056]),
      cell([Luong Hai Long]),
      cell([8.20]),
      cell([]), cell([22207099]), cell([Tran Binh]), cell([8.90]),
      cell([]), cell([22207077]), cell([Le Dung]), cell([9.10]),
      cell([]), cell([22207033]), cell([Hoang Em]), cell([7.80]),
      cell([Thứ hai, GPA < 5]),
      cell([22207011]),
      cell([Nguyen An]),
      cell([4.40]),
      cell([]), cell([22207022]), cell([Pham Chi]), cell([3.90]),
      cell([]), cell([22207044]), cell([Do Giang]), cell([4.95]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Kết quả thực tế sau khi lọc sinh viên có GPA dưới 5],
) <tbl:filter-result>

= Kiểm tra và kết luận

Mã nguồn được biên dịch theo C++17 với `-Wall`, `-Wextra`, `-Wpedantic` và `-O2`, không có cảnh báo. Chương trình kết thúc với mã `0`; `outputs/run.log` có đầy đủ các mốc [1]–[24]. Bản in tại mỗi mốc khớp với @tbl:singly-trace, @tbl:advanced-build và @tbl:filter-trace.

Phần bắt buộc thể hiện danh sách rỗng, thêm đầu, thêm cuối, chèn sau q, tìm theo MSSV, xóa sau q, xóa đầu, xóa cuối và hủy danh sách. Nâng cao 3 bắt đầu từ bảy record tạo trực tiếp trong `main`, sau đó chuyển ba node có GPA dưới 5 sang danh sách thứ hai. Cuối mốc [24], cả hai danh sách đều rỗng.
