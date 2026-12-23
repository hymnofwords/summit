roads: 1-2, 1-3, 2-4, 3-4, 4-5; start at 1

| step | event | path from the start | note |
|---:|:---|:---|:---|
| 1 | enter 1 | 1 | first visit; look at its roads |
| 2 | enter 2 | 1 > 2 | first visit; look at its roads |
| 3 | at 2, road to 1 | 1 > 2 | 1 was already seen: skip |
| 4 | enter 4 | 1 > 2 > 4 | first visit; look at its roads |
| 5 | at 4, road to 2 | 1 > 2 > 4 | 2 was already seen: skip |
| 6 | enter 3 | 1 > 2 > 4 > 3 | first visit; look at its roads |
| 7 | at 3, road to 1 | 1 > 2 > 4 > 3 | 1 was already seen: skip |
| 8 | at 3, road to 4 | 1 > 2 > 4 > 3 | 4 was already seen: skip |
| 9 | finish 3 | 1 > 2 > 4 > 3 | no road left: step back |
| 10 | enter 5 | 1 > 2 > 4 > 5 | first visit; look at its roads |
| 11 | at 5, road to 4 | 1 > 2 > 4 > 5 | 4 was already seen: skip |
| 12 | finish 5 | 1 > 2 > 4 > 5 | no road left: step back |
| 13 | finish 4 | 1 > 2 > 4 | no road left: step back |
| 14 | finish 2 | 1 > 2 | no road left: step back |
| 15 | at 1, road to 3 | 1 | 3 was already seen: skip |
| 16 | finish 1 | 1 | no road left: step back |

All five nodes were entered. The path column is the recursion stack: it grows when the search goes deeper and shrinks when a node is finished.
