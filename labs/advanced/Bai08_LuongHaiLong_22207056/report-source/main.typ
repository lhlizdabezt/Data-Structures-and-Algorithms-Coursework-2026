#import "@preview/codly:1.3.0": *
#import "@preview/codly-languages:0.1.10": *
#import "@preview/cetz:0.5.2": canvas, draw, tree
#import "config.typ": *

#set document(
  title: "Báo cáo thực hành Bài 08 - Cây nhị phân tìm kiếm quản lý sinh viên",
  author: meta.student,
)

#set page(
  paper: "a4",
  margin: (top: 1.3cm, bottom: 1.55cm, left: 1.55cm, right: 1.55cm),
  header: page-header,
  footer: page-footer,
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

#set raw(tab-size: 2, theme: auto)
#show raw.where(block: false): set text(
  font: "Consolas",
  size: 0.94em,
  fill: accent-blue,
)
#show raw.where(block: false): box.with(
  fill: luma(244),
  stroke: 0.35pt + luma(220),
  inset: (x: 3pt, y: 1pt),
  outset: (y: 2pt),
  radius: 3pt,
)
#show raw.where(block: true): set text(
  font: "Consolas",
  size: code-text-size,
)

#show: codly-init.with()
#codly(
  languages: codly-languages,
  default-color: rgb("#4b5563"),
  number-format: none,
  display-name: true,
  display-icon: true,
  smart-indent: true,
  breakable: true,
  fill: rgb("#f8fbff"),
  zebra-fill: none,
  stroke: 0.55pt + rgb("#777777"),
  radius: 4pt,
  inset: (x: 8pt, y: 2.8pt),
)

#show figure: set block(breakable: true)
#show figure.where(kind: table): set block(breakable: true)
#show link: set text(fill: accent-blue)
#show link: underline
#show ref: it => {
  if it.element == none {
    return it
  }
  set text(fill: accent-blue)
  it
}

#set figure(numbering: "1")
#set figure.caption(separator: [: ])
#show figure.caption: caption => [
  #context text(weight: "bold", size: 11pt)[
    #caption.supplement #caption.counter.display(caption.numbering)
  ]
  #caption.separator #caption.body
  #v(0.22cm)
]

#set math.equation(numbering: "(1)")

#set heading(numbering: "1.1")
#show heading.where(level: 1): heading-content => block(
  width: 100%,
  above: 0.24cm,
  below: 0.12cm,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #text(size: 14pt, weight: "bold")[]
  #text(size: 14pt, weight: "bold")[
    #counter(heading).display(heading-content.numbering).
    #heading-content.body
  ]
]
#show heading.where(level: 2): heading-content => block(
  width: 100%,
  above: 0.17cm,
  below: 0.08cm,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #text(size: 12.8pt, weight: "bold")[
    #counter(heading).display(heading-content.numbering).
    #heading-content.body
  ]
]

#let source-lines = read("../Bai08_LuongHaiLong_22207056.cpp").split("\n")
#let cpp-span(start, end) = raw(
  source-lines.slice(start - 1, end).join("\n"),
  block: true,
  lang: "cpp",
)

#let log-lines = read("../outputs/run.log").split("\n")
#let log-span(start, end) = raw(
  log-lines.slice(start - 1, end).join("\n"),
  block: true,
  lang: "text",
)

#let ghost-node = (id: "", ghost: true)
#let visible-node(id) = (id: id, ghost: false)

#let draw-bst-node(node) = {
  if not node.content.ghost {
    draw.content(
      (0, 0),
      tree-node([#node.content.id], root: node.depth == 0),
    )
  }
}

#let draw-bst-edge(parent, child) = {
  if not child.content.ghost {
    draw.line(
      parent.group-name,
      child.group-name,
      stroke: 0.75pt + deep-blue,
    )
  }
}

#let initial-tree = (
  visible-node("2026000056"),
  (
    visible-node("2026000032"),
    (
      visible-node("2026000015"),
      visible-node("2026000009"),
      ghost-node,
    ),
    (
      visible-node("2026000043"),
      ghost-node,
      visible-node("2026000050"),
    ),
  ),
  (
    visible-node("2026000081"),
    (
      visible-node("2026000068"),
      visible-node("2026000061"),
      ghost-node,
    ),
    visible-node("2026000095"),
  ),
)

#let after-root-delete-tree = (
  visible-node("2026000061"),
  (
    visible-node("2026000032"),
    (
      visible-node("2026000015"),
      visible-node("2026000009"),
      ghost-node,
    ),
    (
      visible-node("2026000043"),
      ghost-node,
      visible-node("2026000050"),
    ),
  ),
  (
    visible-node("2026000081"),
    visible-node("2026000068"),
    visible-node("2026000095"),
  ),
)

