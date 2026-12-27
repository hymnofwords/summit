# Lab · A report that loses nothing

### Your task

Write `report.cpp`. It reads lines `name,side,quantity,price` and prints one line per name.

1. Keep prices in ticks of 1/10,000 as `std::int64_t`. Write `parse_price` with `std::optional`. It must refuse: empty text, `.5`, `1.23456`, `12a`, `1.2.3`, `-3`, `1.-5`, a leading space.
2. Write a class `Position` with `fill`, `qty` and `value(price)`. A quantity of 0 or less must be refused *before* anything changes.
3. Read these lines. Count the rejected ones.

```input
KITE,B,100,50.00
LARK,B,10,7.5
KITE,S,40,52
KITE,S,ten,52
LARK,X,1,7

```

4. Print, sorted by name: name, quantity and value at the prices KITE 51.00 and LARK 8.00.
5. Compile with `-Wall -Wextra -Wconversion` and without a single warning.

### Work out by hand first

What are the values of KITE and LARK? How many lines are rejected, and why each one?

### Three questions at the end

6. Which objects exist while line 3 is being read, and when does each one die?
7. What happens if a file has 10 GB? Does the program need 10 GB of memory?
8. Plant an error: change `const Row&` to `Row` in the sort. Is the result still right? What has changed?
