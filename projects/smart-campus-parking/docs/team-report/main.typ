#import "config.typ": *

#set document(
  title: "Báo cáo Đề tài 11 - Hệ thống bãi giữ xe thông minh và dẫn đường",
  author: "Nhóm Đề tài 11 - lớp 24DTV_DKD2",
  keywords: (
    "Cấu trúc dữ liệu và giải thuật",
    "Smart Campus Parking",
    "Hash Table",
    "Queue",
    "Graph",
    "Dijkstra",
    "Binary Min-Heap",
    "Stack",
    "Levenshtein",
    "Merge Sort",
    "C++17",
  ),
)

#set page(
  paper: "a4",
  margin: (top: 2cm, bottom: 2cm, left: 2.5cm, right: 2cm),
)

#set text(
  font: "Times New Roman",
  size: body_size,
  lang: "vi",
  fill: ink,
  top-edge: 0.8em,
  bottom-edge: -0.2em,
)

#set par(
  justify: true,
  leading: 0.7em,
  spacing: 0.42em,
  first-line-indent: (amount: 1cm, all: true),
  linebreaks: "optimized",
  justification-limits: (
    spacing: (min: 90%, max: 118%),
    tracking: (min: -0.003em, max: 0.008em),
  ),
)

#set list(indent: 1.02cm, body-indent: 0.32cm, spacing: 0.26em)
#set enum(indent: 1.02cm, body-indent: 0.32cm, spacing: 0.26em)
#set raw(tab-size: 2, theme: auto)
#show raw.where(block: false): set text(
  font: "DejaVu Sans Mono",
  size: 10pt,
  fill: navy,
)
#show raw.where(block: true): it => block(
  width: 100%,
  fill: gray_100,
  stroke: 0.45pt + gray_300,
  inset: 8pt,
  radius: 1.5pt,
  breakable: true,
)[
  #set text(font: "DejaVu Sans Mono", size: code_size, fill: ink)
  #set par(first-line-indent: 0pt, justify: false, leading: 0.55em)
  #it
]

#show figure.where(kind: table): set block(breakable: true)
#show link: set text(fill: navy)
#show ref: set text(fill: navy)

#set figure(numbering: "1")
#set figure.caption(separator: [. ])
#show figure.caption: c => [
  #set par(first-line-indent: 0pt, justify: false)
  #align(center)[
    #if c.numbering == none [
      #text(size: 10pt, weight: "bold")[#c.body]
    ] else [
      #text(size: 10pt)[
        #text(weight: "bold")[#c.supplement #c.counter.display(c.numbering).]
        #c.body
      ]
    ]
  ]
  #v(0.12cm)
]

#set heading(numbering: "1.1")
#show heading.where(level: 1): it => {
  pagebreak(weak: true)
  block(
    width: 100%,
    above: 0cm,
    below: 0.38cm,
    breakable: false,
  )[
    #set par(first-line-indent: 0pt, justify: false)
    #if it.numbering != none [
      #chapter_label([CHƯƠNG #counter(heading).display("1")])
    ]
    #text(size: 17pt, weight: "bold", fill: navy)[#upper(it.body)]
    #v(4pt)
    #line(length: 100%, stroke: 0.8pt + navy)
  ]
}

#show heading.where(level: 2): it => block(
  width: 100%,
  above: 0.34cm,
  below: 0.14cm,
  breakable: false,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #text(size: 13.3pt, weight: "bold", fill: ink)[
    #counter(heading).display(it.numbering) #h(0.14cm) #it.body
  ]
]

#show heading.where(level: 3): it => block(
  width: 100%,
  above: 0.24cm,
  below: 0.08cm,
  breakable: false,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #text(size: 12.5pt, weight: "bold", style: "italic", fill: ink)[
    #counter(heading).display(it.numbering) #h(0.14cm) #it.body
  ]
]

// ===========================================================================
// BÌA NGOÀI
// ===========================================================================

#set page(header: none, footer: none)

