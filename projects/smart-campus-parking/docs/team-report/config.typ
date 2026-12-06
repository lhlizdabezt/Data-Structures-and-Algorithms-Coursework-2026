#let meta = (
  faculty: "KHOA ĐIỆN TỬ - VIỄN THÔNG",
  department: "BỘ MÔN MÁY TÍNH VÀ HỆ THỐNG NHÚNG",
  course: "THỰC HÀNH CẤU TRÚC DỮ LIỆU VÀ GIẢI THUẬT",
  class_name: "24DTV_DKD2",
  lecturer: "ThS. Trần Tuấn Kiệt",
  project_no: "ĐỀ TÀI 11",
  project_name: "HỆ THỐNG BÃI GIỮ XE THÔNG MINH VÀ DẪN ĐƯỜNG",
  project_name_en: "SMART CAMPUS PARKING",
  language: "C++17",
  leader: "Lê Thanh Danh",
  leader_id: "Withheld",
  university: "TRƯỜNG ĐẠI HỌC KHOA HỌC TỰ NHIÊN",
  university_parent: "ĐẠI HỌC QUỐC GIA THÀNH PHỐ HỒ CHÍ MINH",
  report_month: "08",
  report_year: "2026",
  evidence_date: "07/08/2026",
)

#let members = (
  (id: "Withheld", name: "Lê Thanh Danh", role: "Nhóm trưởng"),
  (id: "Withheld", name: "Nguyễn Hồng Tiến", role: "Thành viên"),
  (id: "Withheld", name: "Phạm Minh Phát", role: "Thành viên"),
  (id: "Withheld", name: "Lê Quốc Bảo", role: "Thành viên"),
  (id: "Withheld", name: "Lương Hải Long", role: "Thành viên"),
  (id: "Withheld", name: "Tống Duy Quyết", role: "Thành viên"),
  (id: "Withheld", name: "Trần Ngọc Quang Minh", role: "Thành viên"),
  (id: "Withheld", name: "Lê Ngọc Hiếu", role: "Thành viên"),
)

// Bảng màu học thuật: xanh HCMUS làm màu định hướng, xám cho nền và đường kẻ.
#let navy = rgb("#123A63")
#let navy_2 = rgb("#27557D")
#let blue_pale = rgb("#EAF1F7")
#let cyan_pale = rgb("#EDF7F8")
#let green = rgb("#287A58")
#let green_pale = rgb("#ECF6F1")
#let amber = rgb("#9A6717")
#let amber_pale = rgb("#FFF5DF")
#let red = rgb("#9C3F3F")
#let red_pale = rgb("#FBECEC")
#let ink = rgb("#171A1F")
#let gray_700 = rgb("#4B5562")
#let gray_500 = rgb("#76808B")
#let gray_300 = rgb("#B6BEC7")
#let gray_200 = rgb("#D8DDE3")
#let gray_100 = rgb("#F4F6F8")
#let white = rgb("#FFFFFF")

#let body_size = 12.5pt
#let table_size = 9.4pt
#let code_size = 9pt

#let front_footer = context [
  #align(right)[
    #text(size: 9.5pt, fill: gray_700)[#counter(page).display("i")]
  ]
]

#let body_footer = context [
  #grid(
    columns: (1fr, auto),
    column-gutter: 0.6cm,
    align: (left + horizon, right + horizon),
    text(size: 8.5pt, fill: gray_500)[Đề tài 11 · Smart Campus Parking],
    text(size: 9.5pt, fill: gray_700)[#counter(page).display("1")],
  )
]

#let front_title(body) = block(
  width: 100%,
  above: 0.1cm,
  below: 0.42cm,
)[
  #align(center)[
    #text(size: 15pt, weight: "bold", fill: navy)[#upper(body)]
    #v(4pt)
    #line(length: 3cm, stroke: 0.8pt + navy)
  ]
]

#let chapter_label(number) = block(
  width: 100%,
  below: 2pt,
)[
  #text(
    size: 9pt,
    weight: "bold",
    tracking: 1.1pt,
    fill: navy_2,
  )[#number]
]

