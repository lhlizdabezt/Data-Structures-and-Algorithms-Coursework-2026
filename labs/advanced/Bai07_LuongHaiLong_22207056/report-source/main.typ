#import "@preview/codly:1.3.0": *
#import "@preview/codly-languages:0.1.10": *
#import "config.typ": *

#set document(
  title: "Báo cáo thực hành Bài 07 - Stack và Queue",
  author: meta.student,
)

#set page(
  paper: "a4",
  margin: (top: 1.3cm, bottom: 1.55cm, left: 1.55cm, right: 1.55cm),
  header: page_header,
  footer: page_footer,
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
  leading: body_leading,
  spacing: body_spacing,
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
  fill: accent_blue,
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
  size: code_text_size,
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
#show link: set text(fill: accent_blue)
#show link: underline
#show ref: it => {
  if it.element == none {
    return it
  }
  set text(fill: accent_blue)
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

#set heading(numbering: "1.1")
#show heading.where(level: 1): heading_content => block(
  width: 100%,
  above: 0.22cm,
  below: 0.12cm,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #text(size: 14pt, weight: "bold")[
    #counter(heading).display(heading_content.numbering).
    #heading_content.body
  ]
]
#show heading.where(level: 2): heading_content => block(
  width: 100%,
  above: 0.15cm,
  below: 0.08cm,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #text(size: 12.8pt, weight: "bold")[
    #counter(heading).display(heading_content.numbering).
    #heading_content.body
  ]
]

