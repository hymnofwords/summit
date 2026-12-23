| what | elements | bytes requested | bytes per element |
|---|---:|---:|---:|
| `vector<int>` | 1000000 | 4000000 | 4.000 |
| `vector<long long>` | 1000000 | 8000000 | 8.000 |
| `vector<bool>` | 1000000 | 125000 | 0.125 |
| `vector<Loose>`, 12 bytes each | 1000000 | 12000000 | 12.000 |
| `vector<Tight>`, 8 bytes each | 1000000 | 8000000 | 8.000 |
| 1000 rows of 1000 ints (`vector<vector<int>>`) | 1000000 | 4024000 | 4.024 |
| one flat `vector<int>` of 1000 x 1000 | 1000000 | 4000000 | 4.000 |
| `set<int>` with 10^6 numbers | 1000000 | 40000000 | 40.000 |
| 10^6 separate one-number vectors | 1000000 | 28000000 | 28.000 |
| 5000 x 5000 grid of `int` | 25000000 | 100000000 | 4.000 |
| 5000 x 5000 grid of `char` | 25000000 | 25000000 | 1.000 |
| 5000 x 5000 grid of `vector<bool>` bits | 25000000 | 3125000 | 0.125 |
