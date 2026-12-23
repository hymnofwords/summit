Strip `..#...#.....` (# is a pit). A move slides the token 1 to 3 squares to the right onto a square that is not a pit. The player who cannot move loses. Squares are filled from the right.

| square | pit? | squares it can reach | any losing square among them? | verdict for the player to move |
|:---:|:---:|:---|:---:|:---:|
| 11 | no | none | no | loses |
| 10 | no | 11(L) | yes | wins |
| 9 | no | 10(W), 11(L) | yes | wins |
| 8 | no | 9(W), 10(W), 11(L) | yes | wins |
| 7 | no | 8(W), 9(W), 10(W) | no | loses |
| 6 | yes | - | - | - |
| 5 | no | 7(L), 8(W) | yes | wins |
| 4 | no | 5(W), 7(L) | yes | wins |
| 3 | no | 4(W), 5(W) | no | loses |
| 2 | yes | - | - | - |
| 1 | no | 3(L), 4(W) | yes | wins |
| 0 | no | 1(W), 3(L) | yes | wins |

7 of the 10 open squares are winning for the player to move.