#box(
  width: 100%,
  height: 24.7cm,
  stroke: 0.8pt + ink,
  inset: (x: 0.9cm, y: 0.8cm),
)[
  #set par(first-line-indent: 0pt, justify: false)
  #align(center)[
    #text(size: 13.5pt, weight: "bold")[#meta.university_parent]
    #v(2pt)
    #text(size: 14.5pt, weight: "bold")[#meta.university]
    #v(2pt)
    #text(size: 13pt, weight: "bold")[#meta.faculty]
    #v(0.16cm)
    #image("assets/hcmus-logo-official.png", width: 2.8cm)
    #v(0.1cm)
    #line(length: 4.2cm, stroke: 0.65pt + ink)

    #v(0.68cm)
    #text(size: 15pt, weight: "bold")[BÁO CÁO ĐỒ ÁN MÔN HỌC]
    #v(0.2cm)
    #text(size: 13.5pt, weight: "bold", fill: navy)[#meta.course]

    #v(1.2cm)
    #text(size: 14pt, weight: "bold")[#meta.project_no]
    #v(0.3cm)
    #text(size: 19pt, weight: "bold", fill: navy)[#meta.project_name]
    #v(0.25cm)
    #text(size: 13pt, style: "italic")[#meta.project_name_en]
    #v(0.2cm)
    #line(length: 7.5cm, stroke: 0.7pt + navy)

    #v(1.15cm)
    #grid(
      columns: (4.1cm, 8.8cm),
      column-gutter: 0.35cm,
      row-gutter: 0.18cm,
      align: (right, left),
      text(weight: "bold")[Giảng viên:],
      [#meta.lecturer],
      text(weight: "bold")[Lớp học phần:],
      [#meta.class_name],
      text(weight: "bold")[Ngôn ngữ:],
      [#meta.language],
      text(weight: "bold")[Nhóm trưởng:],
      [#meta.leader — #meta.leader_id],
    )

    #v(1fr)
    #text(size: 12pt)[Thành phố Hồ Chí Minh, tháng #meta.report_month năm #meta.report_year]
  ]
]

// ===========================================================================
// BÌA TRONG VÀ THÔNG TIN NHÓM
// ===========================================================================

#pagebreak()

#align(center)[
  #set par(first-line-indent: 0pt, justify: false)
  #text(size: 13pt, weight: "bold")[#meta.university_parent]
  #linebreak()
  #text(size: 14pt, weight: "bold")[#meta.university]
  #linebreak()
  #text(size: 12.5pt, weight: "bold")[#meta.faculty]
  #v(0.18cm)
  #image("assets/hcmus-logo-official.png", width: 2.4cm)
  #v(0.12cm)
  #line(length: 4cm, stroke: 0.65pt + ink)
  #v(0.4cm)
  #text(size: 15pt, weight: "bold")[BÁO CÁO ĐỒ ÁN MÔN HỌC]
  #v(0.22cm)
  #text(size: 18pt, weight: "bold", fill: navy)[#meta.project_name]
  #v(0.16cm)
  #text(size: 12.5pt, style: "italic")[#meta.project_name_en]
]

#v(0.45cm)
#grid(
  columns: (3.7cm, 1fr),
  column-gutter: 0.35cm,
  row-gutter: 0.13cm,
  [*Học phần:*], [#meta.course],
  [*Lớp:*], [#meta.class_name],
  [*Giảng viên:*], [#meta.lecturer],
  [*Đề tài:*], [#meta.project_no],
)

#v(0.3cm)
#figure(
  book_table(
    (0.8cm, 2.7cm, 1fr, 2.6cm),
    ([STT], [MSSV], [Họ và tên], [Vai trò]),
    (
      ([1], [Withheld], [Lê Thanh Danh], [Nhóm trưởng]),
      ([2], [Withheld], [Nguyễn Hồng Tiến], [Thành viên]),
      ([3], [Withheld], [Phạm Minh Phát], [Thành viên]),
      ([4], [Withheld], [Lê Quốc Bảo], [Thành viên]),
      ([5], [Withheld], [Lương Hải Long], [Thành viên]),
      ([6], [Withheld], [Tống Duy Quyết], [Thành viên]),
      ([7], [Withheld], [Trần Ngọc Quang Minh], [Thành viên]),
      ([8], [Withheld], [Lê Ngọc Hiếu], [Thành viên]),
    ),
    align: (center, center, left, left),
  ),
  kind: "front-table",
  supplement: none,
  numbering: none,
  caption: [Danh sách nhóm thực hiện],
)

#v(1fr)
#align(center)[Thành phố Hồ Chí Minh, tháng #meta.report_month năm #meta.report_year]

// ===========================================================================
// FRONT MATTER
// ===========================================================================

#pagebreak()
#set page(footer: front_footer)
#counter(page).update(1)

#front_title[Lời mở đầu]

Đồ án môn học là cơ hội để nhóm chuyển các khái niệm Cấu trúc dữ liệu và Giải
thuật thành một hệ thống có trạng thái, quy tắc nghiệp vụ và bằng chứng chạy
thật. Nhóm chọn mô hình bãi giữ xe trong khuôn viên trường vì bài toán này đòi
hỏi đồng thời tra cứu nhanh, xử lý hàng chờ, tối ưu đường đi, xếp hạng ưu tiên
và bảo toàn tính nhất quán sau nhiều thao tác liên tiếp.

Nhóm xin cảm ơn ThS. Trần Tuấn Kiệt đã hướng dẫn học phần và cung cấp nền tảng
lý thuyết cho quá trình phân tích, thiết kế và kiểm thử. Báo cáo được tổ chức
theo mạch yêu cầu—thiết kế—thuật toán—thực nghiệm; mã giả và sơ đồ kỹ thuật
được dùng để diễn đạt giải pháp, còn mã nguồn C++17 được bàn giao riêng trong
gói nộp.

Hệ thống được giới hạn ở mô phỏng console trên dữ liệu tệp. Camera, cổng tự
động, cơ sở dữ liệu lâu dài và xử lý đồng thời không thuộc phạm vi hiện thực.

#v(1.2cm)
#align(right)[
  #set par(first-line-indent: 0pt, justify: false)
  #text(weight: "bold")[Thay mặt nhóm thực hiện]
  #v(1.2cm)
  #text(weight: "bold")[Lê Thanh Danh]
]

#pagebreak()
#front_title[Tóm tắt]

Đồ án xây dựng một hệ thống mô phỏng quản lý xe máy và ô tô trong bãi xe khuôn
viên trường đại học. Hệ thống xử lý check-in/check-out, tính phí theo cấu hình,
phân khu Sinh viên—Giảng viên, dẫn đường đến ô phù hợp, điều phối khi bãi đầy và
tìm biển số gần đúng từ log camera có nhiễu.

Trọng tâm kỹ thuật là phối hợp các cấu trúc dữ liệu tự hiện thực. Hai Hash Table
separate chaining duy trì chỉ mục mã thẻ và biển số; Linked Queue giữ FIFO cho
xe chờ; Linked Stack hoàn nguyên xe chắn trong dãy hẹp; Binary Min-Heap phục vụ
Dijkstra và thứ tự ưu tiên xe đỗ tràn; Graph adjacency list mô hình hóa bản đồ;
Merge Sort tạo thứ tự ổn định. Levenshtein Distance dùng hai hàng bộ nhớ để xếp
hạng biển số gần đúng. Mọi thao tác thay đổi trạng thái đi qua một bộ điều phối
nghiệp vụ duy nhất và được đối chiếu bằng các bất biến toàn hệ thống.

Phiên bản nộp được biên dịch và chạy lại ngày #meta.evidence_date trên Windows
với GCC 16.1.0 từ MSYS2 UCRT64. Biên dịch nghiêm ngặt hoàn tất không có cảnh
báo, 24/24 nhóm kiểm thử đạt và kịch bản tích hợp kết thúc với bất biến hợp lệ.
Sanitizer được ghi `NOT_PROVIDED` vì toolchain hiện tại thiếu runtime liên kết;
nhóm không suy diễn trạng thái PASS từ lần chạy cũ. Ma trận đặc tả có
25 yêu cầu R01–R25; chương trình test gộp các yêu cầu liên quan thành 24 nhóm,
vì vậy hai con số không biểu diễn cùng một đơn vị đếm.

#v(0.3cm)
#set par(first-line-indent: 0pt, justify: false)
*Từ khóa:* Hash Table; Queue; Graph; Dijkstra; Binary Min-Heap; Stack;
Levenshtein; Merge Sort; C++17.

#pagebreak()
#front_title[Abstract]

#block[
  #set text(lang: "en")
  #set par(first-line-indent: (amount: 1cm, all: true), justify: true)
  This project develops a console-based simulation for motorcycle and car
  parking on a university campus. The system processes check-in and check-out,
  calculates configurable fees, separates student and lecturer zones, finds a
  suitable parking slot, handles full-capacity situations, and retrieves
  licence plates approximately from noisy camera logs.

  The implementation coordinates custom data structures rather than presenting
  them as isolated exercises. Separate-chaining hash tables maintain card and
  plate indices; linked queues preserve waiting order; a linked stack restores
  blocker vehicles in a narrow lane; binary min-heaps support Dijkstra routing
  and overflow priority; an adjacency-list graph models the parking map; and
  Merge Sort provides deterministic ordering. A two-row Levenshtein dynamic
  programme ranks plate candidates, while system-wide invariants detect
  inconsistent state transitions.

  The team rebuilt and ran the submitted revision on August 7, 2026, using
  Windows with GCC 16.1.0 from MSYS2 UCRT64. The strict build completed without
  warnings, all 24 executable test groups passed, and the deterministic
  scenario ended in a valid state. Sanitizer status is `NOT_PROVIDED` because
  the current linker toolchain lacks the required runtimes; no PASS result is
  inferred from an earlier run. These results are reproducible evidence for
  the tested scope, not proof that every possible input is defect-free.

  #v(0.3cm)
  #set par(first-line-indent: 0pt, justify: false)
  *Keywords:* data structures; shortest path; hash table; queue; heap; stack;
  edit distance; #box[C++17].
]

#pagebreak()
#front_title[Mục lục]
#block[
  #set text(size: 9.2pt)
  #set par(first-line-indent: 0pt, leading: 0.3em, spacing: 0.04em)
  #outline(title: none, depth: 2, indent: auto)
]

#pagebreak()
#front_title[Danh mục hình]
#block[
  #set text(size: 9.5pt)
  #set par(first-line-indent: 0pt, leading: 0.38em, spacing: 0.09em)
  #outline(title: none, target: figure.where(kind: "diagram"))
]

#v(0.65cm)
#front_title[Danh mục bảng]
#block[
  #set text(size: 9.5pt)
  #set par(first-line-indent: 0pt, leading: 0.38em, spacing: 0.09em)
  #outline(title: none, target: figure.where(kind: table))
]

#front_title[Danh mục chữ viết tắt]

#figure(
  book_table(
    (2.5cm, 4.8cm, 8.0cm),
    ([Ký hiệu], [Thuật ngữ], [Ý nghĩa trong đồ án]),
    (
      ([ADT], [Abstract Data Type], [Kiểu dữ liệu trừu tượng]),
      ([ASan], [AddressSanitizer], [Phát hiện lỗi truy cập bộ nhớ trong ca chạy]),
      ([BFS], [Breadth-First Search], [Tìm đường ít cạnh trên đồ thị không trọng số]),
      ([CSV], [Comma-Separated Values], [Định dạng dữ liệu bản đồ và camera]),
      ([DP], [Dynamic Programming], [Quy hoạch động cho edit distance]),
      ([FIFO / LIFO], [First In First Out / Last In First Out], [Quy tắc của Queue / Stack]),
      ([STL], [Standard Template Library], [Thư viện chuẩn C++]),
      ([UBSan], [UndefinedBehaviorSanitizer], [Phát hiện hành vi không xác định]),
    ),
    align: (center, left, left),
  ),
  kind: "front-table",
  supplement: none,
  numbering: none,
  caption: [Các chữ viết tắt sử dụng trong báo cáo],
)

// ===========================================================================
// NỘI DUNG
// ===========================================================================

#pagebreak()
#set page(footer: body_footer)
#counter(page).update(1)
#counter(heading).update(0)

= Tổng quan bài toán và yêu cầu

== Bối cảnh và phát biểu bài toán

Bãi giữ xe trong khuôn viên trường có ba đặc trưng làm bài toán phức tạp hơn
một ứng dụng quản lý bản ghi thông thường. Thứ nhất, xe vào và ra liên tục nên
trạng thái ô đỗ, mã thẻ và biển số phải được cập nhật đồng bộ. Thứ hai, các lối
đi có độ dài khác nhau; tuyến có ít cạnh hơn chưa chắc ngắn hơn theo mét. Thứ
ba, bãi có thể quá tải, camera có thể tạo chuỗi biển số nhiễu và sinh viên có
thể phải đỗ tạm trong khu Giảng viên.

Đồ án mô hình hóa toàn bộ chu trình từ dữ liệu cổng vào tới lịch sử check-out.
#ref(<fig:system-overview>) đặt các cấu trúc dữ liệu vào đúng vị trí nghiệp
vụ, qua đó cho thấy đây không phải tập hợp các bài demo ADT rời rạc.

#figure(
  image("assets/generated/fig07_end_to_end_evidence.svg", width: 100%),
  kind: "diagram",
  supplement: [Hình],
  caption: [Chu trình nghiệp vụ end-to-end và điểm tham gia của các CTDL],
) <fig:system-overview>
#source_note[Hình tổng hợp từ đặc tả nghiệp vụ, bộ dữ liệu CSV và kết quả thực nghiệm.]

== Đầu vào, đầu ra và tác nhân

