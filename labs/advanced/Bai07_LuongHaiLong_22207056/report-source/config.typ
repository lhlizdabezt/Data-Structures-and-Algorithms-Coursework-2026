#let meta = (
  faculty: "Khoa Điện tử - Viễn thông",
  department: "Bộ môn Máy tính và Hệ thống nhúng",
  course: "Thực hành Cấu trúc dữ liệu và giải thuật",
  class_name: "24DTV_DKD2",
  lecturer: "ThS. Trần Tuấn Kiệt",
  student: "Lương Hải Long",
  student_id: "22207056",
  university: "Trường Đại học Khoa học Tự nhiên, ĐHQG TP.HCM",
  university_en: "University of Science, Vietnam National University Ho Chi Minh City",
  report_date: "25/07/2026",
  source_file: "Bai07_LuongHaiLong_22207056.cpp",
)

#let accent_blue = rgb("#0028d9")
#let deep_blue = rgb("#173f73")
#let soft_blue = rgb("#eef5ff")
#let soft_gray = luma(247)
#let success_green = rgb("#0d6b38")
#let warning_red = rgb("#9f2d24")
#let table_text_size = 12pt
#let code_text_size = 9.25pt
#let body_leading = 0.88em
#let body_spacing = 0.50em

#let page_header = [
  #set text(size: 9.3pt, style: "italic")
  #grid(
    columns: (1fr, 1fr),
    [#align(left)[#meta.faculty]], [#align(right)[#meta.course]],
  )
]

#let page_footer = context [
  #set text(size: 9.3pt, style: "italic")
  #grid(
    columns: (1fr, 1fr),
    [#align(left)[MSSV: #meta.student_id]],
    [#align(right)[#counter(page).display()]],
  )
]

#let info_label(body) = text(weight: "bold")[#body]

#let cell(body) = [
  #set par(
    first-line-indent: 0pt,
    justify: false,
    leading: 0.92em,
    spacing: 0.20em,
  )
  #body
]

#let head(body) = [
  #set par(first-line-indent: 0pt, justify: false)
  #text(weight: "bold")[#body]
]

#let readable_table(body, size: table_text_size) = block(
  width: 100%,
  breakable: true,
)[
  #set text(size: size)
  #set par(
    first-line-indent: 0pt,
    justify: false,
    leading: 0.92em,
    spacing: 0.20em,
  )
  #body
]

#let status_mark(body) = text(
  fill: success_green,
  weight: "bold",
)[#body]

#let warning_mark(body) = text(
  fill: warning_red,
  weight: "bold",
)[#body]

#let process_box(title, body, fill: soft_blue, stroke: deep_blue) = box(
  width: 100%,
  fill: fill,
  stroke: 0.55pt + stroke,
  inset: (x: 6pt, y: 5pt),
  radius: 4pt,
)[
  #set par(first-line-indent: 0pt, justify: false, leading: 0.86em)
  #align(center)[
    #text(weight: "bold", size: 10.9pt)[#title]
    #v(0.04cm)
    #text(size: 10.5pt)[#body]
  ]
]

#let node_box(value, role: none) = box(
  fill: soft_gray,
  stroke: 0.65pt + deep_blue,
  inset: (x: 7pt, y: 5pt),
  radius: 3pt,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #align(center)[
    #if role != none {
      text(size: 9.6pt, fill: deep_blue, weight: "bold")[#role]
      linebreak()
    }
    #text(weight: "bold")[#value]
  ]
]
