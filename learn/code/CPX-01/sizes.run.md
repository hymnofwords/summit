```output
Sizes on this machine (bytes)

char, bool                       1
short                            2
int, float                       4
long long, double                8
long double                     16
a pointer                        8
pair<int, int>                   8
pair<long long, int>            16
array<int, 3>                   12
struct { char; int; char }      12
struct { int; char; char }       8

Where the padding goes in the first struct:
  a at offset 0, b at offset 4, c at offset 8, total 12
  b at offset 0, a at offset 4, c at offset 5 (reordered), total 8

The objects themselves, before any elements (the elements live elsewhere):
vector<int> object              24
string object                   32
set<int> object                 48
unordered_map<int, int> object    56

Fixed-size bit containers:
bitset<1000>                   128
bitset<1000000>             125000
```

Exit code: 0