#figure(
  book_table(
    (2.5cm, 5.8cm, 6.8cm),
    ([Nhóm], [Đầu vào], [Đầu ra kiểm chứng được]),
    (
      ([Bản đồ], [`nodes.csv`, `edges.csv`], [Graph 17 nút, 17 cạnh hai chiều; tuyến và ô đích]),
      ([Nghiệp vụ], [Yêu cầu check-in/check-out], [Phiên gửi, phí, Queue hoặc relocation plan]),
      ([Camera], [`camera_logs.csv`, chuỗi truy vấn], [Tối đa ba biển số đang hoạt động gần nhất]),
      ([Kiểm thử], [Chương trình và dữ liệu mẫu], [24 nhóm test, kịch bản tích hợp và invariant]),
    ),
    align: (left, left, left),
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Phạm vi dữ liệu vào và đầu ra của hệ thống],
) <tbl:scope>

Hai tác nhân nghiệp vụ là Sinh viên và Giảng viên; mỗi tác nhân có thể gửi xe
máy hoặc ô tô tại một cổng hợp lệ. Người vận hành xác nhận relocation khi cần
di dời xe, nhưng không sửa trực tiếp Hash Table, Graph hoặc Queue.

== Yêu cầu cơ bản và nâng cao

#figure(
  book_table(
    (2.2cm, 5.8cm, 4.5cm, 2.6cm),
    ([Mức], [Nhóm chức năng], [CTDL / giải thuật], [Bằng chứng]),
    (
      ([Cơ bản], [Đọc tệp; check-in/out; tính phí; tra cứu; bãi đầy; dẫn đường], [Hash Table; Queue; Graph; BFS; Dijkstra], [R01–R13]),
      ([Nâng cao], [Camera nhiễu; đỗ tràn; dãy hẹp; rollback; invariant; lịch sử], [Levenshtein; Min-Heap; Stack; Merge Sort], [R14–R25]),
    ),
    align: (left, left, left, center),
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Yêu cầu cơ bản và nâng cao được tích hợp trong cùng chương trình],
) <tbl:levels>

Các ADT trọng tâm gồm Hash Table, Linked Queue, Linked Stack, Binary Min-Heap
và Merge Sort đều được nhóm tự hiện thực. Những cấu trúc này không được thay
bằng container tương đương của STL; thư viện chuẩn chỉ hỗ trợ chuỗi, mảng động,
nhập/xuất và thời gian trong chương trình C++17 [5].

== Ràng buộc, giả định và tiêu chí nghiệm thu

- Bản đồ là Graph thưa, cạnh có trọng số dương và hỗ trợ nhiều cổng.
- Phí 5.000 VND/giờ bắt đầu cho xe máy và 15.000 VND/giờ bắt đầu cho ô tô là
  cấu hình dữ liệu kiểm thử, không được diễn giải là biểu phí chính thức.
- Chương trình chạy một tiến trình, chưa mô hình hóa nhiều check-in đồng thời.
- Camera và cổng là dữ liệu mô phỏng; không có phần cứng hoặc cơ sở dữ liệu.
- Một chức năng chỉ được xem là hoàn thành khi có hiện thực, test/demo chạy lại
  được và trạng thái cuối không vi phạm invariant.

#callout(
  [Tiêu chí hoàn thành của bản nộp],
  [Build nghiêm ngặt phải sạch cảnh báo; 24 nhóm kiểm thử phải đạt; demo phải
   tái hiện được phản ví dụ BFS/Dijkstra, fuzzy search, Queue/Heap/Stack và kết
   thúc ở trạng thái thỏa invariant; ma trận R01–R25 phải truy vết tới thuật
   toán và bằng chứng cụ thể.],
  tone: "green",
)

== Cấu trúc báo cáo

Chương 2 phân tích nghiệp vụ và quan hệ trạng thái. Chương 3 trình bày lựa chọn
CTDL, giải thuật, mã giả và độ phức tạp. Chương 4 mô tả dữ liệu cùng kịch bản
thực nghiệm. Chương 5 đưa ra bằng chứng kiểm thử và giới hạn suy luận. Chương 6
đánh giá mức độ hoàn thành, hạn chế và hướng phát triển.

= Phân tích nghiệp vụ và thiết kế hệ thống

== Quy tắc phân khu và ưu tiên

Hệ thống có hai khu, mỗi khu có ô riêng cho xe máy và ô tô. Chính sách được
thực hiện theo năm quy tắc:

1. Sinh viên ưu tiên khu Sinh viên; chỉ đỗ tràn khu Giảng viên khi khu Sinh
   viên hết ô phù hợp và không có Giảng viên cùng loại xe đang chờ.
2. Giảng viên chỉ sử dụng khu Giảng viên.
3. Khi ô Sinh viên trống, xe ở trạng thái `Holding` được đưa về trước xe đang
   chờ tại cổng.
4. Khi ô Giảng viên trống, ưu tiên pending relocation, sau đó Queue Giảng viên;
   chỉ khi không còn nhu cầu Giảng viên mới nhận sinh viên đỗ tràn.
5. Mọi trường hợp hòa dùng mã ô hoặc sequence để kết quả có thể lặp lại.

Thứ tự này là một phần của đặc tả, không phải hiệu ứng ngẫu nhiên của cấu trúc
dữ liệu. Queue giải quyết “đến trước”, Min-Heap giải quyết “ưu tiên nhỏ nhất”,
còn Stack chỉ giải quyết thứ tự vật lý khi tháo và hoàn nguyên xe chắn.

== Kiến trúc và phạm vi trạng thái

Kiến trúc ở #ref(<fig:system-overview>) gồm bốn tầng khái niệm: dữ liệu đầu
vào; kiểm tra và chuẩn hóa; điều phối nghiệp vụ; CTDL–giải thuật. Kết quả cuối
cùng được ghi vào phiên gửi xe, lịch sử và trạng thái ô. Chỉ tầng điều phối
được phép xác nhận một chuyển trạng thái hoàn chỉnh; các ADT cung cấp thao tác
lưu trữ, thứ tự và tìm đường nhưng không tự quyết định chính sách phân khu.

#figure(
  book_table(
    (3.2cm, 5.2cm, 6.5cm),
    ([Tầng], [Vai trò], [Ranh giới trách nhiệm]),
    (
      ([Dữ liệu], [Bản đồ, camera, phí, yêu cầu vào/ra], [Không tự thay đổi trạng thái bãi]),
      ([Kiểm tra], [Chuẩn hóa và phát hiện dữ liệu không hợp lệ], [Chỉ chuyển tiếp đầu vào hợp lệ]),
      ([Điều phối], [Áp dụng phân khu, ưu tiên và giao dịch], [Xác nhận đồng thời session, ô và hai chỉ mục]),
      ([CTDL–giải thuật], [Hash, Queue, Heap, Stack, Graph, Merge Sort], [Bảo đảm thao tác và thứ tự đã đặc tả]),
    ),
    align: (left, left, left),
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Phân lớp trách nhiệm của hệ thống],
) <tbl:architecture>

== Mô hình dữ liệu và các quan hệ nhất quán

#figure(
  book_table(
    (3.1cm, 5.5cm, 6.3cm),
    ([Quan hệ], [Điều kiện], [Ý nghĩa]),
    (
      ([Hai chỉ mục Hash], [Mã thẻ trỏ tới đúng phiên; biển số trỏ ngược về đúng mã thẻ], [Tra cứu hai chiều không mâu thuẫn]),
      ([Phiên Parked], [Phiên và ô đỗ tham chiếu lẫn nhau theo quan hệ một–một], [Một xe chiếm đúng một ô hợp lệ]),
      ([Phiên Holding], [Phiên còn hoạt động nhưng không chiếm ô], [Thời gian gửi xe không bị ngắt khi relocation]),
      ([Yêu cầu chờ], [Chưa tạo phiên và chưa bắt đầu tính phí], [Queue không được tính như xe đã đỗ]),
    ),
    align: (left, left, left),
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Các quan hệ nhất quán giữa chỉ mục, phiên, ô đỗ và hàng chờ],
) <tbl:data-consistency>

Phiên gửi xe chỉ có hai trạng thái `Parked` và `Holding`. `Queued`, `Rejected`
và `RelocationRequired` là kết quả của quyết định check-in, không phải trạng
thái phiên. Yêu cầu Giảng viên đang chờ xác nhận chưa chiếm ô, chưa có trong hai
Hash Table và chưa bắt đầu tính phí.

== Bản đồ Graph thực nghiệm

#figure(
  image("assets/generated/fig01_parking_topology.svg", width: 100%),
  kind: "diagram",
  supplement: [Hình],
  caption: [Bản đồ thực nghiệm sinh từ `nodes.csv` và `edges.csv`],
) <fig:parking-map>
#source_note[Nguồn dữ liệu: 17 node, 17 cạnh khai báo hai chiều; trọng số là mét.]

