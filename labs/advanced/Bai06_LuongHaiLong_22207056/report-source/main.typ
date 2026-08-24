#import "@preview/codly:1.3.0": *
#import "@preview/codly-languages:0.1.10": *
#import "config.typ": *

#set document(
  title: "Báo cáo thực hành Bài 06 - Sắp xếp trong danh sách liên kết",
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
#show raw.where(block: false): set text(fill: accent_blue)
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
  fill: rgb("#24292f"),
)

#show: codly-init.with()
#codly(
  languages: codly-languages,
  default-color: rgb("#4b5563"),
  number-format: none,
  display-name: true,
  display-icon: true,
  smart-indent: true,
  breakable: false,
  fill: rgb("#f8fbff"),
  zebra-fill: none,
  stroke: 0.55pt + rgb("#777777"),
  radius: 4pt,
  inset: (x: 8pt, y: 2.8pt),
)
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
#show figure.caption: c => [
  #context text(weight: "bold", size: 10.9pt)[
    #c.supplement #c.counter.display(c.numbering)
  ]
  #c.separator #c.body
  #v(0.22cm)
]

#set heading(numbering: "1.1")
#show heading.where(level: 1): it => block(
  width: 100%,
  above: 0.22cm,
  below: 0.12cm,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #text(size: 14pt, weight: "bold")[
    #counter(heading).display(it.numbering). #it.body
  ]
]
#show heading.where(level: 2): it => block(
  width: 100%,
  above: 0.15cm,
  below: 0.08cm,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #text(size: 12.7pt, weight: "bold")[
    #counter(heading).display(it.numbering). #it.body
  ]
]

#let process_box(title, body, fill: soft_blue, stroke: accent_blue) = box(
  width: 100%,
  fill: fill,
  stroke: 0.55pt + stroke,
  inset: (x: 6pt, y: 5pt),
  radius: 4pt,
)[
  #set par(first-line-indent: 0pt, justify: false, leading: 0.84em)
  #align(center)[
    #text(weight: "bold", size: 10.7pt)[#title]
    #v(0.04cm)
    #text(size: 10.0pt)[#body]
  ]
]

#align(center)[
  #text(weight: "bold", size: 16pt)[BÁO CÁO THỰC HÀNH]
  #v(0.12cm)
  #text(weight: "bold", size: 16pt)[BÀI 06 - SẮP XẾP TRONG DANH SÁCH LIÊN KẾT]
  #v(0.08cm)
  #text(weight: "bold")[Nội dung: Bài tập bắt buộc và hai bài tập nâng cao]
  #v(0.05cm)
  #text(size: 10.6pt, style: "italic")[#meta.department]
  #v(0.08cm)
  Giảng viên phụ trách: #meta.lecturer
]

#v(0.16cm)