#align(center)[
  #text(weight: "bold", size: 16pt)[BÁO CÁO THỰC HÀNH]
  #v(0.12cm)
  #text(weight: "bold", size: 16pt)[BÀI 08 - CÂY NHỊ PHÂN TÌM KIẾM]
  #v(0.08cm)
  #text(weight: "bold")[Quản lý sinh viên bằng danh sách liên kết]
  #v(0.05cm)
  #text(size: 10.8pt, style: "italic")[#meta.department]
  #v(0.08cm)
  Giảng viên phụ trách: #meta.lecturer
]

#v(0.16cm)

#grid(
  columns: (2.9cm, 1fr),
  column-gutter: 0.2cm,
  row-gutter: 0.10cm,
  [#info-label[Sinh viên:]],
  [#text(weight: "bold")[#meta.student] - MSSV: #meta.student_id],

  [#info-label[Học phần:]], [#meta.course],
  [#info-label[Lớp:]], [#meta.class_name],
  [#info-label[Đơn vị:]], [#meta.university],
  [#info-label[English:]], [#meta.university_en],
  [#info-label[Ngày:]], [#meta.report_date],
)

= Phạm vi và đối chiếu yêu cầu

Đề Bài 08 giới thiệu cây nhị phân, cây nhị phân tìm kiếm (Binary Search Tree, BST), ba thứ tự duyệt NLR--LNR--LRN và các thao tác thêm, tìm, xóa. Theo phần yêu cầu hoàn thành của bài tuần 8, khóa sắp thứ tự được chuyên biệt thành mã số sinh viên (MSSV), còn dữ liệu tại mỗi node là một bản ghi sinh viên. Chương trình tạo cây từ 10 bản ghi, lớn hơn mức tối thiểu 8 sinh viên, và dùng node cấp phát động nối bằng hai con trỏ #raw("left"), #raw("right").

@tbl:requirements nối từng yêu cầu với hàm cài đặt và bằng chứng thực thi. Các kết quả nêu trong báo cáo được lấy từ cùng executable tạo tệp #raw("outputs/run.log"), không phải kết quả dựng tay.

#figure(
  readable-table[
    #table(
      columns: (4.15cm, 7.15cm, 5.45cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.3pt),
      align: (left, left, left),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([Yêu cầu]), head([Cài đặt]), head([Bằng chứng trong báo cáo])
      ),
      cell([Kiểu dữ liệu sinh viên]),
      cell(
        [Mảng ký tự có kích thước chặn và mảng 5 số thực trong #raw("Student").],
      ),
      cell([@tbl:data-rules, @lst:data-model]),
      cell([BST bằng danh sách liên kết, tối thiểu 8 node]),
      cell([#raw("Node") có hai liên kết; nạp 10 sinh viên theo MSSV.]),
      cell([@fig:initial-tree, @tbl:traversals]),
      cell([Thêm node]),
      cell(
        [#raw("InsertNode") đi trái/phải theo #raw("strcmp") trên MSSV và từ chối khóa trùng.],
      ),
      cell([@lst:insert, @tbl:verification]),
      cell([Tìm theo tên, MSSV]),
      cell([Tìm có định hướng theo MSSV; duyệt NLR toàn cây cho tên.]),
      cell([@tbl:id-trace, @tbl:name-result]),
      cell([Lọc theo điểm trung bình, ngày sinh]),
      cell([Duyệt LNR và kiểm tra điều kiện trên từng bản ghi.]),
      cell([@tbl:average-result, @tbl:birth-result]),
      cell([Xóa theo MSSV, tên, ngày sinh]),
      cell(
        [Xóa BST theo khóa; với tên/ngày sinh, thu thập MSSV rồi xóa từng khóa.],
      ),
      cell([@tbl:delete-results, @fig:after-root-delete]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Đối chiếu yêu cầu Bài 08 với cài đặt và kết quả kiểm chứng],
) <tbl:requirements>

= Mô hình dữ liệu và dữ liệu đầu vào

== Ràng buộc bản ghi sinh viên

@tbl:data-rules ghi rõ cách ánh xạ yêu cầu sang C++. Kích thước mảng ký tự luôn gồm thêm một byte kết thúc #raw("'\\0'"). Vì #raw("char fullName[21]") giới hạn 20 byte, bộ dữ liệu minh họa dùng họ tên ASCII không dấu; cách này giữ đúng giới hạn của đề và tránh cắt giữa một ký tự UTF-8 nhiều byte. Tên tiếng Việt có dấu vẫn được dùng bình thường trong giao diện báo cáo và log mô tả, nhưng không được tuyên bố là vừa 20 “ký tự” khi chỉ có bộ đếm byte.

#figure(
  readable-table[
    #table(
      columns: (3.5cm, 4.1cm, 5.2cm, 4.0cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.3pt),
      align: (left, left, left, left),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([Trường]),
        head([Biểu diễn]),
        head([Điều kiện hợp lệ]),
        head([Cách kiểm tra]),
      ),
      cell([Họ và tên]),
      cell([#raw("char fullName[21]")]),
      cell([Từ 1 đến 20 byte, có byte kết thúc.]),
      cell([#raw("strlen") và #raw("CopyText")]),
      cell([MSSV]),
      cell([#raw("char studentId[11]")]),
      cell([Đúng 10 ký tự, mỗi ký tự từ #raw("'0'") đến #raw("'9'").]),
      cell([#raw("IsValidStudentId")]),
      cell([Ngày sinh]),
      cell([#raw("char birthDate[11]")]),
      cell([Đúng dạng #raw("dd/mm/yyyy") và là ngày lịch hợp lệ.]),
      cell([#raw("ParseDate"), kể cả năm nhuận]),
      cell([Điểm 5 môn]),
      cell([#raw("float finalScores[5]")]),
      cell([Mỗi điểm thuộc đoạn đóng $[0, 10]$.]),
      cell([Kiểm tra từng phần tử]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Ràng buộc dữ liệu và cách kiểm tra trước khi thêm sinh viên vào cây],
) <tbl:data-rules>

@lst:data-model là định nghĩa dữ liệu thực tế trong tệp nguồn. #raw("BinarySearchTree") chỉ giữ con trỏ gốc; quan hệ cha--con nằm ở hai con trỏ của từng #raw("Node"), đúng mô hình cây bằng danh sách liên kết.

#figure(
  cpp-span(19, 52),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Kiểu dữ liệu Student, node liên kết và cây nhị phân tìm kiếm],
) <lst:data-model>

== Bộ dữ liệu kiểm thử

Tệp #raw("data/students.txt") có 10 dòng; mỗi dòng gồm MSSV, họ tên, ngày sinh và đúng 5 điểm, phân cách bằng dấu chấm phẩy. Thứ tự dòng cũng là thứ tự gọi #raw("InsertNode"), do đó quyết định hình dạng cây. @tbl:student-input và @tbl:score-input trình bày đầy đủ dữ liệu đầu vào trước khi xử lý; không có bản ghi ngầm định.

#figure(
  readable-table[
    #table(
      columns: (1.0cm, 3.15cm, 7.35cm, 3.1cm, 2.1cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.1pt),
      align: (center, left, left, center, center),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([STT]),
        head([MSSV]),
        head([Họ và tên]),
        head([Ngày sinh]),
        head([ĐTB]),
      ),
      cell([1]),
      cell([#raw("2026000056")]),
      cell([Luong Hai Long]),
      cell([20/10/2004]),
      cell([8,40]),
      cell([2]),
      cell([#raw("2026000032")]),
      cell([Nguyen Minh Anh]),
      cell([12/03/2005]),
      cell([7,40]),
      cell([3]),
      cell([#raw("2026000081")]),
      cell([Tran Gia Bao]),
      cell([05/08/2004]),
      cell([6,80]),
      cell([4]),
      cell([#raw("2026000015")]),
      cell([Pham Quoc Huy]),
      cell([30/12/2003]),
      cell([5,60]),
      cell([5]),
      cell([#raw("2026000043")]),
      cell([Le Thu Trang]),
      cell([15/01/2005]),
      cell([9,00]),
      cell([6]),
      cell([#raw("2026000068")]),
      cell([Vo Khanh Linh]),
      cell([22/11/2004]),
      cell([8,00]),
      cell([7]),
      cell([#raw("2026000095")]),
      cell([Hoang Duc Nam]),
      cell([09/06/2003]),
      cell([7,20]),
      cell([8]),
      cell([#raw("2026000009")]),
      cell([Bui Ngoc Mai]),
      cell([01/01/2005]),
      cell([8,80]),
      cell([9]),
      cell([#raw("2026000050")]),
      cell([Doan Thanh Tung]),
      cell([18/07/2004]),
      cell([6,00]),
      cell([10]),
      cell([#raw("2026000061")]),
      cell([Nguyen Minh Anh]),
      cell([27/02/2005]),
      cell([7,80]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Thông tin định danh, ngày sinh và điểm trung bình của 10 sinh viên đầu vào],
) <tbl:student-input>

Điểm trung bình trong cột cuối @tbl:student-input được tính từ năm giá trị ở @tbl:score-input theo @eq:average, không đọc sẵn từ tệp. Với sinh viên #raw("2026000056"), phép tính là $(8.50 + 8.00 + 8.25 + 8.75 + 8.50) / 5 = 8.40$.

$ "ĐTB" = 1 / 5 sum_(i=1)^5 d_i $ <eq:average>

#figure(
  readable-table[
    #table(
      columns: (3.25cm, 2.05cm, 2.05cm, 2.05cm, 2.05cm, 2.05cm, 2.2cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.1pt),
      align: (left, center, center, center, center, center, center),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([MSSV]),
        head([Môn 1]),
        head([Môn 2]),
        head([Môn 3]),
        head([Môn 4]),
        head([Môn 5]),
        head([ĐTB]),
      ),
      cell([#raw("2026000056")]),
      cell([8,50]),
      cell([8,00]),
      cell([8,25]),
      cell([8,75]),
      cell([8,50]),
      cell([8,40]),
      cell([#raw("2026000032")]),
      cell([7,00]),
      cell([7,50]),
      cell([8,00]),
      cell([7,25]),
      cell([7,25]),
      cell([7,40]),
      cell([#raw("2026000081")]),
      cell([6,50]),
      cell([6,75]),
      cell([7,00]),
      cell([6,50]),
      cell([7,25]),
      cell([6,80]),
      cell([#raw("2026000015")]),
      cell([5,00]),
      cell([5,50]),
      cell([6,00]),
      cell([5,75]),
      cell([5,75]),
      cell([5,60]),
      cell([#raw("2026000043")]),
      cell([9,00]),
      cell([8,75]),
      cell([9,25]),
      cell([9,00]),
      cell([9,00]),
      cell([9,00]),
      cell([#raw("2026000068")]),
      cell([7,75]),
      cell([8,00]),
      cell([8,25]),
      cell([8,00]),
      cell([8,00]),
      cell([8,00]),
      cell([#raw("2026000095")]),
      cell([7,00]),
      cell([7,25]),
      cell([7,50]),
      cell([7,00]),
      cell([7,25]),
      cell([7,20]),
      cell([#raw("2026000009")]),
      cell([8,50]),
      cell([8,75]),
      cell([9,00]),
      cell([8,75]),
      cell([9,00]),
      cell([8,80]),
      cell([#raw("2026000050")]),
      cell([5,50]),
      cell([6,00]),
      cell([6,50]),
      cell([6,00]),
      cell([6,00]),
      cell([6,00]),
      cell([#raw("2026000061")]),
      cell([7,50]),
      cell([8,00]),
      cell([7,75]),
      cell([8,00]),
      cell([7,75]),
      cell([7,80]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Năm điểm thành phần và điểm trung bình tính được cho từng MSSV],
) <tbl:score-input>

= Tạo cây, hình dạng và thứ tự duyệt

== Quy tắc so sánh MSSV và thêm node

MSSV là chuỗi đúng 10 chữ số. Với hai chuỗi có cùng độ dài và chỉ chứa chữ số, so sánh từ điển bằng #raw("strcmp") cho cùng thứ tự với so sánh hai giá trị thập phân: tại vị trí khác nhau đầu tiên, chữ số lớn hơn cũng quyết định số lớn hơn. Cách so sánh chuỗi còn giữ được số 0 ở đầu, điều mà phép chuyển sang số nguyên có thể làm mất. Quy ước của cây là

$
  forall x in T_L: x."MSSV" < r."MSSV", quad forall y in T_R: r."MSSV" < y."MSSV"
$ <eq:bst-invariant>

trong đó $r$ là node hiện tại. MSSV bằng khóa hiện tại bị từ chối nên cây không có khóa trùng. Trong @lst:insert, con trỏ kép #raw("Node** position") cho phép cùng một vòng lặp cập nhật #raw("root"), #raw("left") hoặc #raw("right") mà không cần tách ba trường hợp gán.

#figure(
  cpp-span(229, 260),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Khởi tạo cây, tạo node, so sánh MSSV và thêm node vào BST],
) <lst:insert>

== Hình dạng cây sau 10 lần thêm

Từ node gốc #raw("2026000056"), khóa nhỏ hơn được đặt ở nhánh trái và khóa lớn hơn ở nhánh phải. Các node chỉ có một con được giữ đúng phía: #raw("2026000043") chỉ có con phải #raw("2026000050"), còn #raw("2026000068") chỉ có con trái #raw("2026000061"). @fig:initial-tree là hình cây thu được từ đúng thứ tự đầu vào ở @tbl:student-input.

#figure(
  align(center)[
    #scale(x: 93%, y: 93%, reflow: true)[
      #canvas(length: 1cm, {
        tree.tree(
          initial-tree,
          draw-node: draw-bst-node,
          draw-edge: draw-bst-edge,
          grow: 1.05,
          spread: 1.08,
        )
      })
    ]
  ],
  kind: "diagram",
  supplement: [Hình],
  caption: [Hình dạng BST 10 sinh viên; mỗi node hiển thị khóa MSSV],
) <fig:initial-tree>

== Ba thứ tự duyệt

Đệ quy dừng khi con trỏ hiện tại bằng #raw("nullptr"). NLR (preorder) xử lý node trước hai cây con, LNR (inorder) xử lý node giữa hai cây con, còn LRN (postorder) xử lý node sau hai cây con. Vì cây thỏa @eq:bst-invariant, LNR phải sinh dãy MSSV tăng nghiêm ngặt; đây cũng là phép kiểm tra cấu trúc sau mỗi kịch bản xóa. @tbl:traversals nêu rõ thứ tự lời gọi và dãy thực tế.

#figure(
  readable-table[
    #table(
      columns: (2.5cm, 3.45cm, 10.8cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (center, left, left),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([Phép duyệt]), head([Thứ tự xử lý]), head([Dãy MSSV đầu ra])
      ),
      cell([NLR]),
      cell([Node → trái → phải]),
      cell([#raw(
        "0056 → 0032 → 0015 → 0009 → 0043 → 0050 → 0081 → 0068 → 0061 → 0095",
      )]),
      cell([LNR]),
      cell([Trái → node → phải]),
      cell([#raw(
        "0009 → 0015 → 0032 → 0043 → 0050 → 0056 → 0061 → 0068 → 0081 → 0095",
      )]),
      cell([LRN]),
      cell([Trái → phải → node]),
      cell([#raw(
        "0009 → 0015 → 0050 → 0043 → 0032 → 0061 → 0068 → 0095 → 0081 → 0056",
      )]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Quy tắc và kết quả duyệt cây; các giá trị hiển thị là bốn chữ số cuối MSSV],
) <tbl:traversals>

= Tìm sinh viên theo MSSV và họ tên

== Tìm theo MSSV

Do MSSV là khóa tạo cây, tại mỗi node chỉ cần một phép #raw("strcmp"): kết quả âm đi sang trái, dương đi sang phải, bằng 0 trả node. Nếu đi đến #raw("nullptr"), MSSV không tồn tại. @lst:search chứa cả hàm tìm theo MSSV và hàm tìm theo tên; hai cách duyệt khác nhau vì chỉ MSSV có quan hệ thứ tự với cấu trúc cây.

#figure(
  cpp-span(362, 416),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Tìm có định hướng theo MSSV và tìm toàn cây theo họ tên],
) <lst:search>

Đầu vào cụ thể là #raw("2026000043"). @tbl:id-trace cho thấy ba phép so sánh thực tế: khóa đích nhỏ hơn gốc #raw("2026000056"), lớn hơn #raw("2026000032"), rồi bằng #raw("2026000043"). Đầu ra là sinh viên Lê Thu Trang; không có node ngoài đường đi này bị xét.

#figure(
  readable-table[
    #table(
      columns: (1.4cm, 4.0cm, 4.0cm, 4.0cm, 3.4cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (center, center, center, left, left),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([Bước]),
        head([Khóa đích]),
        head([Khóa node]),
        head([Kết quả #raw("strcmp")]),
        head([Hành động]),
      ),
      cell([1]),
      cell([#raw("2026000043")]),
      cell([#raw("2026000056")]),
      cell([Âm]),
      cell([Sang trái]),
      cell([2]),
      cell([#raw("2026000043")]),
      cell([#raw("2026000032")]),
      cell([Dương]),
      cell([Sang phải]),
      cell([3]),
      cell([#raw("2026000043")]),
      cell([#raw("2026000043")]),
      cell([Bằng 0]),
      cell([Trả node]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Vết tìm MSSV 2026000043 và quyết định nhánh tại từng node],
) <tbl:id-trace>

== Tìm theo họ tên

Họ tên không phải khóa sắp thứ tự, nên không thể suy ra tên cần tìm nằm bên trái hay bên phải. Hàm #raw("FindByNameNlr") phải duyệt đủ NLR và dùng #raw("strcmp(fullName, targetName) == 0"). Quy tắc này so khớp toàn bộ chuỗi, phân biệt chữ hoa--chữ thường và không tự bỏ khoảng trắng. Vì tên có thể trùng, kết quả là một danh sách thay vì một node duy nhất.

Với đầu vào #raw("Nguyen Minh Anh"), chương trình xét 10 node và tìm được hai bản ghi ở @tbl:name-result. Việc trả cả hai MSSV là bằng chứng rằng thuật toán không dừng ở kết quả đầu tiên.

#figure(
  readable-table[
    #table(
      columns: (2.0cm, 3.4cm, 6.2cm, 3.4cm, 2.1cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (center, left, left, center, center),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([Thứ tự khớp]),
        head([MSSV]),
        head([Họ tên]),
        head([Ngày sinh]),
        head([ĐTB]),
      ),
      cell([1]),
      cell([#raw("2026000032")]),
      cell([Nguyen Minh Anh]),
      cell([12/03/2005]),
      cell([7,40]),
      cell([2]),
      cell([#raw("2026000061")]),
      cell([Nguyen Minh Anh]),
      cell([27/02/2005]),
      cell([7,80]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Hai bản ghi đầu ra khi tìm chính xác họ tên Nguyen Minh Anh],
) <tbl:name-result>

@lst:search-output trích nguyên văn phần đầu vào, vết xử lý và đầu ra từ log chạy, qua đó đối chiếu trực tiếp @tbl:id-trace và @tbl:name-result.

#figure(
  log-span(37, 61),
  kind: "output",
  supplement: [Đầu ra],
  caption: [Đầu vào, vết so sánh và kết quả tìm kiếm trong lần chạy thực tế],
) <lst:search-output>

= Lọc theo điểm trung bình và ngày sinh

Khác với MSSV, điểm trung bình và ngày sinh không quyết định vị trí node. Vì vậy hai bộ lọc ở @lst:filters phải thăm toàn bộ $n$ node. Chương trình dùng LNR để kết quả được trả theo MSSV tăng dần; đổi sang NLR hoặc LRN không làm thay đổi tập bản ghi khớp.

#figure(
  cpp-span(418, 451),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Lọc toàn cây theo đoạn điểm trung bình và các thành phần ngày sinh],
) <lst:filters>

== Lọc điểm trung bình

Đầu vào là đoạn đóng #raw("[8.00, 10.00]"). Với mỗi sinh viên, chương trình tính ĐTB theo @eq:average rồi kiểm tra đồng thời #raw("average >= minimum") và #raw("average <= maximum"). Vì hai biên được lấy, sinh viên Võ Khánh Linh có ĐTB đúng 8,00 vẫn xuất hiện. @tbl:average-result là bốn bản ghi đầu ra thực tế.

#figure(
  readable-table[
    #table(
      columns: (1.4cm, 3.35cm, 6.7cm, 3.4cm, 2.2cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (center, left, left, center, center),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([STT]),
        head([MSSV]),
        head([Họ tên]),
        head([Ngày sinh]),
        head([ĐTB]),
      ),
      cell([1]),
      cell([#raw("2026000009")]),
      cell([Bui Ngoc Mai]),
      cell([01/01/2005]),
      cell([8,80]),
      cell([2]),
      cell([#raw("2026000043")]),
      cell([Le Thu Trang]),
      cell([15/01/2005]),
      cell([9,00]),
      cell([3]),
      cell([#raw("2026000056")]),
      cell([Luong Hai Long]),
      cell([20/10/2004]),
      cell([8,40]),
      cell([4]),
      cell([#raw("2026000068")]),
      cell([Vo Khanh Linh]),
      cell([22/11/2004]),
      cell([8,00]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Kết quả lọc theo đoạn điểm trung bình đóng từ 8,00 đến 10,00],
) <tbl:average-result>

== Lọc ngày, tháng, năm sinh

Ngày sinh được phân tích thành ba số nguyên thay vì so sánh các đoạn con tùy ý. Trong #raw("BirthQuery"), giá trị 0 là ký hiệu đại diện “không ràng buộc trường này”; 0 không thể nhầm với ngày hoặc tháng hợp lệ. Chẳng hạn #raw("{0, 0, 2005}") chỉ so sánh năm, còn #raw("{20, 10, 2004}") buộc cả ba thành phần. @tbl:birth-result ghi đầu vào, cách xét và toàn bộ đầu ra của hai trường hợp.

#figure(
  readable-table[
    #table(
      columns: (4.0cm, 4.2cm, 8.75cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.3pt),
      align: (left, left, left),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([Đầu vào]),
        head([Điều kiện xử lý]),
        head([Đầu ra theo MSSV tăng dần]),
      ),
      cell([#raw("day=0, month=0, year=2005")]),
      cell([Chỉ đối chiếu trường năm.]),
      cell(
        [#raw("2026000009") Bui Ngoc Mai; #raw("2026000032") Nguyen Minh Anh; #raw("2026000043") Le Thu Trang; #raw("2026000061") Nguyen Minh Anh.],
      ),
      cell([#raw("day=20, month=10, year=2004")]),
      cell([Đối chiếu đủ ngày, tháng và năm.]),
      cell([#raw("2026000056") Luong Hai Long.]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Kết quả lọc theo năm sinh và theo ngày sinh đầy đủ],
) <tbl:birth-result>

@lst:filter-output cho thấy các giá trị trong @tbl:average-result và @tbl:birth-result đúng với đầu ra của executable, đồng thời ghi rõ công thức và quy tắc ký hiệu đại diện được chương trình dùng.

#figure(
  log-span(63, 86),
  kind: "output",
  supplement: [Đầu ra],
  caption: [Đầu vào, quy tắc xử lý và kết quả lọc trong lần chạy thực tế],
) <lst:filter-output>

= Xóa sinh viên theo MSSV, họ tên và ngày sinh

== Xóa theo khóa MSSV

Hàm #raw("DeleteByStudentId") trước hết tìm node bằng cùng quy tắc nhánh như tìm MSSV. Khi khóa bằng nhau, ba trường hợp cấu trúc được xử lý như @tbl:delete-cases. Với hai con, bản ghi của node kế nhiệm inorder -- node nhỏ nhất trong cây con phải -- được chép lên vị trí cần xóa, rồi node kế nhiệm được xóa bằng chính khóa của nó. Cách làm bảo toàn @eq:bst-invariant.

#figure(
  readable-table[
    #table(
      columns: (3.5cm, 7.1cm, 6.35cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.3pt),
      align: (left, left, left),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([Trường hợp node]),
        head([Cập nhật liên kết]),
        head([Ví dụ được kiểm tra]),
      ),
      cell([Không có con trái]),
      cell(
        [Con trỏ tới node nhận #raw("root->right"), rồi giải phóng node cũ.],
      ),
      cell([Bao gồm node lá khi cả hai con đều null.]),
      cell([Chỉ có con trái]),
      cell([Con trỏ tới node nhận #raw("root->left"), rồi giải phóng node cũ.]),
      cell([Cơ chế đối xứng với trường hợp trên.]),
      cell([Có đủ hai con]),
      cell([Chép kế nhiệm inorder từ cây con phải và xóa node kế nhiệm.]),
      cell([Xóa gốc #raw("2026000056"); gốc mới là #raw("2026000061").]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Ba trường hợp cấu trúc khi xóa một node theo khóa MSSV],
) <tbl:delete-cases>

@lst:delete-core là phần xóa cốt lõi. Mỗi lời gọi chỉ đi trên một nhánh cho đến khi gặp khóa hoặc #raw("nullptr"). Lệnh #raw("delete") luôn áp dụng cho node bị tháo khỏi liên kết, không giải phóng node còn được cây trỏ tới.

#figure(
  cpp-span(453, 494),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Tìm node nhỏ nhất và xóa BST theo MSSV với ba trường hợp liên kết],
) <lst:delete-core>

Đầu vào thử nghiệm là MSSV gốc #raw("2026000056"), một node có hai con. Node nhỏ nhất của cây con phải là #raw("2026000061"), nên bản ghi này thay gốc; node cũ #raw("2026000061") dưới #raw("2026000068") sau đó được xóa. @fig:after-root-delete cho thấy cây còn 9 node và mọi khóa bên trái/phải của gốc mới vẫn đúng thứ tự.

#figure(
  align(center)[
    #scale(x: 93%, y: 93%, reflow: true)[
      #canvas(length: 1cm, {
        tree.tree(
          after-root-delete-tree,
          draw-node: draw-bst-node,
          draw-edge: draw-bst-edge,
          grow: 1.05,
          spread: 1.08,
        )
      })
    ]
  ],
  kind: "diagram",
  supplement: [Hình],
  caption: [BST sau khi xóa MSSV 2026000056; node kế nhiệm 2026000061 trở thành gốc],
) <fig:after-root-delete>

== Xóa theo họ tên và ngày sinh

Tên và ngày sinh không phải khóa BST, vì vậy không được chọn nhánh để xóa trực tiếp. @lst:delete-nonkey thực hiện hai pha: duyệt toàn cây để chụp các MSSV khớp vào #raw("vector<string>"), sau đó gọi #raw("DeleteByStudentId") cho từng MSSV. Việc thu thập khóa trước tránh vừa duyệt vừa giải phóng node, đồng thời xóa được mọi bản ghi trùng tên hoặc trùng ngày sinh.

#figure(
  cpp-span(496, 548),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Thu thập MSSV trước khi xóa nhiều sinh viên theo tên hoặc ngày sinh],
) <lst:delete-nonkey>

@tbl:delete-results dùng ba cây được nạp lại độc lập, nên một kịch bản không làm thay đổi đầu vào của kịch bản sau. Xóa theo tên #raw("Nguyen Minh Anh") loại bỏ cả hai bản ghi; xóa theo ngày #raw("22/11/2004") loại bỏ node #raw("2026000068") và nối con trái #raw("2026000061") vào vị trí cũ. Mỗi kết quả đều được xác nhận bằng số node và LNR tăng dần.

#figure(
  readable-table[
    #table(
      columns: (3.0cm, 4.25cm, 5.15cm, 4.55cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.3pt),
      align: (left, left, left, left),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([Tiêu chí xóa]),
        head([Đầu vào]),
        head([Xử lý chính]),
        head([Đầu ra thực tế]),
      ),
      cell([MSSV]),
      cell([#raw("2026000056")]),
      cell(
        [Node gốc có hai con; thay bằng kế nhiệm inorder #raw("2026000061").],
      ),
      cell([Xóa 1; còn 9 node; BST hợp lệ.]),
      cell([Họ tên]),
      cell([#raw("Nguyen Minh Anh")]),
      cell([Thu 2 MSSV rồi xóa từng khóa.]),
      cell([Xóa 2; còn 8 node; không còn tên khớp.]),
      cell([Ngày sinh]),
      cell([#raw("22/11/2004")]),
      cell([Thu MSSV #raw("2026000068"); node có một con trái.]),
      cell([Xóa 1; còn 9 node; BST hợp lệ.]),
      cell([MSSV không có]),
      cell([#raw("2026999999")]),
      cell([Đi tới #raw("nullptr") và trả #raw("false").]),
      cell([Xóa 0; số node không đổi.]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Đầu vào, xử lý và kết quả của bốn kịch bản xóa],
) <tbl:delete-results>

@lst:delete-output trích phần xóa và tổng hợp kiểm thử trong log. Sau xóa tên, LNR không còn hai khóa #raw("0032"), #raw("0061"); sau xóa ngày sinh, LNR không còn khóa #raw("0068") nhưng vẫn có #raw("0061"), đúng với phép nối cây con còn lại.

#figure(
  log-span(88, 116),
  kind: "output",
  supplement: [Đầu ra],
  caption: [Kết quả xóa theo ba tiêu chí và dòng tổng hợp kiểm thử thực tế],
) <lst:delete-output>

= Độ phức tạp và kiểm chứng chương trình

== Độ phức tạp

Gọi $n$ là số node, $h$ là chiều cao cây và $k$ là số bản ghi khớp cần xóa. BST không tự cân bằng nên $h$ phụ thuộc thứ tự thêm: cây tương đối cân đối có $h$ gần $log_2 n$, còn dãy khóa đã sắp có thể làm $h=n$. @tbl:complexity tách chi phí thao tác theo khóa khỏi các truy vấn trên trường không phải khóa.

#figure(
  readable-table[
    #table(
      columns: (5.0cm, 3.35cm, 3.35cm, 5.05cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.3pt),
      align: (left, center, center, left),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([Thao tác]), head([Thời gian]), head([Bộ nhớ phụ]), head([Căn cứ])
      ),
      cell([Thêm / tìm theo MSSV]),
      cell([$O(h)$]),
      cell([$O(1)$]),
      cell([Vòng lặp chỉ đi một đường từ gốc.]),
      cell([Xóa theo MSSV]),
      cell([$O(h)$]),
      cell([$O(h)$]),
      cell([Đệ quy trên một đường từ gốc.]),
      cell([Tìm theo tên]),
      cell([$O(n)$]),
      cell([$O(h+k)$]),
      cell([Tên không quyết định nhánh; lưu $k$ kết quả.]),
      cell([Lọc ĐTB hoặc ngày sinh]),
      cell([$O(n)$]),
      cell([$O(h+k)$]),
      cell([Duyệt toàn cây và lưu $k$ kết quả.]),
      cell([Xóa theo tên/ngày sinh]),
      cell([$O(n+k h)$]),
      cell([$O(h+k)$]),
      cell([Một lượt thu khóa, sau đó $k$ lần xóa theo MSSV.]),
      cell([Giải phóng toàn cây]),
      cell([$O(n)$]),
      cell([$O(h)$]),
      cell([Mỗi node được thăm và giải phóng đúng một lần.]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Độ phức tạp theo số node, chiều cao cây và số bản ghi khớp],
) <tbl:complexity>

== Biên dịch và bộ kiểm thử

Mã nguồn được biên dịch theo C++17 bằng #raw("g++ -std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -O2"). Trình biên dịch trả mã thoát 0 và không phát sinh cảnh báo. Chương trình sau đó chạy từ thư mục dự án để đường dẫn #raw("data/students.txt") được giải quyết đúng. @tbl:verification tóm tắt 15 phép kiểm tra tự động; dòng cuối log là #raw("Số phép kiểm tra đạt: 15/15") và #raw("KẾT QUẢ CUỐI: ĐẠT").

#figure(
  readable-table[
    #table(
      columns: (4.75cm, 9.45cm, 2.55cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.3pt),
      align: (left, left, center),
      fill: (_, y) => if y == 0 { soft-blue },
      table.header(
        head([Nhóm kiểm tra]), head([Điều kiện được xác nhận]), head([Kết quả])
      ),
      cell([Nạp và ràng buộc dữ liệu]),
      cell([Đọc đủ 10 bản ghi; từ chối MSSV trùng và MSSV không đủ 10 chữ số.]),
      cell([#status-mark[ĐẠT]]),
      cell([Bất biến và duyệt cây]),
      cell([Cây có 10 node; LNR tăng nghiêm ngặt theo MSSV.]),
      cell([#status-mark[ĐẠT]]),
      cell([Tìm kiếm]),
      cell(
        [Tìm #raw("2026000043") đúng nhánh; khóa thiếu trả null; tên trùng trả đủ 2 bản ghi.],
      ),
      cell([#status-mark[ĐẠT]]),
      cell([Lọc]),
      cell(
        [ĐTB #raw("[8,10]") trả 4; năm 2005 trả 4; ngày #raw("20/10/2004") trả đúng 1.],
      ),
      cell([#status-mark[ĐẠT]]),
      cell([Xóa]),
      cell(
        [Xóa node hai con, xóa 2 tên trùng, xóa node một con và khóa không tồn tại; BST vẫn hợp lệ.],
      ),
      cell([#status-mark[ĐẠT]]),
      cell([Tổng hợp]),
      cell([15/15 phép kiểm tra đạt; chương trình trả mã thoát 0.]),
      cell([#status-mark[ĐẠT]]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Tổng hợp kiểm chứng dữ liệu, thuật toán và các nhánh biên],
) <tbl:verification>

= Kết luận

Chương trình đã cài đặt BST quản lý 10 sinh viên bằng node liên kết và dùng MSSV 10 chữ số làm khóa duy nhất. Hình cây, ba thứ tự duyệt, vết tìm MSSV, kết quả tìm tên trùng, hai bộ lọc và ba tiêu chí xóa đều được đối chiếu với đầu ra của executable. Sau các phép xóa đại diện, dãy LNR vẫn tăng nghiêm ngặt; toàn bộ 15 phép kiểm tra đạt và mọi cây được giải phóng trước khi chương trình kết thúc.