#ref(<fig:parking-map>) thể hiện đúng hai cổng, bốn nhánh khu–loại xe và 11
ô đỗ trong dữ liệu mẫu. Mỗi dòng cạnh hai chiều được nạp thành hai cung, nên
Graph trong bộ nhớ có 34 cung. Bản đồ thưa phù hợp adjacency list với bộ nhớ
$O(V+E)$ hơn ma trận kề $O(V^2)$ [4].

== Luồng check-in và check-out

#figure(
  image("assets/generated/fig03_checkin_decision_flow.svg", width: 100%),
  kind: "diagram",
  supplement: [Hình],
  caption: [Lưu đồ quyết định check-in với bốn kết quả nghiệp vụ],
) <fig:checkin>

Check-in trước hết chuẩn hóa dữ liệu và chống trùng cả thẻ lẫn biển số. Sau đó,
Dijkstra tìm ô đúng khu và loại xe; chính sách phân khu mới quyết định cho đỗ,
đỗ tràn, tạo relocation plan hay đưa vào Queue. #ref(<fig:checkin>) tách
rõ nhánh Sinh viên và Giảng viên để tránh mô tả sai rằng mọi xe dùng chung một
hàng chờ.

Check-out tra phiên qua Hash Table, từ chối thời điểm ra trước thời điểm vào,
tính phí, giải phóng ô, xóa đồng bộ hai chỉ mục và ghi lịch sử. Sức chứa vừa
giải phóng được phân phối lại theo thứ tự ở mục 2.1 trước khi nhận yêu cầu mới.

== Overflow và relocation hai pha

#figure(
  image("assets/generated/fig04_relocation_transaction.svg", width: 100%),
  kind: "diagram",
  supplement: [Hình],
  caption: [Relocation hai pha: lập kế hoạch, xác nhận, revalidate và commit/rollback],
) <fig:relocation>

Pha 1 chỉ chọn sinh viên overflow có thể tiếp cận và lập thứ tự xe chắn; chưa
thay đổi ô đỗ. Pha 2 kiểm tra lại mã thẻ, biển số, xe mục tiêu, đường đi, ô và
các xe chắn. Nếu có một ô Giảng viên cùng loại trống trước xác nhận, yêu cầu
được cấp trực tiếp và kế hoạch cũ bị hủy; nếu một điều kiện giao dịch không còn
đúng, hệ thống khôi phục snapshot trước commit. Thời điểm vào của Giảng viên
chỉ được gán khi commit; ứng viên overflow vẫn ở Heap trong pha lập kế hoạch,
vì vậy thời gian chờ không bị tính phí và hủy kế hoạch không làm mất thứ tự ưu
tiên.

== Invariant của hệ thống

Sau mỗi chuỗi thay đổi trạng thái, hệ thống kiểm tra 11 điều kiện nhất quán; các
nhóm chính được tóm tắt trong #ref(<tbl:invariants>).

#figure(
  book_table(
    (3.5cm, 7.3cm, 4.3cm),
    ([Miền trạng thái], [Điều kiện bắt buộc], [Lỗi được phát hiện]),
    (
      ([Hai Hash], [Cùng kích thước; card ↔ plate đúng], [Thiếu, trùng, lệch]),
      ([Session ↔ slot], [Quan hệ một-một và trỏ ngược đúng], [Hai xe một ô; session mồ côi]),
      ([Tương thích], [Ô enabled; đúng loại xe và khu], [Xe sai ô hoặc ô bị khóa]),
      ([Holding], [Không slot; đúng một node Queue khu tạm], [Vừa giữ ô vừa ở khu tạm]),
      ([Waiting/pending], [Đúng vai trò–loại; chưa có session], [Yêu cầu lặp hoặc vượt ưu tiên]),
      ([Đếm tổng], [$|S| = |P| = |O| + |H|$], [Số phiên/biển/ô lệch]),
    ),
    align: (left, left, left),
    size: 8.5pt,
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Các nhóm invariant liên kết trạng thái toàn hệ thống],
) <tbl:invariants>

= Thiết kế cấu trúc dữ liệu và giải thuật

== Tiêu chí lựa chọn

Mỗi CTDL được chọn từ thao tác thường xuyên nhất và quy tắc thứ tự cần bảo toàn.
#ref(<tbl:ds-choice>) đồng thời nêu phương án không chọn để làm rõ quyết
định thiết kế, thay vì chỉ liệt kê tên cấu trúc.

#figure(
  book_table(
    (2.7cm, 4.3cm, 3.7cm, 4.4cm),
    ([CTDL], [Vai trò], [Thao tác / Big O], [Lý do và phương án không chọn]),
    (
      ([Hash Table], [Hai chỉ mục card và plate], [TB kỳ vọng $O(1)$; xấu $O(n)$], [Tránh quét tuyến tính $O(n)$; separate chaining hỗ trợ xóa trực tiếp]),
      ([Linked Queue], [Waiting và Holding], [enqueue/dequeue $O(1)$], [Biểu diễn FIFO; tách 4 queue để tránh head-of-line blocking]),
      ([Binary Min-Heap], [Dijkstra và overflow], [top $O(1)$; push/pop $O(log n)$], [Lấy min tốt hơn quét lại toàn bộ ứng viên]),
      ([Linked Stack], [Xe chắn trong dãy hẹp], [push/pop $O(1)$], [Hoàn nguyên đúng LIFO; Queue cho sai thứ tự]),
      ([Adjacency list], [Bản đồ bãi xe thưa], [Duyệt $O(V+E)$], [Bộ nhớ $O(V+E)$ thay vì ma trận $O(V^2)$]),
      ([Merge Sort], [Fuzzy và lịch sử], [$O(n log n)$; ổn định], [Kết quả xác định; tránh cận xấu $O(n^2)$ của Quick Sort cơ bản]),
    ),
    align: (left, left, center, left),
    size: 8.9pt,
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Lựa chọn cấu trúc dữ liệu theo nghiệp vụ và độ phức tạp],
) <tbl:ds-choice>

Các cận trung bình của Hash Table giả định hàm băm phân phối khóa phù hợp; ngưỡng
rehash 0,75 là quyết định cấu hình của hiện thực, không phải một chuẩn tối ưu
phổ quát [4].

== Hash Table separate chaining

Hệ thống duy trì ánh xạ mã thẻ → phiên gửi xe để check-out và biển số chuẩn
hóa → mã thẻ để chống một biển số check-in hai lần. Mỗi bucket là một danh
sách liên kết đơn. Khi hệ số tải dự kiến vượt 0,75, các phần tử được phân phối
lại sang $2B+1$ bucket.

#figure(
  book_table(
    (2.2cm, 4.8cm, 2.2cm, 4.8cm),
    ([Bucket cũ], [Chuỗi khóa], [Bucket mới], [Chuỗi khóa sau phân phối lại]),
    (
      ([0], [$K_1 arrow.r K_8$], [0], [$K_8$]),
      ([1], [$emptyset$], [1], [$K_1$]),
      ([$dots$], [$dots$], [$dots$], [$dots$]),
      ([$B-1$], [$K_4$], [$2B$], [$K_4$]),
    ),
    align: (center, center, center, center),
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Minh họa separate chaining trước và sau rehash],
) <fig:hash-rehash>

Điều kiện kiểm tra trước khi chèn là $(n+1)/B > 0,75$. Chỉ số bucket mới luôn
được tính lại từ khóa; không giữ nguyên chỉ số của bảng cũ.

#figure(
  [
    *Đầu vào:* khóa `key`, giá trị `value`; *Đầu ra:* thành công hoặc thất bại.

    ```text
    01  nếu Find(key) ≠ NIL                         → trả về SAI
    02  nếu bucketCount = 0                        → khởi tạo 17 bucket
    03  nếu (size + 1) / bucketCount > 0,75        → Rehash(2B + 1)
    04  i ← Hash(key) mod bucketCount
    05  node ← Node(key, value)
    06  node.next ← bucket[i]; bucket[i] ← node
    07  size ← size + 1                            → trả về ĐÚNG
    ```
  ],
  kind: "algorithm",
  supplement: [Thuật toán],
  caption: [Chèn khóa và kích hoạt rehash trước khi vượt ngưỡng],
) <alg:hash>

== Queue, Min-Heap và Stack

#figure(
  book_table(
    (2.8cm, 3.2cm, 4.5cm, 3.5cm),
    ([Cấu trúc], [Quy tắc], [Khóa/thứ tự], [Vai trò nghiệp vụ]),
    (
      ([Linked Queue], [FIFO], [`WAIT1 → WAIT2 → WAIT3`], [Xe đến trước được xét trước]),
      ([Binary Min-Heap], [Giá trị nhỏ nhất], [Thời điểm → sequence → mã thẻ], [Chọn đường hoặc ứng viên ưu tiên]),
      ([Linked Stack], [LIFO], [`LM02 → LM01`], [Hoàn nguyên xe chắn theo thứ tự ngược]),
    ),
    align: (left, center, left, left),
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Ba quy tắc thứ tự được dùng trong hệ thống],
) <fig:qhs>