#grid(
  columns: (2.25cm, 1fr),
  column-gutter: 0.2cm,
  row-gutter: 0.10cm,
  [#info_label[Sinh viên:]],
  [#text(weight: "bold")[#meta.student] - MSSV: #meta.student_id],

  [#info_label[Học phần:]], [#meta.course],
  [#info_label[Lớp:]], [#meta.class_name],
  [#info_label[Đơn vị:]], [#meta.university],
  [#info_label[English:]], [#meta.university_en],
  [#info_label[Ngày làm:]], [#meta.report_date],
)

= Phạm vi và đối chiếu yêu cầu

Theo đề Bài 06 của #meta.department, bài thực hành yêu cầu cài đặt sắp xếp trên danh sách liên kết theo hai cách: hoán vị vùng dữ liệu của node và thay đổi các liên kết giữa node. Tệp nộp #raw(meta.source_file) dùng ngôn ngữ C11; tệp #raw("data/data.txt") chứa tám bản ghi sinh viên, được nạp mới cho từng thuật toán để mỗi tệp kết quả phản ánh đúng một phép sắp xếp.

@tbl:requirements đối chiếu trực tiếp từng mục của đề với hàm đã chạy và tệp đầu ra được tạo trong lần kiểm thử.

#figure(
  readable_table[
    #table(
      columns: (4.2cm, 7.25cm, 5.95cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.2pt),
      align: (left, left, left),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Yêu cầu trong đề]),
        head([Cài đặt và khóa so sánh]),
        head([Bằng chứng đầu ra]),
      ),
      cell([Interchange Sort trên phần data, tăng theo GPA]),
      cell(
        [#raw("InterchangeSortLL") đổi chỗ hai biến #raw("Student data"); #raw("CompareGpaAsc") so sánh GPA, rồi MSSV khi bằng điểm.],
      ),
      cell([#raw("outputs/interchange_gpa.txt")]),
      cell([Bubble Sort trên phần data, tăng theo tuổi]),
      cell(
        [#raw("BubbleSortLL") đổi dữ liệu của hai node kề nhau; ngày sinh muộn hơn được xem là tuổi nhỏ hơn.],
      ),
      cell([#raw("outputs/bubble_age.txt")]),
      cell([Selection Sort trên phần link, tăng theo tuổi]),
      cell(
        [#raw("DetachMinNode") tháo node nhỏ nhất theo tuổi và nối node đó vào list kết quả.],
      ),
      cell([#raw("outputs/selection_age_link.txt")]),
      cell([Quick Sort trên phần link, tăng theo GPA]),
      cell(
        [#raw("QuickSortNodes") chia node thành ba nhóm #raw("less"), #raw("equal"), #raw("greater"), sau đó nối lại.],
      ),
      cell([#raw("outputs/quick_gpa_link.txt")]),
      cell([Bài tập nâng cao số 1: Merge Sort GPA trên phần link]),
      cell(
        [#raw("MergeSortLL") tách list thành hai nửa, sắp xếp đệ quy và trộn lại chỉ bằng các trỏ #raw("next").],
      ),
      cell([#raw("outputs/merge_gpa_link.txt")]),
      cell([Bài tập nâng cao số 2: Radix Sort MSSV trên phần link]),
      cell(
        [#raw("RadixSortLLByID") phân node vào 10 bucket ổn định và ghép bucket theo thứ tự 0 đến 9.],
      ),
      cell([#raw("outputs/radix_id_link.txt")]),
    )
  ],
  kind: table,
  caption: [Đối chiếu yêu cầu Bài 06 với cài đặt và tệp kết quả của lần chạy],
) <tbl:requirements>

= Dữ liệu vào và quy tắc so sánh

Mỗi dòng dữ liệu sau dòng đầu tiên có dạng #raw("MSSV;Họ và tên;dd/mm/yyyy;ĐTB"). Hàm đọc chỉ chấp nhận MSSV có đúng tám ký tự số, tên không rỗng, ngày sinh hợp lệ và GPA thuộc đoạn từ 0 đến 10. @fig:io-flow mô tả một lần gọi #raw("RunSort") từ tệp vào đến tệp kết quả; @tbl:input ghi nguyên các giá trị được chương trình nạp, theo thứ tự node từ #raw("first") đến #raw("last") trước khi sắp xếp.

#figure(
  align(center)[
    #grid(
      columns: (2.9cm, 0.5cm, 3.25cm, 0.5cm, 3.8cm),
      column-gutter: 0.05cm,
      row-gutter: 0.08cm,
      align: center + horizon,
      process_box([Tệp vào], [#raw("data/data.txt")]),
      text(size: 16pt, fill: accent_blue)[→],
      process_box([#raw("ReadFile")], [Kiểm tra MSSV, tên, ngày sinh và GPA]),
      text(size: 16pt, fill: accent_blue)[→],
      process_box([#raw("LIST")], [#raw("first"), #raw("last"), #raw("count")]),

      [], [], [], [], text(size: 16pt, fill: accent_blue)[↓],

      process_box(
        [Tệp kết quả],
        [#raw("outputs/*.txt") cho sáu thuật toán],
        fill: luma(248),
        stroke: rgb("#0d6b38"),
      ),
      text(size: 16pt, fill: accent_blue)[←],
      process_box(
        [#raw("WriteFile")],
        [Ghi #raw("count") và các bản ghi đã sắp xếp],
      ),
      text(size: 16pt, fill: accent_blue)[←],
      process_box(
        [#raw("RunSort")],
        [Gọi thuật toán, kiểm tra thứ tự và bảo toàn số lượng],
      ),
    )
  ],
  kind: "diagram",
  supplement: [Hình],
  caption: [Luồng dữ liệu của một lần chạy: đọc, sắp xếp, kiểm chứng và ghi tệp],
) <fig:io-flow>

Ví dụ, dòng #raw("22207056;Luong Hai Long;20/07/2004;8.20") được #raw("ReadFile") tách thành một node #raw("Student"). Sau Quick Sort theo GPA, chính bản ghi này đứng ở hạng 6 trong @tbl:gpa-results; do đó dữ liệu đầu vào, quy tắc xử lý và đầu ra thực tế được nối với nhau bằng cùng một lần chạy chương trình.

#figure(
  readable_table[
    #table(
      columns: (2.5cm, 6.15cm, 4.1cm, 2.45cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 3.9pt),
      align: (center, left, center, center),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([MSSV]), head([Họ và tên]), head([Ngày sinh]), head([ĐTB])
      ),
      cell([22207056]),
      cell([Lương Hải Long]),
      cell([20/07/2004]),
      cell([8,20]),
      cell([22207011]), cell([Nguyễn An]), cell([02/01/2003]), cell([7,40]),
      cell([22207099]), cell([Trần Bình]), cell([15/09/2004]), cell([8,90]),
      cell([22207022]), cell([Phạm Chi]), cell([30/12/2002]), cell([6,90]),
      cell([22207077]), cell([Lê Dũng]), cell([05/05/2005]), cell([9,10]),
      cell([22207033]), cell([Hoàng Em]), cell([12/03/2004]), cell([7,80]),
      cell([22207044]), cell([Đỗ Giang]), cell([01/01/2004]), cell([6,20]),
      cell([22207008]), cell([Bùi Hà]), cell([10/10/2003]), cell([7,80]),
    )
  ],
  kind: table,
  caption: [Dữ liệu đầu vào gồm tám sinh viên đọc từ tệp data/data.txt],
) <tbl:input>

@fig:sort-strategies phân biệt phạm vi thay đổi của hai nhóm thuật toán. Với Interchange và Bubble, trỏ #raw("next") không đổi nhưng toàn bộ cấu trúc #raw("Student") có thể đổi chỗ. Với Selection, Quick, Merge và Radix, chính node được tháo, ghép hoặc nối qua các trỏ #raw("next"); dữ liệu sinh viên không bị chép từ node này sang node khác.

#figure(
  align(center)[
    #grid(
      columns: (1fr, 0.8cm, 1fr),
      column-gutter: 0.15cm,
      row-gutter: 0.15cm,
      align: center + horizon,
      box(
        width: 100%,
        fill: rgb("#f6f6f6"),
        stroke: 0.6pt + rgb("#777777"),
        inset: 8pt,
        radius: 4pt,
      )[
        #text(weight: "bold")[Hoán vị data]

        #text(size: 10.8pt)[Interchange Sort, Bubble Sort]

        #text(
          size: 10.8pt,
        )[Node và liên kết giữ nguyên; chỉ trường #raw("data") đổi vị trí.]
      ],
      text(size: 18pt, fill: accent_blue)[→],
      box(
        width: 100%,
        fill: soft_blue,
        stroke: 0.6pt + accent_blue,
        inset: 8pt,
        radius: 4pt,
      )[
        #text(weight: "bold")[Thay đổi link]

        #text(size: 10.8pt)[Selection, Quick, Merge, Radix]

        #text(
          size: 10.8pt,
        )[Node được tách và nối lại thông qua #raw("next"); vùng #raw("data") được giữ nguyên.]
      ],
    )
  ],
  kind: "diagram",
  supplement: [Hình],
  caption: [Hai chiến lược sắp xếp được yêu cầu trong Bài 06],
) <fig:sort-strategies>

@tbl:algorithm-properties tóm tắt khóa sắp xếp, vùng bị thay đổi và bậc thời gian lý thuyết theo số node #raw("n"). Bậc thời gian diễn tả chi phí thuật toán; bằng chứng trên dữ liệu thực tế được đối chiếu ở @tbl:verification.

#figure(
  readable_table[
    #table(
      columns: (3.25cm, 3.0cm, 3.15cm, 4.1cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.1pt),
      align: (left, left, center, center),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Thuật toán]),
        head([Khóa]),
        head([Vùng tác động]),
        head([Độ phức tạp thời gian]),
      ),
      cell([Interchange Sort]), cell([GPA]), cell([data]), cell([$O(n^2)$]),
      cell([Bubble Sort]), cell([Tuổi]), cell([data]), cell([$O(n^2)$]),
      cell([Selection Sort]), cell([Tuổi]), cell([link]), cell([$O(n^2)$]),
      cell([Quick Sort]),
      cell([GPA]),
      cell([link]),
      cell([Trung bình $O(n log n)$, xấu nhất $O(n^2)$]),
      cell([Merge Sort]), cell([GPA]), cell([link]), cell([$O(n log n)$]),
      cell([LSD Radix Sort]),
      cell([MSSV 8 chữ số]),
      cell([link]),
      cell([$O(8n)$]),
    )
  ],
  kind: table,
  caption: [Đặc tính thuật toán và vùng dữ liệu bị thay đổi trong chương trình],
) <tbl:algorithm-properties>

MSSV được lưu thành chuỗi C có chín byte: tám byte cho tám chữ số và một byte #raw("\\0") kết thúc chuỗi. Khi GPA bằng nhau, #raw("strcmp") so sánh từng ký tự từ trái sang phải. Hai bản ghi #raw("22207008") và #raw("22207033") có GPA đều bằng 7,80; tại chữ số thứ bảy, ký tự #raw("'0'") nhỏ hơn #raw("'3'"), nên #raw("22207008") đứng trước. Vì mọi MSSV trong dữ liệu đều có cùng độ dài và chỉ gồm chữ số, thứ tự từ điển này cũng chính là thứ tự tăng theo giá trị ID.

Tuổi không được tính bằng năm hiện tại để tránh phụ thuộc thời điểm chạy. Hàm #raw("CompareDate") so sánh năm, rồi tháng, rồi ngày sinh; #raw("CompareAgeAsc") đảo dấu kết quả. Do đó ngày sinh muộn hơn tương ứng tuổi nhỏ hơn và đứng trước khi sắp xếp tăng theo tuổi. Ví dụ, 05/05/2005 của Lê Dũng đứng trước 15/09/2004 của Trần Bình trong hai tệp kết quả theo tuổi.

= Cài đặt phần bắt buộc

@lst:data-model minh họa phần liên kết của node và danh sách. Biến #raw("last") được duy trì khi thêm node để phép thêm cuối không phải duyệt lại toàn bộ list; các trường của #raw("Student") và quy tắc đọc tệp đã được nêu ở @tbl:input.

#figure(
  [
    ```c
    typedef struct NODE {
        Student data;
        struct NODE *next;
    } NODE;

    typedef struct LIST {
        NODE *first;
        NODE *last;
        int count;
    } LIST;
    ```
  ],
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Trường liên kết của một node và cấu trúc LIST],
) <lst:data-model>

Mỗi nhánh bài bắt buộc trong @tbl:requirements gọi hàm sắp xếp tương ứng rồi ghi tệp riêng. @lst:data-sorts cho thấy hai thuật toán hoán vị toàn bộ #raw("Student data"), vì vậy liên kết giữa các node không cần sửa.

#figure(
  [
    ```c
    static void InterchangeSortLL(LIST *l) { // Phương án 1: hoán vị data.
        for (NODE *p = l->first; p != NULL; p = p->next) {
            for (NODE *q = p->next; q != NULL; q = q->next) {
                if (CompareGpaAsc(q->data, p->data) < 0) {
                    SwapStudent(&p->data, &q->data);
                }
            }
        }
    }

    static void BubbleSortLL(LIST *l) { // Phương án 1: hoán vị data kề nhau.
        int swapped;
        do {
            swapped = 0;
            for (NODE *p = l->first; p->next != NULL; p = p->next) {
                if (CompareAgeAsc(p->next->data, p->data) < 0) {
                    SwapStudent(&p->data, &p->next->data);
                    swapped = 1;
                }
            }
        } while (swapped);
    }
    ```
  ],
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Interchange Sort theo GPA và Bubble Sort theo tuổi trên vùng data],
) <lst:data-sorts>

Khác với @lst:data-sorts, Selection Sort trong @lst:selection-link không hoán vị #raw("data"). Mỗi lần hàm tìm node nhỏ nhất theo tuổi, cập nhật #raw("first"), #raw("last") và #raw("next") của list nguồn, sau đó nối chính node vừa tháo vào cuối list kết quả.

#figure(
  [
    ```c
    static void SelectionSortLL(LIST *l) { // Phương án 2: tách và nối link của node nhỏ nhất.
        LIST result;
        InitList(&result);

        while (l->first != NULL) {
            NODE *minimum = DetachMinNode(l, CompareAgeAsc);
            AppendNode(&result, minimum);
        }
        *l = result;
    }
    ```
  ],
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Vòng chọn node nhỏ nhất và nối node vào danh sách kết quả],
) <lst:selection-link>

= Cài đặt trên phần link và các bài tập nâng cao

== Quick Sort GPA trên link

Quick Sort ở @lst:quick-link sử dụng node đầu của xâu hiện hành làm pivot. Với dữ liệu trong @tbl:input, pivot đầu tiên là #raw("22207056") có GPA 8,20. Các node có GPA thấp hơn đi vào #raw("less"), hai node 8,90 và 9,10 vào #raw("greater"), còn pivot đi vào #raw("equal"). Sau khi đệ quy hai phía, thứ tự nối là #raw("less → equal → greater").

#figure(
  [
    ```c
    static void QuickSortLL(LIST *l) { // PA2: đổi link theo GPA.
        l->first = QuickSortNodes(l->first, CompareGpaAsc);
        RefreshLastAndCount(l);
    }
    static NODE *QuickSortNodes(NODE *head, StudentCompare compare) {
        if (head == NULL || head->next == NULL) return head;
        Student pivot = head->data;
        NODE *less = NULL, *lessTail = NULL;
        NODE *equal = NULL, *equalTail = NULL;
        NODE *greater = NULL, *greaterTail = NULL;
        for (NODE *p = head; p != NULL;) {
            NODE *next = p->next;
            int order = compare(p->data, pivot);
            if (order < 0) AppendRaw(&less, &lessTail, p);
            else if (order > 0) AppendRaw(&greater, &greaterTail, p);
            else AppendRaw(&equal, &equalTail, p);
            p = next;
        }
        return Concat3(QuickSortNodes(less, compare), equal,
                       QuickSortNodes(greater, compare));
    }
    ```
  ],
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Phân hoạch ba nhóm trong Quick Sort trên liên kết],
) <lst:quick-link>

== Bài tập nâng cao số 1: Merge Sort GPA

Merge Sort trong @lst:merge-link chia list tại node giữa, gọi đệ quy trên hai nửa và trộn hai dãy đã có thứ tự. Hàm trộn luôn nối node ở đầu dãy có khóa GPA nhỏ hơn hoặc bằng vào kết quả; vì vậy không hoán vị #raw("Student data") và giữ được cấu trúc liên kết của từng node. Theo @tbl:algorithm-properties, phép chia và trộn trên mỗi tầng có chi phí tuyến tính, với tổng chi phí $O(n log n)$.

#figure(
  [
    ```c
    static NODE *MergeSortNodes(NODE *head, StudentCompare compare) {
        if (head == NULL || head->next == NULL) return head;

        NODE *left;
        NODE *right;
        SplitHalf(head, &left, &right);
        left = MergeSortNodes(left, compare);
        right = MergeSortNodes(right, compare);
        return MergeSortedNodes(left, right, compare);
    }

    static void MergeSortLL(LIST *l) { // Nâng cao 1 - Phương án 2: chia và trộn link theo GPA.
        l->first = MergeSortNodes(l->first, CompareGpaAsc);
        RefreshLastAndCount(l);
    }
    ```
  ],
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Lời gọi đệ quy và cập nhật danh sách của Merge Sort trên link],
) <lst:merge-link>

== Bài tập nâng cao số 2: Radix Sort MSSV

Theo yêu cầu Bài tập nâng cao số 2, Radix Sort trong @lst:radix-link xử lý MSSV từ chữ số hàng đơn vị về bên trái. Mỗi bucket giữ nguyên thứ tự node đã vào bucket trước đó, vì vậy toàn bộ thuật toán là ổn định. Sau lượt cuối, việc ghép bucket từ 0 đến 9 tạo đúng thứ tự MSSV tăng dần.

#figure(
  [
    ```c
    static void RadixSortLLByID(LIST *l) { // Nâng cao 2, PA2: LSD Radix trên link.
        for (int position = 0; position < ID_LENGTH; ++position) {
            NODE *heads[10] = {NULL}, *tails[10] = {NULL};
            for (NODE *p = l->first; p != NULL;) {
                NODE *next = p->next;
                int digit = IDDigitFromRight(p->data.studentID, position);
                AppendRaw(&heads[digit], &tails[digit], p);
                p = next;
            }
            InitList(l);
            for (int digit = 0; digit < 10; ++digit) {
                for (NODE *p = heads[digit]; p != NULL;) {
                    NODE *next = p->next;
                    AppendNode(l, p);
                    p = next;
                }
            }
        }
    }
    ```
  ],
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Một lượt phân phối và ghép bucket của LSD Radix Sort trên link],
) <lst:radix-link>

= Kết quả thực thi và giải thích

Chương trình được biên dịch theo chuẩn C11 với các cảnh báo #raw("-Wall"), #raw("-Wextra") và #raw("-Wpedantic"). Lệnh chạy được thực hiện tại thư mục gốc của bài để các đường dẫn tương đối tới tệp dữ liệu và thư mục #raw("outputs") được giữ nguyên. @lst:main-flow cho thấy #raw("main") gọi sáu phép sắp xếp trên sáu list nạp độc lập; log ở @lst:run-log xác nhận mỗi phép giữ đủ tám bản ghi và đạt thứ tự tăng theo khóa tương ứng.

#figure(
  [
    ```c
    int main(void) { // Gọi từng thuật toán, kiểm chứng và ghi tệp đầu ra.
        EnsureDirectory("outputs");
        int allPassed = 1;

        allPassed &= RunSort("Interchange Sort - GPA (data)",
                             "outputs/interchange_gpa.txt", InterchangeSortLL, CompareGpaAsc);
        allPassed &= RunSort("Bubble Sort - tuoi (data)",
                             "outputs/bubble_age.txt", BubbleSortLL, CompareAgeAsc);
        allPassed &= RunSort("Selection Sort - tuoi (link)",
                             "outputs/selection_age_link.txt", SelectionSortLL, CompareAgeAsc);
        allPassed &= RunSort("Quick Sort - GPA (link)",
                             "outputs/quick_gpa_link.txt", QuickSortLL, CompareGpaAsc);
        allPassed &= RunSort("Merge Sort - GPA (link)",
                             "outputs/merge_gpa_link.txt", MergeSortLL, CompareGpaAsc);
        allPassed &= RunSort("Radix Sort - MSSV (link)",
                             "outputs/radix_id_link.txt", RadixSortLLByID, CompareIDAsc);

        return allPassed ? 0 : 1;
    }
    ```
  ],
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Các lời gọi thuật toán và tệp đầu ra trong hàm main],
) <lst:main-flow>

#figure(
  [
    ```text
    Interchange Sort - GPA (data)  | 8 ban ghi | thu tu: DAT | so luong: DAT
    Bubble Sort - tuoi (data)      | 8 ban ghi | thu tu: DAT | so luong: DAT
    Selection Sort - tuoi (link)   | 8 ban ghi | thu tu: DAT | so luong: DAT
    Quick Sort - GPA (link)        | 8 ban ghi | thu tu: DAT | so luong: DAT
    Merge Sort - GPA (link)        | 8 ban ghi | thu tu: DAT | so luong: DAT
    Radix Sort - MSSV (link)       | 8 ban ghi | thu tu: DAT | so luong: DAT

    KET QUA CUOI: DAT
    ```
  ],
  kind: "listing",
  supplement: [Đoạn mã],
  caption: [Các dòng kiểm tra được trích từ log thực thi sau lần chạy C11],
) <lst:run-log>

Ba tệp #raw("interchange_gpa.txt"), #raw("quick_gpa_link.txt") và #raw("merge_gpa_link.txt") có cùng dãy kết quả trong @tbl:gpa-results. Điều này xác nhận hai cách thao tác khác nhau đều thực hiện đúng yêu cầu GPA tăng dần, đồng thời thể hiện tiêu chí phụ MSSV: Bùi Hà (#raw("22207008")) đứng trước Hoàng Em (#raw("22207033")) khi hai GPA cùng bằng 7,80.

#figure(
  readable_table[
    #table(
      columns: (1.45cm, 2.65cm, 7.0cm, 2.45cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 3.9pt),
      align: (center, center, left, center),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(head([Hạng]), head([MSSV]), head([Họ và tên]), head([ĐTB])),
      cell([1]), cell([22207044]), cell([Đỗ Giang]), cell([6,20]),
      cell([2]), cell([22207022]), cell([Phạm Chi]), cell([6,90]),
      cell([3]), cell([22207011]), cell([Nguyễn An]), cell([7,40]),
      cell([4]), cell([22207008]), cell([Bùi Hà]), cell([7,80]),
      cell([5]), cell([22207033]), cell([Hoàng Em]), cell([7,80]),
      cell([6]), cell([22207056]), cell([Lương Hải Long]), cell([8,20]),
      cell([7]), cell([22207099]), cell([Trần Bình]), cell([8,90]),
      cell([8]), cell([22207077]), cell([Lê Dũng]), cell([9,10]),
    )
  ],
  kind: table,
  caption: [Kết quả GPA tăng dần chung cho Interchange, Quick và Merge Sort],
) <tbl:gpa-results>

