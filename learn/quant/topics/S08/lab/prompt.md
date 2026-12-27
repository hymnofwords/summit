# Lab · Find the reason

### Part 1: predict

Write down your guess before you measure: faster, slower or equal, and by what factor?

| | Version A | Version B |
|---|---|---|
| 1 | sum of prices in a vector of 64-byte ticks | sum of an array of prices |
| 2 | new vector of 64 ints per message | one vector, cleared each time |
| 3 | `if (x >= 128) s += x;` on random values | the same on sorted values |
| 4 | virtual call per price | template |
| 5 | 2,000 links in a circle | 4,000,000 links in a circle |

### Part 2: measure

Write a small program for each row. Use a helper that repeats 15 times and takes the smallest value, and one that keeps the compiler from deleting the result. For every row: **first compare the results**, then the times.

### Part 3: explain

1. In which rows is memory the limit, in which the guess at the branch, in which the compiler's view?
2. In row 3, look at whether the compiler has replaced the `if`. How do you notice it?
3. What is the smallest step of your clock? Write a loop that finds out.
4. Fill a vector with 2 million numbers without `reserve`, in blocks of 100. Show p50, p99 and the largest value. Then with `reserve`. What changes, and what does not?