Queue có bốn phiên bản độc lập cho Sinh viên/Giảng viên và xe máy/ô tô; Queue
`Holding` lưu phiên đã hoạt động nhưng tạm không chiếm ô. Binary Min-Heap dùng
khóa khoảng cách–mã nút cho Dijkstra và thời điểm–sequence–mã thẻ cho overflow.
Stack không chọn ứng viên; nó chỉ bảo toàn thứ tự thao tác vật lý.

== Graph, BFS và Dijkstra

BFS duyệt theo lớp bằng Linked Queue nên tối thiểu số cạnh. Dijkstra dùng
Binary Min-Heap và cộng trọng số dương để tối thiểu tổng mét [4], [7]. Với cạnh
$(u,v)$, phép relax là

#math.equation(
  block: true,
  numbering: "(1)",
)[
  $d(v) arrow.l min(d(v), d(u) + w(u, v)).$
] <eq:dijkstra-relax>

Biến thể sử dụng lazy entry thay cho thao tác decrease-key: chỉ đưa một cặp mới
vào Heap khi khoảng cách giảm nghiêm ngặt; cặp cũ bị bỏ khi lấy ra nếu không
còn khớp nhãn khoảng cách hiện thời. Khi hai đường bằng nhau, nút cha có mã nhỏ
hơn được chọn để kết quả xác định.

#figure(
  image("assets/generated/fig02_bfs_vs_dijkstra.svg", width: 100%),
  kind: "diagram",
  supplement: [Hình],
  caption: [BFS 20 m và Dijkstra 10 m trên cùng dữ liệu cạnh],
) <fig:bfs-dijkstra>

#ref(<fig:bfs-dijkstra>) là phản ví dụ trực tiếp cho việc dùng BFS làm
đường ngắn nhất theo mét. BFS chọn cạnh `GATE_A → LM01` vì chỉ có một cạnh,
nhưng cạnh này dài 20 m. Dijkstra chọn
`GATE_A → J0 → JL → LM01`, ba cạnh nhưng tổng chỉ 10 m.

#figure(
  [
    *Đầu vào:* đỉnh xuất phát `start`, đỉnh đích `goal`; *Đầu ra:* đường có ít
    cạnh nhất hoặc không tìm thấy.

    ```text
    01  đánh dấu mọi đỉnh là chưa thăm; parent[*] ← NIL
    02  visited[start] ← ĐÚNG; Enqueue(queue, start)
    03  trong khi queue không rỗng
    04    u ← Dequeue(queue)
    05    nếu u = goal thì dựng đường qua parent và trả về
    06    với mỗi đỉnh kề v của u theo thứ tự mã tăng dần
    07      nếu visited[v] = SAI
    08        visited[v] ← ĐÚNG; parent[v] ← u
    09        Enqueue(queue, v)
    10  trả về KHÔNG_TÌM_THẤY
    ```
  ],
  kind: "algorithm",
  supplement: [Thuật toán],
  caption: [BFS tìm đường tối thiểu số cạnh bằng Linked Queue],
) <alg:bfs>

#figure(
  [
    *Đầu vào:* cổng `start`, khu và loại xe; *Đầu ra:* ô phù hợp gần nhất và path.

    ```text
    01  distance[start] ← 0; push(heap, (0, start))
    02  trong khi heap không rỗng
    03    (du, u) ← popMin(); nếu du ≠ distance[u] thì tiếp tục
    04    với mỗi cạnh hợp lệ (u, v, w > 0)
    05      nếu du > INF − w thì tiếp tục
    06      candidate ← du + w
    07      nếu candidate < distance[v]
    08        distance[v] ← candidate; parent[v] ← u
    09        push(heap, (candidate, v))
    10      ngược lại nếu bằng nhau và parent mới nhỏ hơn
    11        chỉ cập nhật parent[v]
    12  quét mọi ô trống đúng khu/loại; chọn (distance, slotId) nhỏ nhất
    13  dựng path ngược qua parent và trả kết quả
    ```
  ],
  kind: "algorithm",
  supplement: [Thuật toán],
  caption: [Dijkstra tới ô phù hợp với lazy heap và tie-break xác định],
) <alg:dijkstra>

Điểm quan trọng ở dòng 12 là Dijkstra hoàn tất nhãn khoảng cách rồi mới chọn
trong toàn bộ ô phù hợp; thuật toán không dừng ở ô đầu tiên được quan sát. Với
lazy heap, Heap có thể chứa $O(E)$ entry; cận của biến thể là
$O((V+E) log E)$, bộ nhớ
$O(V+E)$.

== Levenshtein và Merge Sort cho Fuzzy Search

Biển số được viết hoa và loại bỏ khoảng trắng, dấu chấm, dấu gạch. Với hai chuỗi
độ dài $m$ và $ell$, truy hồi Wagner–Fischer [6] là

#math.equation(
  block: true,
  numbering: "(1)",
)[
  $d_(i,j) = min(
    d_(i-1,j) + 1,
    d_(i,j-1) + 1,
    d_(i-1,j-1) + c_(i,j)
  ),$
]
trong đó $c_(i,j)=0$ nếu hai ký tự bằng nhau, ngược lại bằng 1. Hiện thực chỉ
giữ hai hàng nên dùng $O(min(m, ell))$ bộ nhớ.

#figure(
  image("assets/generated/fig06_fuzzy_search_evidence.svg", width: 100%),
  kind: "diagram",
  supplement: [Hình],
  caption: [Từ log camera nhiễu tới Top-3 biển số có thể giải thích],
) <fig:fuzzy>

Đầu vào thật `59-X1.123.4S` được chuẩn hóa thành `59X11234S`. Hạng đầu
`59X112345` cách một phép thay `S → 5`; hai ứng viên có cùng distance được
Merge Sort theo biển số rồi card ID, làm kết quả demo lặp lại được. Chi phí
Fuzzy Search trên $N$ session là $O(N m ell + N log N)$.

#figure(
  [
    *Đầu vào:* truy vấn `q`, tập session hoạt động; *Đầu ra:* tối đa ba kết quả.

    ```text
    01  q' ← NormalizePlate(q)
    02  results ← rỗng
    03  với mỗi session đang hoạt động s
    04    p ← NormalizePlate(s.plate)
    05    d ← LevenshteinTwoRows(q', p)
    06    thêm (d, p, s.cardId) vào results
    07  MergeSort(results, khóa = distance → plate → cardId)
    08  trả về min(3, |results|) phần tử đầu
    ```
  ],
  kind: "algorithm",
  supplement: [Thuật toán],
  caption: [Pipeline Fuzzy Search với thứ tự tie-break xác định],
) <alg:fuzzy>

== Chọn overflow reachable

Root của Heap overflow có thể ở một thành phần Graph mà cổng hiện tại không đi
tới. Hàm chọn ứng viên lần lượt loại entry stale, tạm đưa entry hợp lệ nhưng
unreachable vào buffer, giữ nguyên ứng viên reachable đầu tiên, rồi chèn lại
toàn bộ buffer trước khi trả về.

#figure(
  [
    *Đầu vào:* loại xe `type`, cổng `gate`; *Đầu ra:* ứng viên sớm nhất reachable.

    ```text
    01  buffer ← rỗng; candidate ← NIL
    02  trong khi overflowHeap không rỗng
    03    e ← top(heap)
    04    nếu session/slot của e đã stale       → pop và tiếp tục
    05    nếu Dijkstra(gate, e.slot) reachable  → candidate ← e; dừng
    06    buffer.push(pop(heap))
    07  với mỗi e trong buffer                  → push(heap, e)
    08  trả về candidate
    ```
  ],
  kind: "algorithm",
  supplement: [Thuật toán],
  caption: [Chọn overflow reachable mà không làm mất ứng viên ở component khác],
) <alg:overflow>

Trường hợp xấu kiểm tra $o$ entry, mỗi entry có thể chạy Dijkstra và được
pop/push lại; cận là $O(o(V+E)log E + o log o)$. Đây là cận suy ra từ biến thể
đang cài, không phải cận chung cho mọi thiết kế Priority Queue.

== Linked Stack cho dãy hẹp

#figure(
  image("assets/generated/fig05_narrow_lane_relocation.svg", width: 100%),
  kind: "diagram",
  supplement: [Hình],
  caption: [Diễn tiến trạng thái dãy hẹp: tháo xe chắn, relocation và rehome],
) <fig:narrow-lane>

Xe sinh viên mục tiêu ở `LM03` bị `LM01` và `LM02` chắn. Hệ thống push
`LM01`, rồi `LM02`; sau khi đưa mục tiêu sang `Holding`, Stack pop `LM02`, rồi
`LM01`. Như vậy LIFO khôi phục đúng thứ tự ban đầu. Với $S$ ô phải quét và $k$
xe chắn, lập kế hoạch có thời gian $O(S+k log k)$ và bộ nhớ $O(k)$.

= Dữ liệu và kịch bản thực nghiệm

== Phạm vi hiện thực