@tbl:age-results ghi đầu ra thực tế của #raw("bubble_age.txt") và #raw("selection_age_link.txt"). Lê Dũng sinh năm 2005 nên là người trẻ nhất trong dữ liệu và đứng đầu; Phạm Chi sinh năm 2002 nên đứng cuối. Hai cách xử lý khác nhau nhưng cho cùng thứ tự theo tuổi.

#figure(
  readable_table[
    #table(
      columns: (1.45cm, 2.65cm, 7.0cm, 4.0cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 3.9pt),
      align: (center, center, left, center),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Hạng]), head([MSSV]), head([Họ và tên]), head([Ngày sinh])
      ),
      cell([1]), cell([22207077]), cell([Lê Dũng]), cell([05/05/2005]),
      cell([2]), cell([22207099]), cell([Trần Bình]), cell([15/09/2004]),
      cell([3]), cell([22207056]), cell([Lương Hải Long]), cell([20/07/2004]),
      cell([4]), cell([22207033]), cell([Hoàng Em]), cell([12/03/2004]),
      cell([5]), cell([22207044]), cell([Đỗ Giang]), cell([01/01/2004]),
      cell([6]), cell([22207008]), cell([Bùi Hà]), cell([10/10/2003]),
      cell([7]), cell([22207011]), cell([Nguyễn An]), cell([02/01/2003]),
      cell([8]), cell([22207022]), cell([Phạm Chi]), cell([30/12/2002]),
    )
  ],
  kind: table,
  caption: [Kết quả tuổi tăng dần chung cho Bubble Sort và Selection Sort],
) <tbl:age-results>

