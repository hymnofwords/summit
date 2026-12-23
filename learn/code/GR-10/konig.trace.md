Edges a-x, b-x, b-y, c-y. Maximum matching a-x, b-y; c is free.

| reached from free c | how |
|:---:|:---|
| c | free left vertex |
| y | edge c-y |
| b | matched edge y-b |
| x | edge b-x |
| a | matched edge x-a |

Cover = unreached left (none) plus reached right (x, y): size 2.