Hệ thống được xây dựng hoàn toàn bằng C++17 và chạy dưới dạng chương trình
console. Phần tương tác đồ họa không thuộc phạm vi yêu cầu học phần. Báo cáo
tập trung vào mô hình dữ liệu, CTDL, mã giả, flowchart và kết quả thực nghiệm;
phần mã nguồn được bàn giao riêng để biên dịch và chấm chạy.

== Đọc và kiểm tra dữ liệu

Bản đồ được nạp vào một Graph tạm. Chỉ khi toàn bộ node và cạnh hợp lệ thì
Graph mới được chấp nhận; vì vậy một cạnh lỗi không làm hỏng trạng thái bản đồ
đang dùng. Mã node phải duy nhất, cạnh phải tham chiếu node tồn tại và có trọng
số dương. Bộ đọc CSV hỗ trợ trường có dấu ngoặc kép; log camera được đọc riêng
rồi chuẩn hóa trước khi tìm kiếm.

#figure(
  book_table(
    (3.1cm, 4.4cm, 3.0cm, 4.8cm),
    ([Tệp], [Nội dung thực nghiệm], [Số lượng], [Kiểm tra quan trọng]),
    (
      ([`nodes.csv`], [Cổng, giao lộ, ô đỗ, khu, loại xe, lane/depth], [17 node; 11 ô], [ID, enum, loại node và thuộc tính ô]),
      ([`edges.csv`], [Cạnh hai chiều có trọng số mét], [17 dòng; 34 cung], [Hai đầu tồn tại; trọng số dương]),
      ([`camera_logs.csv`], [Chuỗi biển số mô phỏng có nhiễu], [4 bản ghi], [Timestamp, camera ID, chuỗi đọc]),
      ([`fees.cfg`], [Mức phí theo mỗi giờ bắt đầu], [2 loại xe], [Khóa bắt buộc và giá trị dương]),
    ),
    align: (left, left, center, left),
    size: 9pt,
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Bộ dữ liệu đi kèm phiên bản nộp],
) <tbl:data>

== Cấu hình và công thức tính phí

Gọi $Delta t=t_("out")-t_("in") >= 0$ là thời lượng theo giây và
$r_("type")$ là mức phí trên mỗi giờ bắt đầu. Hiện thực làm tròn theo phút rồi
theo giờ:

#math.equation(
  block: true,
  numbering: "(1)",
)[
  $M = ceil(Delta t / 60), quad
  H = max(1, ceil(M / 60)), quad
  F = r_("type") dot H.$
] <eq:fee>

Vì vậy 59 và 60 phút đều tính một giờ, 61 phút tính hai giờ. Thuật toán từ chối
thời gian âm, mức phí không dương và phép nhân vượt miền số nguyên 64-bit.

#figure(
  book_table(
    (4.0cm, 4.2cm, 6.5cm),
    ([Loại xe], [Cấu hình/giờ bắt đầu], [Mốc biên được kiểm thử]),
    (
      ([Xe máy], [5.000 VND], [59 phút → 5.000; 60 phút → 5.000; 61 phút → 10.000]),
      ([Ô tô], [15.000 VND], [61 phút → 30.000 VND]),
    ),
    align: (center, center, left),
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Cấu hình phí của bộ dữ liệu kiểm thử],
) <tbl:fees>

== Kịch bản end-to-end xác định

Kịch bản tự động dùng đúng dữ liệu đi kèm và không phụ thuộc nhập tay. Các bước
quan trọng được trình bày ở #ref(<tbl:demo-timeline>); bản ghi chạy nguyên văn
được lưu ngoài báo cáo trong thư mục bằng chứng của gói nộp.

#figure(
  book_table(
    (1.1cm, 4.7cm, 5.0cm, 4.0cm),
    ([Bước], [Sự kiện], [CTDL / giải thuật quan sát], [Kết quả chính]),
    (
      ([1], [Nạp bản đồ và so sánh đường], [Graph; BFS; Dijkstra; Min-Heap], [20 m so với 10 m]),
      ([2], [Lấp ô và nhận sinh viên overflow], [Hash; Dijkstra; overflow Heap], [`SV-OVER` tại `LM03`]),
      ([3], [Bãi phù hợp đầy, xe tiếp theo chờ], [Linked Queue], [`SV-WAIT` vị trí 1]),
      ([4], [Giảng viên đến và xác nhận relocation], [Heap; Stack; giao dịch hai pha], [push LM01/LM02; pop ngược]),
      ([5], [Ô Sinh viên trống], [Holding Queue trước Waiting Queue], [Xe tạm được rehome trước]),
      ([6], [Tìm biển số camera và checkout], [Levenshtein; Merge Sort; Hash; phí], [Top-3; phí theo thời lượng]),
      ([7], [Kiểm tra trạng thái cuối], [Invariant], [7 session; 7/11 ô; PASS]),
    ),
    align: (center, left, left, left),
    size: 8.8pt,
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Kịch bản tích hợp liên kết chức năng với CTDL và kết quả quan sát],
) <tbl:demo-timeline>

Demo có vai trò giải thích tích hợp: mỗi cấu trúc dữ liệu xuất hiện ở một quyết
định nghiệp vụ cụ thể. Nó không thay bộ kiểm thử tự động; các nhánh biên và lỗi
được kiểm tra riêng ở Chương 5.

== Quản lý bộ nhớ và khả năng tái lập

Các node liên kết được quản lý theo nguyên tắc sở hữu duy nhất; vòng đời đối
tượng kết thúc tự động khi ADT bị hủy. Graph và Heap lưu dữ liệu theo giá trị,
không chia sẻ con trỏ tới vùng nhớ có thể thay đổi vị trí. Thiết kế này giảm rủi
ro rò rỉ và con trỏ treo. Kết luận thực nghiệm vẫn phải dựa trên các phép kiểm
chứng thực sự chạy được; khi thiếu runtime sanitizer, báo cáo phải ghi rõ giới
hạn thay vì suy diễn kết quả.

Gói nộp chỉ chứa mã nguồn, dữ liệu, tài liệu và hướng dẫn biên dịch; không kèm
binary dựng sẵn. Kết quả trên compiler hoặc hệ điều hành khác phải được xem là
một lần kiểm chứng mới, không tự động suy ra từ Windows/GCC.

= Kiểm thử và đánh giá kết quả

== Môi trường và phương pháp

Phiên bản cuối được kiểm chứng lại từ bản sao sạch của mã nguồn, không dựa trên
binary cũ. Môi trường và thời gian được ghi cụ thể trong
#ref(<tbl:environment>).

#figure(
  book_table(
    (4.0cm, 10.7cm),
    ([Thuộc tính], [Giá trị kiểm chứng]),
    (
      ([Thời gian], [07/08/2026 (UTC+7)]),
      ([Hệ điều hành], [Windows; PowerShell; MSYS2 UCRT64]),
      ([Trình biên dịch], [GCC 16.1.0]),
      ([Chuẩn và cờ], [C++17; `-Wall -Wextra -Wpedantic -Wconversion -Wshadow`]),
      ([Build tool], [GNU Make từ MSYS2]),
      ([Phạm vi], [biên dịch sạch; test thường; kịch bản tích hợp; sinh dữ liệu web]),
    ),
    align: (left, left),
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Môi trường của lần kiểm chứng cuối],
) <tbl:environment>

== Chiến lược kiểm thử nhiều lớp

#figure(
  image("assets/generated/fig08_test_coverage.svg", width: 100%),
  kind: "diagram",
  supplement: [Hình],
  caption: [Ma trận độ phủ của 24 nhóm kiểm thử từ ADT tới invariant],
) <fig:test-coverage>

Ma trận ở #ref(<fig:test-coverage>) nối từng nhóm yêu cầu với nhóm kiểm thử
liên quan, nhờ đó người đọc phân biệt được “có test” với “được test trực tiếp”.
Danh sách đủ 24 nhóm kiểm thử nằm ở Phụ lục B.

#figure(
  book_table(
    (3.0cm, 6.0cm, 5.7cm),
    ([Lớp kiểm thử], [Rủi ro được nhắm tới], [Ca tiêu biểu]),
    (
      ([Unit], [Sai thao tác cơ bản của ADT/thuật toán], [Collision/rehash; FIFO/LIFO; heap order; Merge Sort ổn định]),
      ([Boundary], [Lỗi ở biên thời gian, dữ liệu và số học], [59/60/61 phút; thời gian âm; cạnh âm; `INT64_MAX`]),
      ([Integration], [Các cấu trúc đúng riêng nhưng lệch trạng thái chung], [Check-in/out; overflow; relocation; rehome; invariant]),
      ([Stress], [Rehash nhiều lần và bảo toàn dữ liệu], [10.000 khóa; không dùng làm benchmark tốc độ]),
      ([Dynamic], [Truy cập bộ nhớ và hành vi không xác định], [ASan + UBSan khi toolchain có runtime]),
    ),
    align: (left, left, left),
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Mục tiêu của từng lớp kiểm thử],
) <tbl:test-strategy>