Vết hai lượt cuối có ý nghĩa nhất của Radix Sort được trình bày ở @tbl:radix-trace. Sáu chữ số đầu của mọi MSSV đều là #raw("222070"), nên sau các lượt đó thứ tự chưa đổi; chỉ hai chữ số cuối phân biệt tám bản ghi. Ở lượt đơn vị, #raw("22207008") theo bucket 8 chưa thể đứng đầu. Khi xử lý chữ số hàng chục, bucket 0 được ghép trước các bucket 1, 2, 3, … nên ID này chuyển lên vị trí đầu.

#figure(
  readable_table[
    #table(
      columns: (4.4cm, 6.6cm, 6.1cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.1pt),
      align: (left, left, left),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Lượt xử lý]),
        head([Thứ tự node sau khi ghép bucket]),
        head([Giải thích]),
      ),
      cell([Chữ số hàng đơn vị]),
      cell([11, 22, 33, 44, 56, 77, 08, 99]),
      cell([Ghép bucket theo chữ số cuối 1, 2, 3, 4, 6, 7, 8, 9.]),
      cell([Chữ số hàng chục]),
      cell([08, 11, 22, 33, 44, 56, 77, 99]),
      cell([Bucket 0 của ID 08 được ghép trước các bucket 1 đến 9.]),
      cell([Hoàn tất tám chữ số]),
      cell(
        [22207008, 22207011, 22207022, 22207033, 22207044, 22207056, 22207077, 22207099],
      ),
      cell(
        [Sáu chữ số đầu bằng nhau, do đó thứ tự sau hàng chục là kết quả cuối.],
      ),
    )
  ],
  kind: table,
  caption: [Vết phân bucket thực tế của Radix Sort theo MSSV],
) <tbl:radix-trace>