#let cell(body) = [
  #set par(first-line-indent: 0pt, justify: false, leading: 0.66em, spacing: 0.16em)
  #body
]

#let head(body) = [
  #set par(first-line-indent: 0pt, justify: false)
  #text(weight: "bold", fill: ink)[#body]
]

#let readable_table(body, size: table_size) = block(
  width: 100%,
  breakable: true,
)[
  #set text(size: size)
  #set par(first-line-indent: 0pt, justify: false, leading: 0.62em, spacing: 0.13em)
  #show raw: set text(font: "DejaVu Sans Mono", size: size - 0.5pt, fill: ink)
  #body
]

#let table_rule = 0.45pt + rgb("#88919C")
#let table_fill(x, y) = if y == 0 {
  blue_pale
} else if calc.rem(y, 2) == 0 {
  gray_100
}

#let book_table(columns, header, rows, align: auto, size: table_size) = readable_table(
  size: size,
)[
  #table(
    columns: columns,
    align: align,
    inset: (x: 5pt, y: 4pt),
    stroke: (x, y) => (
      top: if y == 0 { 0.85pt + navy } else { none },
      bottom: if y == 0 { 0.65pt + navy } else if y == rows.len() { 0.85pt + navy } else { 0.3pt + gray_200 },
    ),
    fill: (x, y) => if y == 0 { blue_pale } else { none },
    table.header(
      repeat: true,
      ..header.map(head),
    ),
    ..rows.flatten(),
  )
]

#let callout(title, body, tone: "blue", breakable: true) = {
  let palette = if tone == "green" {
    (green, green_pale)
  } else if tone == "amber" {
    (amber, amber_pale)
  } else if tone == "red" {
    (red, red_pale)
  } else {
    (navy, blue_pale)
  }
  block(
    width: 100%,
    fill: palette.at(1),
    stroke: (left: 2.2pt + palette.at(0)),
    inset: (left: 9pt, right: 8pt, top: 7pt, bottom: 7pt),
    breakable: breakable,
  )[
    #set par(first-line-indent: 0pt, justify: false, spacing: 0.16em)
    #text(weight: "bold", fill: palette.at(0))[#title]
    #linebreak()
    #body
  ]
}

#let metric(value, label, note: none, tone: "blue") = {
  let palette = if tone == "green" {
    (green, green_pale)
  } else if tone == "amber" {
    (amber, amber_pale)
  } else {
    (navy, gray_100)
  }
  block(
    width: 100%,
    inset: 8pt,
    fill: palette.at(1),
    stroke: 0.5pt + gray_300,
    radius: 2pt,
    breakable: false,
  )[
    #set par(first-line-indent: 0pt, justify: false)
    #align(center)[
      #text(size: 16pt, weight: "bold", fill: palette.at(0))[#value]
      #v(2pt)
      #text(size: 8.8pt, weight: "bold", fill: ink)[#label]
      #if note != none [
        #v(1pt)
        #text(size: 7.8pt, fill: gray_700)[#note]
      ]
    ]
  ]
}

#let algorithm(title, input, output, steps) = block(
  width: 100%,
  fill: white,
  stroke: 0.55pt + gray_300,
  inset: 0pt,
  radius: 1.5pt,
  breakable: true,
)[
  #block(width: 100%, fill: navy, inset: (x: 8pt, y: 5pt))[
    #text(size: 10pt, weight: "bold", fill: white)[#title]
  ]
  #pad(left: 8pt, right: 8pt, top: 6pt, bottom: 7pt)[
    #set par(first-line-indent: 0pt, justify: false, leading: 0.62em, spacing: 0.12em)
    #text(size: 9pt)[
      *Đầu vào:* #input \
      *Đầu ra:* #output
    ]
    #v(4pt)
    #set enum(numbering: "1.", indent: 18pt, body-indent: 5pt)
    #text(size: 9.2pt)[#enum(..steps)]
  ]
]

#let source_note(body) = align(center)[
  #text(size: 8.5pt, style: "italic", fill: gray_700)[#body]
]

#let status(value, ok: true) = text(
  weight: "bold",
  fill: if ok { green } else { red },
)[#value]
