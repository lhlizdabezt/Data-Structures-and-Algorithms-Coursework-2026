LIST singlyList;
InitList(singlyList);
// Sau moi thao tac thay doi, ma nguon day du goi PrintList.
PrintList(singlyList);
AddFirst(singlyList, GetNode(anStudent));
AddLast(singlyList, GetNode(binhStudent));
AddFirst(singlyList, GetNode(longStudent));
NODE *q = SearchNode(singlyList, anStudent);
AddAfter(singlyList, GetNode(chiStudent), q);
q = SearchNode(singlyList, binhStudent);
AddAfter(singlyList, GetNode(dungStudent), q);
q = SearchNode(singlyList, chiStudent);
RemoveAfter(singlyList, q);
NODE *found = SearchNode(singlyList, anStudent);
PrintStudent(found->data);
RemoveFirst(singlyList);
RemoveLast(singlyList);
ClearList(singlyList);
PrintList(singlyList);

LIST allStudents, belowFive;
InitList(allStudents);
InitList(belowFive);
AddLast(allStudents, GetNode(advancedLong));
// AddLast duoc goi tuong tu voi sau sinh vien con lai.
// PrintList duoc goi sau tung AddLast trong ma nguon day du.
MoveStudentsBelowFive(allStudents, belowFive);
PrintList(allStudents);
PrintList(belowFive);
ClearList(allStudents);
ClearList(belowFive);