= Kiểm chứng tái lập

@tbl:verification tổng hợp các kiểm tra đã thực hiện trên chính tệp nguồn và đầu ra. Số lượng bản ghi được đối chiếu trước và sau từng phép sắp xếp trong #raw("RunSort"); điều kiện thứ tự được kiểm tra bằng hàm #raw("IsNondecreasing") với đúng comparator của từng yêu cầu.

#figure(
  readable_table[
    #table(
      columns: (6.8cm, 7.6cm, 2.7cm),
      stroke: 0.55pt + luma(105),
      inset: (x: 5pt, y: 4.0pt),
      align: (left, left, center),
      fill: (_, y) => if y == 0 { soft_blue },
      table.header(
        head([Hạng mục]), head([Cách kiểm tra và bằng chứng]), head([Kết quả])
      ),
      cell([Biên dịch C11]),
      cell(
        [#raw("gcc") hoàn tất với #raw("-Wall -Wextra -Wpedantic"); không có cảnh báo biên dịch.],
      ),
      cell([#status_mark[ĐẠT]]),
      cell([Sáu thuật toán]),
      cell(
        [Mỗi lời gọi #raw("RunSort") nạp lại #raw("data/data.txt"), kiểm tra thứ tự và xác nhận #raw("count = 8") trước khi ghi tệp.],
      ),
      cell([#status_mark[ĐẠT]]),
      cell([Kết quả GPA]),
      cell(
        [Ba tệp GPA có cùng chuỗi 6,20; 6,90; 7,40; 7,80; 7,80; 8,20; 8,90; 9,10 như @tbl:gpa-results.],
      ),
      cell([#status_mark[ĐẠT]]),
      cell([Kết quả tuổi]),
      cell(
        [Bubble Sort và Selection Sort đều cho thứ tự ngày sinh từ 05/05/2005 đến 30/12/2002 như @tbl:age-results.],
      ),
      cell([#status_mark[ĐẠT]]),
      cell([Kết quả MSSV]),
      cell(
        [#raw("radix_id_link.txt") tăng từ #raw("22207008") đến #raw("22207099"), phù hợp vết bucket ở @tbl:radix-trace.],
      ),
      cell([#status_mark[ĐẠT]]),
    )
  ],
  kind: table,
  caption: [Kết quả kiểm chứng nguồn, thứ tự dữ liệu và tệp đầu ra],
) <tbl:verification>

Tệp nguồn, dữ liệu vào, sáu tệp đầu ra và báo cáo này được đặt cùng trong thư mục nộp #raw("Bai06_LuongHaiLong_22207056"). Báo cáo chỉ trình bày những quy tắc có ảnh hưởng trực tiếp đến kết quả: cách đọc dữ liệu, so sánh GPA, so sánh tuổi, thứ tự chuỗi MSSV và hai cơ chế thao tác trên danh sách liên kết.
