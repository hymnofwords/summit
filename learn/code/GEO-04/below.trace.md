Segments s0 from (0,0) to (10,0) and s1 from (2,3) to (8,3); query (5,2).

| x | event | active set, bottom to top |
|:---:|:---|:---|
| 0 | add s0 | s0 |
| 2 | add s1 | s0, s1 |
| 5 | ask (5,2) | answer s0 |
| 8 | remove s1 | s0 |
| 10 | remove s0 | empty |