== Kết quả thực thi

#figure(
  book_table(
    (4.3cm, 4.0cm, 6.4cm),
    ([Phép kiểm chứng], [Kết quả quan sát], [Kết luận được phép]),
    (
      ([Biên dịch C++17 với cảnh báo nghiêm ngặt], [Hoàn tất; 0 cảnh báo], [Chương trình biên dịch được trên môi trường đã nêu]),
      ([Bộ kiểm thử thường], [24 PASS; 0 FAIL], [Các test unit, boundary, integration và stress đều đạt]),
      ([Kịch bản tích hợp xác định], [Invariant hợp lệ], [Chuỗi nghiệp vụ kết thúc ở trạng thái nhất quán]),
      ([Cấu hình ASan/UBSan], [`NOT_PROVIDED`], [Toolchain hiện tại thiếu `-lasan` và `-lubsan`; không công bố PASS]),
    ),
    align: (left, left, left),
    size: 9pt,
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Bằng chứng chạy của đúng phiên bản chương trình nộp],
) <tbl:results>

Bộ 24 test thường đã chạy đạt. Cấu hình ASan/UBSan không được cung cấp trong
lần kiểm chứng cuối vì linker toolchain hiện tại thiếu `-lasan` và `-lubsan`.
Do đó báo cáo ghi đúng trạng thái `NOT_PROVIDED`, không chuyển kết quả của lần
chạy khác thành PASS. Vai trò và giới hạn của hai sanitizer vẫn được đối chiếu
với tài liệu Clang [8], [9].

== Phân tích các kịch bản tiêu biểu

#figure(
  book_table(
    (3.3cm, 5.4cm, 6.0cm),
    ([Kịch bản], [Kết quả thực tế], [Ý nghĩa]),
    (
      ([Phí biên], [59/60/61 phút → 5.000/5.000/10.000 VND], [Xác nhận làm tròn mỗi giờ bắt đầu]),
      ([BFS vs Dijkstra], [Cùng LM01: 20 m vs 10 m], [Chứng minh cần tối ưu trọng số, không phải số cạnh]),
      ([Chống trùng], [`59X123456` và `59-X1.234.56` bị nhận là cùng biển], [Chuẩn hóa diễn ra trước Hash lookup]),
      ([Camera nhiễu], [Top-3 distance 1, 1, 2], [Levenshtein + Merge Sort có tie-break xác định]),
      ([Hai component], [Gate B bỏ qua `OVER_A`, chọn `OVER_B`; Gate A vẫn chọn lại `OVER_A`], [Buffer pop/reinsert không làm mất ứng viên]),
      ([Relocation stale], [Target checkout trước confirm; yêu cầu GV không mất], [Hai pha và revalidation hoạt động]),
      ([Ô tô end-to-end], [Overflow → relocation → Holding → rehome; phí 61 phút 30.000], [Phối hợp Graph, Heap, Stack, Queue và phí]),
    ),
    align: (left, left, left),
    size: 8.8pt,
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Các ca kiểm thử giải thích được và rủi ro tương ứng],
) <tbl:notable-tests>

== Độ phủ R01–R25

Tất cả 25 yêu cầu nguyên tử đều có vị trí hiện thực và ít nhất một bằng chứng
test/kịch bản. Một test có thể bao phủ nhiều yêu cầu, nên “25 yêu cầu” không
phải “25 test”; bộ kiểm thử hiện có 24 nhóm. Ma trận đủ 25 dòng ở Phụ lục A
giữ riêng từng ID.

== Giới hạn của bằng chứng

Kết quả thực thi mạnh trong phạm vi đồ án nhưng chưa cho phép suy luận quá mức:

- mức phí trong tệp cấu hình là dữ liệu kiểm thử, không đại diện biểu phí chính thức;
- camera, bản đồ và xe đều là dữ liệu mô phỏng, chưa có phần cứng thật;
- chưa fault-injection để buộc nhánh rollback do lỗi cấp phát chạy;
- chưa kiểm thử concurrency, persistence qua restart hoặc nhiều tiến trình;
- stress 10.000 khóa kiểm tra tính đúng, không phải benchmark throughput;
- ASan/UBSan chưa chạy được trên toolchain kiểm chứng cuối do thiếu runtime liên kết;
- chưa chạy CMake trong môi trường kiểm chứng hiện tại.

#callout(
  [Cách đọc kết quả],
  [“24/24 PASS” chứng minh 24 nhóm test đã chạy đạt trên phiên bản và môi trường
   đã ghi. “R01–R25 có bằng chứng” chứng minh độ phủ truy vết. Hai phát biểu này
   bổ sung nhau nhưng không thay thế kiểm thử trên mọi nền tảng hoặc mọi đầu
   vào có thể có.],
  tone: "amber",
)

= Kết luận và hướng phát triển

== Mức độ hoàn thành

Hệ thống đã tích hợp đầy đủ nhóm chức năng cơ bản và nâng cao của Đề tài 11
trong một chương trình C++17: đọc dữ liệu, check-in/check-out, tính phí, Queue
khi bãi đầy, Graph có trọng số, BFS/Dijkstra, camera fuzzy, overflow,
relocation hai pha, Stack dãy hẹp, lịch sử Merge Sort và invariant.

Các mục tiêu đều có dấu vết tương ứng: T01/T12/T22/T24 cho tra cứu và nhất
quán; T09/T10 cho dẫn đường; T13–T21 cho quá tải, Queue và relocation; T06/T08/
T19 cho camera; lần chạy 07/08/2026 cho biên dịch, test và sinh dữ liệu web. Ma trận
đầy đủ ở Phụ lục A cho phép kiểm tra ngược từ yêu cầu tới thuật toán và test.

== Đóng góp kỹ thuật chính

- Phối hợp nhiều ADT tự hiện thực qua một tầng điều phối có invariant, thay vì
  trình diễn từng cấu trúc độc lập.
- Đưa ra phản ví dụ dữ liệu thật cho BFS 20 m và Dijkstra 10 m.
- Tách Queue theo vai trò–loại xe và tách `Holding` khỏi waiting để bảo toàn ưu tiên.
- Chọn overflow sớm nhất trong tập reachable mà không làm mất entry ở component khác.
- Dùng transaction relocation hai pha, revalidation và rollback logic; thời
  điểm tính phí Giảng viên bắt đầu khi commit.
- Gắn R01–R25 tới thuật toán và bằng chứng chạy, đồng thời giới hạn đúng ý nghĩa
  của test và giới hạn kiểm chứng động.

== Hạn chế

Hệ thống hiện là prototype console một tiến trình, chưa lưu trạng thái sau khi
thoát và chưa kết nối camera/cổng thật. Levenshtein dùng chi phí đồng đều, chưa
hiệu chỉnh cặp dễ nhầm từ dữ liệu OCR thực. Khi nhiều overflow ở component
không reachable, hệ thống có thể chạy Dijkstra lặp lại. Một số nhánh loader và
rollback cấp phát chưa có fault-injection chuyên biệt.

== Hướng phát triển

1. Lưu snapshot hoặc database nhưng giữ ADT làm chỉ mục trong bộ nhớ.
2. Cache reachability/kết quả Dijkstra theo cổng khi bản đồ lớn.
3. Học trọng số nhầm ký tự từ dữ liệu camera thật và đánh giá precision/recall.
4. Bổ sung event queue hoặc transaction lock cho nhiều cổng đồng thời.
5. Thêm fault-injection, fuzzing CSV và benchmark có phương pháp.

// ===========================================================================
// TÀI LIỆU THAM KHẢO
// ===========================================================================

#pagebreak()
#heading(numbering: none)[Tài liệu tham khảo]
#set par(first-line-indent: 0pt, hanging-indent: 0.7cm, spacing: 0.34em)

[1] Bộ môn Máy tính và Hệ thống nhúng, “Danh sách liên kết, Stack và Queue,”
bài giảng học phần Cấu trúc dữ liệu và giải thuật, 2026.

[2] Bộ môn Máy tính và Hệ thống nhúng, “Min-Heap, Heap Sort và Shell Sort,”
bài giảng học phần Cấu trúc dữ liệu và giải thuật, 2026.

[3] Bộ môn Máy tính và Hệ thống nhúng, “Merge Sort, Radix Sort, tìm kiếm và sắp
xếp,” bài giảng học phần Cấu trúc dữ liệu và giải thuật, 2026.

[4] T. H. Cormen, C. E. Leiserson, R. L. Rivest, and C. Stein,
_Introduction to Algorithms_, 4th ed. Cambridge, MA, USA: MIT Press, 2022.

[5] ISO/IEC 14882:2017, _Programming Languages — C++_, 5th ed.,
International Organization for Standardization, Dec. 2017. Available:
#link("https://www.iso.org/standard/68564.html")[ISO catalogue entry].

