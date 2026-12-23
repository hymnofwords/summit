| Input | Why this test | Expected | Program printed | |
|---|---|---:|---:|---|
| `8 0` | sample 1 | 600 | 600 | ok |
| `30 1` | sample 2 | 700 | 700 | ok |
| `40 0` | sample 3 | 900 | 900 | ok |
| `11 0` | below the child limit | 600 | 600 | ok |
| `12 0` | at the child limit | 900 | 600 | **wrong** |
| `13 1` | above it, student | 700 | 700 | ok |
| `64 0` | below the senior limit | 900 | 900 | ok |
| `65 0` | at the senior limit | 500 | 900 | **wrong** |
| `66 1` | above it, student | 500 | 500 | ok |
| `10 1` | child and student | 600 | 600 | ok |
