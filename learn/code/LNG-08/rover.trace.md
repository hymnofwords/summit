| Step | Cmd | `pos` | `dir` | `fuel` | What happened |
|---:|---|---:|---|---:|---|
| 0 | start | 2 | R | 3 | initial state |
| 1 | `M` | 3 | R | 2 | moved 1 step |
| 2 | `M` | 2 | L | 1 | wall bounce, then moved |
| 3 | `M` | 1 | L | 0 | moved 1 step |
| 4 | `M` | 1 | L | 0 | no fuel: stayed put |
| 5 | `C` | 1 | L | 2 | recharged +2 |
| 6 | `M` | 0 | L | 1 | moved 1 step |
| 7 | `T` | 0 | R | 1 | turned around (0 fuel) |