[6] R. A. Wagner and M. J. Fischer, “The String-to-String Correction
Problem,” _Journal of the ACM_, vol. 21, no. 1, pp. 168–173, Jan. 1974,
doi: #link("https://doi.org/10.1145/321796.321811")[10.1145/321796.321811].

[7] E. W. Dijkstra, “A Note on Two Problems in Connexion with Graphs,”
_Numerische Mathematik_, vol. 1, pp. 269–271, 1959,
doi: #link("https://doi.org/10.1007/BF01386390")[10.1007/BF01386390].

[8] LLVM Project, “AddressSanitizer,” _Clang documentation_. Available:
#link("https://clang.llvm.org/docs/AddressSanitizer.html")[clang.llvm.org].

[9] LLVM Project, “UndefinedBehaviorSanitizer,” _Clang documentation_.
Available:
#link("https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html")[clang.llvm.org].

// ===========================================================================
// PHỤ LỤC
// ===========================================================================

#pagebreak()
#heading(numbering: none)[Phụ lục A — Ma trận truy vết R01–R25]

Ma trận dưới đây giữ nguyên từng yêu cầu nguyên tử. Ký hiệu T01–T24 theo thứ tự
danh sách 24 nhóm kiểm thử ở Phụ lục B.

#align(center)[*Bảng A.1. Ma trận yêu cầu — thuật toán — bằng chứng*]
#v(0.12cm)
#book_table(
  (0.9cm, 4.4cm, 4.5cm, 5.0cm),
  ([ID], [Yêu cầu], [CTDL / thuật toán], [Bằng chứng]),
  (
    ([R01], [Đọc bản đồ từ tệp], [Kiểm tra dữ liệu theo giao dịch], [T11; 17 node/34 cung]),
    ([R02], [Đọc log camera nhiễu], [CSV có quote và chuẩn hóa chuỗi], [T08 nạp 4 log; kịch bản dùng log thật]),
    ([R03], [Ánh xạ mã thẻ → phiên], [Hash Table separate chaining], [T01 collision/xóa/rehash; T12]),
    ([R04], [Chống trùng biển số], [Chuẩn hóa + Hash Table thứ hai], [T12 nhận diện hai định dạng cùng biển]),
    ([R05], [Check-in và thời gian vào], [Flowchart check-in + giao dịch trạng thái], [T12; kịch bản bước 2]),
    ([R06], [Check-out và giải phóng ô], [Hash lookup + cập nhật nhất quán], [T12, T13, T18, T20]),
    ([R07], [Tính phí tự động], [Làm tròn phút/giờ và kiểm tra tràn], [T07 mốc 59/60/61 phút]),
    ([R08], [Bãi đầy đưa xe vào Queue], [Linked Queue], [T13 ba xe và vị trí 1–3]),
    ([R09], [Không head-of-line blocking], [Bốn Queue vai trò × loại], [T21 ô tô chờ không cản xe máy]),
    ([R10], [Mô hình bãi xe], [Graph adjacency list], [T09, T10, T23; 17 node/34 cung]),
    ([R11], [Tìm ô gần nhất theo mét], [Dijkstra + Binary Min-Heap], [T09 = 10 m; T10 tie và biên số]),
    ([R12], [Minh họa BFS], [BFS + Linked Queue], [T09 = 20 m so với Dijkstra 10 m]),
    ([R13], [Tie-break xác định], [So khoảng cách rồi mã node/ô], [T10 tie ở ô và nút cha]),
    ([R14], [Fuzzy Search Top-3], [Levenshtein + Merge Sort], [T19 đủ hạng, distance và limit]),
    ([R15], [Chuẩn hóa biển số], [Viết hoa và loại ký tự phân cách], [T06, T12, T19]),
    ([R16], [Sinh viên overflow khu GV], [Chính sách phân khu + cờ overflow], [T14, T20; kịch bản bước 2]),
    ([R17], [Overflow sớm nhất reachable], [Min-Heap + buffer khôi phục], [T14 hai thành phần; ứng viên không mất]),
    ([R18], [Đưa xe chắn ra/hoàn nguyên], [Linked Stack], [T14 push LM01/LM02; pop LM02/LM01]),
    ([R19], [Xác nhận trước di dời], [Relocation hai pha + revalidation], [T14 phí sau xác nhận; T15; T16]),
    ([R20], [Ưu tiên xe khu tạm], [Linked Queue cho Holding], [T18, T20; kịch bản bước 5]),
    ([R21], [Báo cáo lịch sử], [Stable Merge Sort], [T05 và T22]),
    ([R22], [Nhất quán toàn hệ thống], [11 invariant liên miền], [Integration test và kịch bản cuối]),
    ([R23], [Giảm rủi ro lỗi bộ nhớ/UB], [RAII; ASan/UBSan khi có runtime], [`NOT_PROVIDED` trên toolchain kiểm chứng cuối]),
    ([R24], [Rehash và 10.000 khóa], [Ngưỡng 0,75 + phân phối lại], [T01 và T24]),
    ([R25], [Pending ưu tiên xe đến sau], [Chính sách sức chứa], [T15, T16, T17]),
  ),
  align: (center, left, left, left),
  size: 8.5pt,
)

#pagebreak()
#heading(numbering: none)[Phụ lục B — Danh sách 24 nhóm kiểm thử]

#set enum(numbering: "1.", indent: 0.7cm, body-indent: 0.25cm, spacing: 0.18em)
#text(size: 9.8pt)[
  + HashTable: collision, erase và rehash.
  + LinkedQueue: FIFO và vòng đời rỗng–có dữ liệu–rỗng.
  + LinkedStack: LIFO.
  + BinaryMinHeap: thứ tự ưu tiên.
  + MergeSort: ổn định khi khóa bằng nhau.
  + Chuẩn hóa chuỗi và Levenshtein.
  + Tính phí: mốc 59, 60, 61 phút và thời gian âm.
  + CSV có quote và camera log.
  + Dijkstra theo mét so với BFS theo số cạnh.
  + Tie-break theo mã slot, cạnh âm và biên `INT64_MAX`.
  + Transactional load khi file cạnh lỗi.
  + Check-in/check-out, trùng thẻ và trùng biển số.
  + Ba xe chờ được phục vụ đúng FIFO và queue position.
  + Heap chọn overflow reachable; Stack tạo hai thứ tự; hai component Graph.
  + Target checkout trước confirm không làm mất yêu cầu Giảng viên.
  + Pending relocation ưu tiên; hủy plan không làm mất ứng viên Heap.
  + Ô khu Giảng viên ưu tiên Queue Giảng viên trước Queue Sinh viên.
  + Xe khu tạm được ưu tiên trước Queue.
  + Fuzzy Search Top-3, tie-break và giới hạn kết quả.
  + Ô tô end-to-end: overflow, relocation, rehome và phí 61 phút.
  + Queue ô tô không chặn xe máy.
  + History Merge Sort và invariant sau chuỗi thao tác.
  + Input sai, ngày 31/02 và Graph không tới được.
  + Stress 10.000 khóa Hash Table.
]

#pagebreak()
#heading(numbering: none)[Phụ lục C — Nguồn dữ liệu của hệ hình kỹ thuật]

Các hình kỹ thuật được dựng lại ở định dạng vector từ dữ liệu và kết quả thực
nghiệm của chính đồ án. Hình không mô phỏng ảnh chụp bãi xe thật; vị trí node
chỉ phục vụ trình bày topology. Số liệu, trọng số, đường đi, thứ tự Stack và
kết quả kiểm thử không được suy đoán.

#figure(
  book_table(
    (5.0cm, 6.0cm, 3.7cm),
    ([Hình], [Nguồn dữ liệu], [Điểm kiểm chứng]),
    (
      ([Bản đồ topology], [`nodes.csv`, `edges.csv`], [17 node; trọng số và phân khu]),
      ([BFS và Dijkstra], [Kịch bản đường đi xác định], [20 m và 10 m]),
      ([Check-in], [Đặc tả phân khu và trạng thái], [Reject/Parked/Overflow/Queue]),
      ([Relocation], [Đặc tả giao dịch và ca kiểm thử], [Plan/confirm/revalidate/commit]),
      ([Dãy hẹp], [Lane/depth và kịch bản Stack], [LM01/LM02/LM03]),
      ([Fuzzy Search], [Log camera và Top-3 thực nghiệm], [Distance 1/1/2]),
      ([Luồng hệ thống], [Đặc tả + dữ liệu + kết quả], [Quan hệ giữa các CTDL]),
      ([Độ phủ], [R01–R25 và 24 nhóm test], [Ma trận truy vết]),
    ),
    align: (left, left, left),
    size: 8.8pt,
  ),
  kind: table,
  supplement: [Bảng],
  caption: [Nguồn có thể truy vết của hệ hình kỹ thuật],
)

Hướng dẫn biên dịch, bản ghi chạy nguyên văn và checksum của gói nộp được đặt
trong tài liệu kiểm chứng đi kèm, không chèn vào báo cáo học thuật.