#align(center)[
  #text(weight: "bold", size: 16pt)[BÁO CÁO THỰC HÀNH]
  #v(0.12cm)
  #text(weight: "bold", size: 16pt)[BÀI 07 - STACK VÀ QUEUE]
  #v(0.08cm)
  #text(weight: "bold")[Phần bắt buộc và Bài tập nâng cao số 2]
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
  [#info_label[Sinh viên:]],
  [#text(weight: "bold")[#meta.student] - MSSV: #meta.student_id],

  [#info_label[Học phần:]], [#meta.course],
  [#info_label[Lớp:]], [#meta.class_name],
  [#info_label[Đơn vị:]], [#meta.university],
  [#info_label[English:]], [#meta.university_en],
  [#info_label[Ngày:]], [#meta.report_date],
)

= Phạm vi thực hiện

Đề Bài 07 yêu cầu cài đặt Stack và Queue bằng danh sách liên kết, gọi các thao tác cơ bản từ hàm #raw("main"), rồi vận dụng Queue vào bài kiểm tra chuỗi palindrome. Theo phần bài tập nâng cao được giao, báo cáo chỉ thực hiện bài số 2; bài kiểm tra dãy ngoặc bằng Stack không thuộc phạm vi nộp lần này.

Trong phần lý thuyết của đề, thao tác lấy phần tử khỏi hàng đợi được viết #raw("DeQueue()"); ở dòng bài tập có cách viết #raw("Deque()"). Mã nguồn dùng tên chuẩn #raw("DeQueue()") và giữ đúng nghĩa FIFO: thêm ở cuối, lấy ở đầu. @tbl:requirements liên kết từng yêu cầu với hàm đã chạy và bằng chứng cụ thể trong báo cáo.

#figure(
  readable_table[
    #table(
      columns: (3.7cm, 7.7cm, 5.7cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (left, left, left),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Yêu cầu trong đề]),
        head([Cài đặt bằng danh sách liên kết]),
        head([Bằng chứng]),
      ),
      cell([Stack: #raw("Push"), #raw("Pop"), #raw("Empty"), #raw("Top")]),
      cell(
        [#raw("Stack") giữ con trỏ #raw("top"); thêm và lấy node đều tại đầu danh sách.],
      ),
      cell([Các trạng thái S0--S7 trong @tbl:stack-trace.]),
      cell(
        [Queue: #raw("EnQueue"), #raw("DeQueue"), #raw("Empty"), #raw("Front")],
      ),
      cell(
        [#raw("Queue") giữ #raw("front") và #raw("rear"); thêm cuối, lấy đầu.],
      ),
      cell([Các trạng thái Q0--Q9 trong @tbl:queue-trace.]),
      cell([Hàm #raw("main") gọi các hàm con]),
      cell(
        [Mọi thao tác bắt buộc được gọi trực tiếp; không bọc trong hàm #raw("demo").],
      ),
      cell([Trích đoạn lời gọi ở @lst:main-calls.]),
      cell([Nâng cao 2: kiểm tra palindrome bằng Queue]),
      cell(
        [Hai Queue ký tự liên kết lưu chuỗi thuận và chuỗi nghịch; so sánh từng cặp lấy ra.],
      ),
      cell([Vết #raw("radar") và #raw("data") ở @tbl:pal-trace.]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Đối chiếu yêu cầu Bài 07 với cài đặt và kết quả thực thi],
) <tbl:requirements>

= Mô hình dữ liệu và chiều thao tác

Stack và Queue là hai kiểu dữ liệu trừu tượng (Abstract Data Type, ADT). Stack tuân theo LIFO (Last In, First Out): node vào sau cùng trở thành #raw("top") và được lấy ra trước. Queue tuân theo FIFO (First In, First Out): node vào trước tại phía #raw("rear") sẽ được lấy trước tại phía #raw("front"). Với danh sách liên kết đơn (DSLK), cách bố trí trong @fig:orientation cho phép bốn thao tác làm thay đổi cấu trúc đều có thời gian hằng số.

#figure(
  align(center)[
    #set par(first-line-indent: 0pt, justify: false)
    #grid(
      columns: (2.1cm, 1.75cm, 0.65cm, 1.75cm, 0.65cm, 1.75cm, 1.4cm),
      column-gutter: 0.10cm,
      row-gutter: 0.28cm,
      align: center + horizon,
      text(weight: "bold")[Stack],
      node_box([30], role: [top]),
      text(size: 16pt, fill: accent_blue)[→],
      node_box([20]),
      text(size: 16pt, fill: accent_blue)[→],
      node_box([10]),
      text(fill: deep_blue)[→ null],

      text(weight: "bold")[Queue],
      node_box([10], role: [front]),
      text(size: 16pt, fill: accent_blue)[→],
      node_box([20]),
      text(size: 16pt, fill: accent_blue)[→],
      node_box([30], role: [rear]),
      text(fill: deep_blue)[→ null],
    )
  ],
  kind: "diagram",
  supplement: [Hình],
  caption: [Chiều liên kết được chọn cho Stack và Queue trong chương trình],
) <fig:orientation>

@lst:data-model cho thấy cả Stack và Queue số nguyên dùng cùng kiểu node có một trường dữ liệu và một liên kết #raw("next"). Stack chỉ cần #raw("top"). Queue cần thêm #raw("rear") để không phải duyệt từ đầu đến cuối mỗi lần #raw("EnQueue").

#figure(
  raw(read("listings/data_model.cpp"), block: true, lang: "cpp"),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Node liên kết đơn và các con trỏ quản lý Stack, Queue],
) <lst:data-model>

@tbl:orientation so sánh hai chiều cài đặt Queue mà phần giảng bài đã nhắc. Chương trình chọn phương án đầu vì cả hai đầu mút cần thiết đều được giữ trực tiếp. Nếu thêm ở đầu và lấy ở cuối trên danh sách đơn, phép lấy phải tìm node đứng trước #raw("rear"), nên mất $O(n)$.

#figure(
  readable_table[
    #table(
      columns: (4.2cm, 4.15cm, 4.15cm, 4.2cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (left, center, center, left),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Cách bố trí]),
        head([Thêm phần tử]),
        head([Lấy phần tử]),
        head([Chi phí trên DSLK đơn]),
      ),
      cell([Chọn trong chương trình]),
      cell([Cuối: #raw("rear")]),
      cell([Đầu: #raw("front")]),
      cell([#raw("EnQueue") $O(1)$; #raw("DeQueue") $O(1)$]),
      cell([Phương án ngược chiều]),
      cell([Đầu: #raw("front")]),
      cell([Cuối: #raw("rear")]),
      cell([Thêm $O(1)$; lấy cuối $O(n)$ nếu không có liên kết #raw("prev")]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Hai chiều cài đặt Queue và chi phí trên danh sách liên kết đơn],
) <tbl:orientation>

= Cài đặt các thao tác bắt buộc

== Stack: thêm và lấy tại top

Trong @lst:stack-ops, #raw("Push") tạo node có #raw("next") trỏ đến #raw("top") cũ rồi cập nhật #raw("top"). #raw("Pop") lưu địa chỉ node đầu, đưa dữ liệu ra tham số #raw("value"), dịch #raw("top") sang node kế tiếp và giải phóng đúng node vừa tháo. #raw("Top") chỉ đọc dữ liệu, nên cấu trúc không đổi. Cả #raw("Top") và #raw("Pop") trả #raw("false") khi Stack rỗng thay vì truy cập con trỏ null.

#figure(
  raw(read("listings/stack_ops.cpp"), block: true, lang: "cpp"),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Các thao tác bắt buộc của Stack trên đầu danh sách liên kết],
) <lst:stack-ops>

== Queue: thêm rear, lấy front

@lst:queue-ops xử lý riêng trường hợp Queue rỗng: node đầu tiên đồng thời là #raw("front") và #raw("rear"). Khi lấy node cuối cùng, #raw("DeQueue") phải đưa cả hai con trỏ về #raw("nullptr"); nếu chỉ cập nhật #raw("front"), #raw("rear") sẽ trở thành con trỏ treo. #raw("Front") đọc giá trị đầu nhưng không tháo node.

#figure(
  raw(read("listings/queue_ops.cpp"), block: true, lang: "cpp"),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Các thao tác bắt buộc của Queue với hai con trỏ front và rear],
) <lst:queue-ops>

== Lời gọi trực tiếp trong main

C++ cho phép nạp chồng #raw("Init") và #raw("Empty") theo kiểu tham số #raw("Stack"), #raw("Queue") hoặc #raw("CharQueue"). Vì vậy tên thao tác vẫn bám sát đề mà không cần dùng #raw("std::stack") hay #raw("std::queue"). @lst:main-calls trích chuỗi gọi tương ứng với đề; tệp nguồn đầy đủ còn in trạng thái sau mỗi lần thay đổi và kiểm tra nhánh rỗng.

#figure(
  raw(read("listings/main_calls.cpp"), block: true, lang: "cpp"),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Các thao tác Stack, Queue và palindrome được gọi trực tiếp trong main],
) <lst:main-calls>

= Luồng dữ liệu của phần bắt buộc

== Vết Stack theo cơ chế LIFO

Dữ liệu thử là #raw("10, 20, 30"), theo đúng thứ tự ba lời gọi #raw("Push"). @tbl:stack-trace ghi đầu vào của từng hàm, phép cập nhật liên kết và trạng thái thật được chương trình in. Sau ba lần thêm, giá trị 30 nằm ở #raw("top"); cả #raw("Top") và lần #raw("Pop") đầu đều trả 30, nhưng chỉ #raw("Pop") làm node 30 biến mất. Hai lần #raw("Pop") tiếp theo lần lượt trả 20 và 10, đưa #raw("top") về null.

#figure(
  readable_table[
    #table(
      columns: (1.15cm, 3.45cm, 6.35cm, 5.75cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.0pt),
      align: (center, left, left, left),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Mốc]),
        head([Lời gọi / đầu vào]),
        head([Xử lý và giá trị trả về]),
        head([Trạng thái sau lời gọi]),
      ),
      cell([S0]),
      cell([#raw("Init(stack)")]),
      cell([Gán #raw("top = nullptr").]),
      cell([#raw("top = nullptr")]),
      cell([S1]),
      cell([#raw("Push(10)")]),
      cell([Node 10 trỏ đến null; #raw("top") nhận node 10.]),
      cell([#raw("top → 10 → null")]),
      cell([S2]),
      cell([#raw("Push(20)")]),
      cell([Node 20 trỏ đến node 10; #raw("top") nhận node 20.]),
      cell([#raw("top → 20 → 10 → null")]),
      cell([S3]),
      cell([#raw("Push(30)")]),
      cell([Node 30 trỏ đến node 20; #raw("top") nhận node 30.]),
      cell([#raw("top → 30 → 20 → 10 → null")]),
      cell([S4]),
      cell([#raw("Top()")]),
      cell([Trả 30; không đổi con trỏ.]),
      cell([#raw("top → 30 → 20 → 10 → null")]),
      cell([S5]),
      cell([#raw("Pop()")]),
      cell([Trả 30; #raw("top") chuyển sang node 20; xóa node 30.]),
      cell([#raw("top → 20 → 10 → null")]),
      cell([S6]),
      cell([#raw("Pop()")]),
      cell([Trả 20; #raw("top") chuyển sang node 10; xóa node 20.]),
      cell([#raw("top → 10 → null")]),
      cell([S7]),
      cell([#raw("Pop()")]),
      cell([Trả 10; xóa node cuối và gán #raw("top = nullptr").]),
      cell([#raw("top = nullptr")]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Biến đổi Stack sau từng lời gọi trong main],
) <tbl:stack-trace>

== Vết Queue theo cơ chế FIFO

Dữ liệu Queue ban đầu cũng là #raw("10, 20, 30"). @tbl:queue-trace cho thấy 10 được thêm trước nên #raw("Front") và #raw("DeQueue") đều trả 10. Sau đó 40 được nối vào #raw("rear"); các lần lấy tiếp theo trả 20, 30, 40. Thứ tự này là bằng chứng trực tiếp cho FIFO, không suy ra từ mô tả lý thuyết. Hai mốc cuối thêm rồi lấy 50 sau khi Queue đã rỗng, xác nhận cấu trúc có thể tái sử dụng và vẫn đưa cả #raw("front"), #raw("rear") về null.

#figure(
  readable_table[
    #table(
      columns: (1.15cm, 3.65cm, 6.15cm, 5.75cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.0pt),
      align: (center, left, left, left),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Mốc]),
        head([Lời gọi / đầu vào]),
        head([Xử lý và giá trị trả về]),
        head([Trạng thái sau lời gọi]),
      ),
      cell([Q0]),
      cell([#raw("Init(queue)")]),
      cell([Gán #raw("front = rear = nullptr").]),
      cell([Queue rỗng]),
      cell([Q1]),
      cell([#raw("EnQueue(10)")]),
      cell([Node đầu tiên trở thành cả #raw("front") và #raw("rear").]),
      cell([#raw("front → 10 ← rear")]),
      cell([Q2]),
      cell([#raw("EnQueue(20)")]),
      cell([#raw("rear->next") trỏ node 20; #raw("rear") chuyển sang 20.]),
      cell([#raw("front → 10 → 20 ← rear")]),
      cell([Q3]),
      cell([#raw("EnQueue(30)")]),
      cell([Nối node 30 sau node 20.]),
      cell([#raw("front → 10 → 20 → 30 ← rear")]),
      cell([Q4]),
      cell([#raw("Front()")]),
      cell([Trả 10; không đổi liên kết.]),
      cell([#raw("front → 10 → 20 → 30 ← rear")]),
      cell([Q5]),
      cell([#raw("DeQueue()")]),
      cell([Trả 10; #raw("front") chuyển sang node 20; xóa node 10.]),
      cell([#raw("front → 20 → 30 ← rear")]),
      cell([Q6]),
      cell([#raw("EnQueue(40)")]),
      cell([Nối node 40 sau node 30; cập nhật #raw("rear").]),
      cell([#raw("front → 20 → 30 → 40 ← rear")]),
      cell([Q7]),
      cell([Ba lần #raw("DeQueue")]),
      cell([Lần lượt trả 20, 30, 40; lần cuối đặt hai con trỏ về null.]),
      cell([#raw("front = rear = nullptr")]),
      cell([Q8]),
      cell([#raw("EnQueue(50)")]),
      cell(
        [Queue đang rỗng; node 50 trở thành cả #raw("front") và #raw("rear").],
      ),
      cell([#raw("front → 50 ← rear")]),
      cell([Q9]),
      cell([#raw("DeQueue()")]),
      cell([Trả 50; xóa node duy nhất và đặt hai con trỏ về null.]),
      cell([#raw("front = rear = nullptr")]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Biến đổi Queue sau từng lời gọi trong main],
) <tbl:queue-trace>

= Bài tập nâng cao số 2: kiểm tra chuỗi đối xứng

== Quy tắc xử lý và thuật toán

Để quy tắc so sánh chuỗi không mơ hồ, chương trình giữ nguyên dữ liệu đầu vào: có phân biệt chữ hoa và chữ thường; khoảng trắng và dấu câu, nếu có, cũng là phần tử của chuỗi. Vì hai Queue lưu từng #raw("char") và Queue nghịch được tạo bằng cách duyệt ngược các byte, phạm vi đầu vào của bài là chuỗi ASCII một byte giống các ví dụ #raw("radar"), #raw("level"), #raw("madam") trong đề. Chương trình không tuyên bố hỗ trợ đảo ký tự Unicode nhiều byte. Chuỗi rỗng được quy ước là đầu vào không hợp lệ và trả #raw("false").

Với chuỗi $t$ có độ dài $n$, điều kiện palindrome là $t_i = t_(n - 1 - i)$ với mọi $0 <= i < n$. Chương trình không dùng #raw("std::queue"): Queue #raw("Q_thuận") nhận ký tự theo thứ tự trái sang phải, còn #raw("Q_nghịch") nhận theo thứ tự phải sang trái. Sau đó, mỗi bước lấy một ký tự ở đầu hai Queue để so sánh. Chỉ cần một cặp khác nhau là kết luận không đối xứng; nếu lấy hết $n$ cặp mà đều trùng thì chuỗi đối xứng. Tham số #raw("executionOk") tách lỗi cấp phát node khỏi kết quả #raw("false"), nên kiểm thử chuỗi không đối xứng không thể đạt giả chỉ vì cấp phát thất bại.

@fig:pal-flow biểu diễn đúng thứ tự xử lý trong hàm #raw("IsPalindromeByQueue"). Hai Queue đều là danh sách liên kết nên mỗi lần thêm hoặc lấy ký tự có chi phí $O(1)$.

#figure(
  align(center)[
    #grid(
      columns: (2.75cm, 0.55cm, 3.15cm, 0.55cm, 3.65cm, 0.55cm, 3.2cm),
      column-gutter: 0.05cm,
      align: center + horizon,
      process_box([Chuỗi vào], [#raw("\"radar\"")]),
      text(size: 16pt, fill: accent_blue)[→],
      process_box([Giữ nguyên], [#raw("r, a, d, a, r")]),
      text(size: 16pt, fill: accent_blue)[→],
      process_box([Tạo hai Queue], [Thuận và nghịch bằng DSLK]),
      text(size: 16pt, fill: accent_blue)[→],
      process_box([So sánh], [#raw("DeQueue") từng cặp]),
    )
  ],
  kind: "diagram",
  supplement: [Hình],
  caption: [Luồng nạp hai Queue và so sánh trong bài palindrome],
) <fig:pal-flow>

@lst:palindrome ghi phần cốt lõi của thuật toán; các lệnh in vết được lược khỏi trích đoạn để thấy rõ thao tác Queue. Khi gặp cặp khác nhau, vòng lặp dừng nhưng hai hàm #raw("Clear") vẫn giải phóng các node còn lại của cả hai Queue.

#figure(
  raw(read("listings/palindrome.cpp"), block: true, lang: "cpp"),
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Kiểm tra nguyên văn một chuỗi ASCII bằng hai Queue liên kết],
) <lst:palindrome>

== Dữ liệu vào, trạng thái Queue và kết quả

@tbl:pal-queues cho thấy chính xác cách hai từ đại diện được đưa vào Queue. Với #raw("radar"), thứ tự thuận và nghịch giống nhau ngay từ lúc xếp hàng. Với #raw("data"), phần tử đầu hai Queue lần lượt là #raw("'d'") và #raw("'a'"), nên thuật toán phát hiện sai khác ở bước đầu.

#figure(
  readable_table[
    #table(
      columns: (2.1cm, 2.5cm, 5.75cm, 5.75cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (center, left, left, left),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Chuỗi vào]),
        head([Dữ liệu nạp]),
        head([Q_thuận: front → rear]),
        head([Q_nghịch: front → rear]),
      ),
      cell([#raw("radar")]),
      cell([#raw("radar")]),
      cell([#raw("r → a → d → a → r")]),
      cell([#raw("r → a → d → a → r")]),
      cell([#raw("data")]),
      cell([#raw("data")]),
      cell([#raw("d → a → t → a")]),
      cell([#raw("a → t → a → d")]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Trạng thái hai Queue sau khi nạp chuỗi radar và data],
) <tbl:pal-queues>

Vết so sánh thực tế ở @tbl:pal-trace được lấy từ cùng lần chạy tạo tệp #raw("outputs/run.log"). #raw("radar") đi hết năm cặp; #raw("data") dừng ngay sau cặp #raw("'d'") và #raw("'a'"). Đây là hai nhánh kết quả khác nhau của thuật toán, không phải ví dụ minh họa được suy ra thủ công.

#figure(
  readable_table[
    #table(
      columns: (2.15cm, 1.3cm, 3.15cm, 3.15cm, 4.1cm, 2.5cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.0pt),
      align: (center, center, center, center, left, center),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Chuỗi]),
        head([Bước]),
        head([Lấy từ Q_thuận]),
        head([Lấy từ Q_nghịch]),
        head([Đánh giá]),
        head([Kết luận]),
      ),
      cell([#raw("radar")]),
      cell([1]),
      cell([#raw("'r'")]),
      cell([#raw("'r'")]),
      cell([Trùng, tiếp tục]),
      cell([--]),
      cell([#raw("radar")]),
      cell([2]),
      cell([#raw("'a'")]),
      cell([#raw("'a'")]),
      cell([Trùng, tiếp tục]),
      cell([--]),
      cell([#raw("radar")]),
      cell([3]),
      cell([#raw("'d'")]),
      cell([#raw("'d'")]),
      cell([Trùng, tiếp tục]),
      cell([--]),
      cell([#raw("radar")]),
      cell([4]),
      cell([#raw("'a'")]),
      cell([#raw("'a'")]),
      cell([Trùng, tiếp tục]),
      cell([--]),
      cell([#raw("radar")]),
      cell([5]),
      cell([#raw("'r'")]),
      cell([#raw("'r'")]),
      cell([Hai Queue đã rỗng]),
      cell([#status_mark[Đối xứng]]),
      cell([#raw("data")]),
      cell([1]),
      cell([#raw("'d'")]),
      cell([#raw("'a'")]),
      cell([Khác, dừng]),
      cell([#warning_mark[Không đối xứng]]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Vết DeQueue và so sánh ký tự cho hai chuỗi đại diện],
) <tbl:pal-trace>

@tbl:pal-tests mở rộng kiểm thử để bao phủ chuỗi đúng, chuỗi sai, độ dài chẵn/lẻ, phân biệt hoa-thường, một ký tự và đầu vào rỗng. Kết quả đều do hàm #raw("IsPalindromeByQueue") trả về trong lần chạy thực tế.

#figure(
  readable_table[
    #table(
      columns: (4.1cm, 4.1cm, 4.1cm, 4.2cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (left, left, center, left),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Đầu vào]),
        head([Dữ liệu nạp Queue]),
        head([Kết quả]),
        head([Nhánh được kiểm tra]),
      ),
      cell([#raw("radar")]),
      cell([#raw("radar")]),
      cell([#status_mark[Đối xứng]]),
      cell([Độ dài lẻ]),
      cell([#raw("data")]),
      cell([#raw("data")]),
      cell([#warning_mark[Không]]),
      cell([Sai khác ở cặp đầu]),
      cell([#raw("level")]),
      cell([#raw("level")]),
      cell([#status_mark[Đối xứng]]),
      cell([Ví dụ trong đề]),
      cell([#raw("Level")]),
      cell([#raw("Level")]),
      cell([#warning_mark[Không]]),
      cell([Phân biệt hoa/thường]),
      cell([#raw("madam")]),
      cell([#raw("madam")]),
      cell([#status_mark[Đối xứng]]),
      cell([Ví dụ trong đề]),
      cell([#raw("queue")]),
      cell([#raw("queue")]),
      cell([#warning_mark[Không]]),
      cell([Sai khác bên trong]),
      cell([#raw("aa")]),
      cell([#raw("aa")]),
      cell([#status_mark[Đối xứng]]),
      cell([Độ dài chẵn]),
      cell([#raw("ab")]),
      cell([#raw("ab")]),
      cell([#warning_mark[Không]]),
      cell([Sai khác, độ dài chẵn]),
      cell([#raw("a")]),
      cell([#raw("a")]),
      cell([#status_mark[Đối xứng]]),
      cell([Một ký tự]),
      cell([#raw("\"\"")]),
      cell([Chuỗi rỗng]),
      cell([#warning_mark[Từ chối]]),
      cell([Đầu vào không hợp lệ]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Bộ dữ liệu kiểm thử và kết quả palindrome thực tế],
) <tbl:pal-tests>

== Độ phức tạp

Với $n$ ký tự đầu vào, chương trình duyệt chuỗi hai lượt để nạp hai Queue và tối đa một lượt để lấy các cặp ra so sánh. Bỏ các hằng số, thời gian là $O(n)$. Hai Queue chứa tổng cộng $2n$ node trước khi so sánh, nên bộ nhớ phụ là $O(n)$. @tbl:complexity phân biệt chi phí của thao tác ADT với chi phí của toàn bộ bài palindrome.

#figure(
  readable_table[
    #table(
      columns: (5.2cm, 5.6cm, 5.6cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (left, center, left),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(head([Hạng mục]), head([Độ phức tạp]), head([Căn cứ])),
      cell([#raw("Push"), #raw("Pop"), #raw("Top")]),
      cell([$O(1)$]),
      cell([Chỉ truy cập #raw("top") và node đầu.]),
      cell([#raw("EnQueue"), #raw("DeQueue"), #raw("Front")]),
      cell([$O(1)$]),
      cell([Giữ trực tiếp #raw("front") và #raw("rear").]),
      cell([Kiểm tra palindrome]),
      cell([Thời gian $O(n)$; bộ nhớ $O(n)$]),
      cell([Hai Queue liên kết và tối đa $n$ lần so sánh.]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Độ phức tạp của các thao tác và thuật toán palindrome],
) <tbl:complexity>

= Biên dịch và kiểm chứng thực thi

Mã nguồn được biên dịch theo C++17 với các cảnh báo #raw("-Wall"), #raw("-Wextra"), #raw("-Wpedantic"), #raw("-Wconversion"), #raw("-Wshadow") và tối ưu #raw("-O2"). Lần chạy trả mã thoát 0. @lst:run-log là log đầy đủ sinh trực tiếp từ executable; phần cuối ghi 39/39 phép kiểm tra đạt.

#figure(
  raw(read("../outputs/run.log"), block: true, lang: "text"),
  kind: "listing",
  supplement: [Đầu ra],
  caption: [Toàn bộ đầu ra thực tế của chương trình sau lần biên dịch C++17],
) <lst:run-log>

@tbl:verification tổng hợp các điều kiện có thể kiểm tra lại từ mã nguồn và log. Kết quả LIFO được xác nhận bằng dãy lấy 30, 20, 10 sau khi thêm 10, 20, 30; kết quả FIFO được xác nhận bằng dãy lấy 10, 20, 30, 40. Hai thao tác đọc trên cấu trúc rỗng đều trả #raw("false"), và Queue sau lần lấy cuối có đồng thời #raw("front = rear = nullptr").

#pagebreak(weak: true)

#figure(
  readable_table[
    #table(
      columns: (5.2cm, 8.6cm, 2.6cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (left, left, center),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Hạng mục]), head([Điều kiện và bằng chứng]), head([Kết quả])
      ),
      cell([Biên dịch C++17]),
      cell(
        [#raw("g++") hoàn tất với #raw("-Wall -Wextra -Wpedantic"); không phát sinh cảnh báo.],
      ),
      cell([#status_mark[ĐẠT]]),
      cell([Stack bằng DSLK]),
      cell(
        [#raw("top") đi qua 30, 20, 10; #raw("Top") không đổi danh sách; #raw("Pop") giải phóng node đầu.],
      ),
      cell([#status_mark[ĐẠT]]),
      cell([Queue bằng DSLK]),
      cell(
        [#raw("front") trả 10 trước; dãy lấy là 10, 20, 30, 40; chu kỳ thêm/lấy 50 sau khi rỗng cũng đạt.],
      ),
      cell([#status_mark[ĐẠT]]),
      cell([Trạng thái rỗng]),
      cell(
        [#raw("Top"), #raw("Pop"), #raw("Front"), #raw("DeQueue") đều từ chối truy cập khi rỗng.],
      ),
      cell([#status_mark[ĐẠT]]),
      cell([Palindrome]),
      cell(
        [Mười chuỗi bao phủ đúng, sai, độ dài chẵn/lẻ, hoa-thường, một ký tự và chuỗi rỗng.],
      ),
      cell([#status_mark[ĐẠT]]),
      cell([Tổng hợp tự kiểm tra]),
      cell([Dòng cuối @lst:run-log ghi #raw("Số phép kiểm tra đạt: 39/39").]),
      cell([#status_mark[ĐẠT]]),
    )
  ],
  kind: table,
  supplement: [Bảng],
  caption: [Kết quả kiểm chứng mã nguồn, cấu trúc liên kết và dữ liệu đầu ra],
) <tbl:verification>

Tệp #raw(meta.source_file), executable, log chạy, nguồn Typst và báo cáo PDF được đặt trong cùng thư mục nộp; các kết quả trong báo cáo đều truy nguyên được về đề Bài 07, mã nguồn và lần chạy của chính chương trình.
