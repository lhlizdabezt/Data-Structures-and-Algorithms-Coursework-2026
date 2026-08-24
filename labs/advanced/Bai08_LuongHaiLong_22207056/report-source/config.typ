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
  report_date: "01/08/2026",
  source_file: "Bai08_LuongHaiLong_22207056.cpp",
)

#let accent-blue = rgb("#0052ff")
#let deep-blue = rgb("#173f73")
#let soft-blue = rgb("#edf5ff")
#let pale-blue = rgb("#f7faff")
#let soft-gray = luma(247)
#let success-green = rgb("#0d6b38")
#let warning-red = rgb("#9f2d24")
#let table-text-size = 12pt
#let code-text-size = 8.9pt
#let body-leading = 0.90em
#let body-spacing = 0.52em

#let page-header = [
  #set text(size: 9.3pt, style: "italic")
  #grid(
    columns: (1fr, 1fr),
    [#align(left)[#meta.faculty]], [#align(right)[#meta.course]],
  )
]

#let page-footer = context [
  #set text(size: 9.3pt, style: "italic")
  #grid(
    columns: (1fr, 1fr),
    [#align(left)[MSSV: #meta.student_id]],
    [#align(right)[#counter(page).display()]],
  )
]

#let info-label(body) = text(weight: "bold")[#body]

#let cell(body) = [
  #set par(
    first-line-indent: 0pt,
    justify: false,
    leading: 0.96em,
    spacing: 0.20em,
  )
  #body
]

#let head(body) = [
  #set par(first-line-indent: 0pt, justify: false)
  #text(weight: "bold")[#body]
]

#let readable-table(body, size: table-text-size) = block(
  width: 100%,
  breakable: true,
)[
  #set text(size: size)
  #set par(
    first-line-indent: 0pt,
    justify: false,
    leading: 0.96em,
    spacing: 0.20em,
  )
  #body
]

#let status-mark(body) = text(
  fill: success-green,
  weight: "bold",
)[#body]

#let warning-mark(body) = text(
  fill: warning-red,
  weight: "bold",
)[#body]

#let process-box(title, body, fill: soft-blue, stroke: deep-blue) = box(
  width: 100%,
  fill: fill,
  stroke: 0.55pt + stroke,
  inset: (x: 6pt, y: 5pt),
  radius: 4pt,
)[
  #set par(first-line-indent: 0pt, justify: false, leading: 0.88em)
  #align(center)[
    #text(weight: "bold", size: 11pt)[#title]
    #v(0.04cm)
    #text(size: 10.6pt)[#body]
  ]
]

#let callout(title, body, fill: pale-blue) = block(
  width: 100%,
  breakable: true,
  fill: fill,
  stroke: (left: 2.4pt + accent-blue),
  inset: (x: 8pt, y: 6pt),
)[
  #set par(first-line-indent: 0pt, justify: true, leading: 0.92em)
  #text(weight: "bold", fill: deep-blue)[#title]
  #h(0.35em)
  #body
]

#let tree-node(body, root: false) = box(
  width: 2.56cm,
  fill: if root { soft-blue } else { white },
  stroke: 0.75pt + if root { accent-blue } else { deep-blue },
  inset: (x: 4pt, y: 4pt),
  radius: 4pt,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #align(center)[#text(size: 8.5pt, weight: "bold")[#body]]
]
