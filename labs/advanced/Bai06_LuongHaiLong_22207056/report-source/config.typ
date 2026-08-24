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
  report_date: "18/07/2026",
  source_file: "Bai06_LuongHaiLong_22207056.c",
)

#let accent_blue = rgb("#0028d9")
#let soft_blue = rgb("#eef5ff")
#let table_text_size = 11.8pt
#let code_text_size = 9.2pt
#let body_leading = 0.86em
#let body_spacing = 0.48em

#let page_header = [
  #set text(size: 9.2pt, style: "italic")
  #grid(
    columns: (1fr, 1fr),
    [#align(left)[#meta.faculty]], [#align(right)[#meta.course]],
  )
]

#let page_footer = context [
  #set text(size: 9.2pt, style: "italic")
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
    leading: 0.89em,
    spacing: 0.18em,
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
    leading: 0.89em,
    spacing: 0.18em,
  )
  #show raw: set text(font: "Consolas", size: size, fill: accent_blue)
  #body
]

#let status_mark(text_value) = text(
  fill: rgb("#0d6b38"),
  weight: "bold",
)[#text_value]
