# Solution

### By hand

KITE: buy 100 at 50, sell 40 at 52. Cash −5,000 + 2,080 = −2,920; 60 × 51 = 3,060. Value **140**. LARK: −75 + 10 × 8 = **5**. Rejected: `ten` is not a number, `X` is not a side, and the last line is empty: **3**.

### Reading prices

{{code: lab/basics.cpp region=parse}}

### The position

{{code: lab/basics.cpp region=position}}

### The report

{{code: lab/basics.cpp region=report}}

### The questions

6. `line` lives as long as the loop. `cells`, `name`, `side`, `qty` and `price` are created anew for each line and die at the closing bracket of the loop, also when `continue` jumps there. `book` dies at the end of the function; `rows` is returned.
7. **No.** Only one line at a time and one position per name are kept. The memory depends on the number of names.
8. The result is the same. But every comparison now copies two rows, each with a string: about n log₂ n comparisons × 2 copies. For a few names nobody notices.

### Check yourself

The complete program with all tests is `learn/quant/topics/S07/lab/basics.cpp`:

```bash
g++ -std=c++20 -O2 -Wall -Wextra -Wconversion basics.cpp -o basics
./basics
```

It ends with `S07 basics PASS`.
