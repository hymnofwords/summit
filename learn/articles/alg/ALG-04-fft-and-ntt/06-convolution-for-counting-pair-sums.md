---
id: ALG-04.06
title: "Convolution for counting pair sums"
level: L7
hard: false
prereqs: [ALG-04.05]
cues: ["count pairs with sum", "sumset", "histogram convolution", "distances in a set", "ordered pairs"]
---

> [!story] The dance floor
> A dance has two queues of dancers. Every dancer wears a number from 0 to 100,000. For every possible total, the host wants to know how many couples, one dancer from each queue, reach it. With 100,000 dancers in each queue there are 10^10 couples, too many to call out.
>
> Then the host notices something. Two dancers wearing 37 are interchangeable. It is enough to know **how many** wear each number. So the host makes two tally sheets, puts the dancers away, and works only with the sheets.

### The picture: tally sheets instead of people

> [!picture] Count first, then multiply
> Turn a list of values into a list of counts. After that, the question about pairs is a product of two lists.
>
> | On the dance floor | In the program |
> |---|---|
> | a number on a back | a value `v` |
> | the tally sheet of one queue | `ca[v]`, how often `v` occurs |
> | a couple | a pair `(x, y)` |
> | the total of a couple | the index `x + y` in the product |
> | the number of couples for a total `s` | the coefficient `c[s]` |

![Two histograms are multiplied; the size of the work depends on the range of the values](img/pairs.svg)

### The idea in plain words

If 3 dancers in the first queue wear 5, and 4 in the second wear 7, they form `3 · 4 = 12` couples with total 12. Do this for every pair of numbers and add up the results with equal totals. That is "multiply all pairs, group by the sum of the indices", the convolution of [[ALG-04.01]]. So the two tally sheets are multiplied like polynomials.

### A tiny example by hand

Take `A = {1, 2}` and `B = {1, 3}`. The tally sheets, for the values 0, 1, 2, 3, are `ca = [0, 1, 1, 0]` and `cb = [0, 1, 0, 1]`.

> [!pause] Predict first
> Which totals can occur, and is any of them reached twice?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The pairs are 1+1, 1+3, 2+1 and 2+3, with totals 2, 4, 3 and 5. All are different, so each count is 1.
>
> </details>

{{trace: ALG-04/pairs.trace.md}}

As polynomials: `(x + x²)(x + x³) = x² + x³ + x⁴ + x⁵`. The exponents are the totals and the coefficients are the counts.

Now give `A` a repeated value: `A = {1, 1, 2}`. Then `ca = [0, 2, 1, 0]`, and the product is `2x² + x³ + 2x⁴ + x⁵`. Total 4 comes from 1 + 3, and there are two dancers wearing 1. The tally sheet handles repeats without extra work.

### The precise version

Let all values lie between 0 and `V`.

1. Build `ca` and `cb`, each of length `V + 1`. Add 1 at the position of each value.
2. Convolve them. The result has length `2V + 1`, for the totals 0 to `2V`.
3. The entry `c[s]` is the number of **ordered** pairs `(x, y)`, with `x` from `A` and `y` from `B`, such that `x + y = s`.

{{code: ALG-04/pairs.teach.cpp region=solve}}

The function at the end is short because the work is done by `multiply` from [[ALG-04.03]]. The code that matters for a new problem is the part that fills the arrays and the part that reads the right index.

### Three small changes that cover most problems

**Differences instead of sums.** You want the number of pairs with `x − y = d`. Replace each `y` by `V − y`, which stays between 0 and `V`. Then `x + (V − y) = d + V`, so the answer for `d` is at index `d + V`. In array terms, you reverse `cb` and shift the reading position.

**Negative values.** If values lie between `−M` and `M`, add `M` to each of them. A sum of two shifted values is too large by `2M`. Read the answer for `s` at index `s + 2M`.

**Pairs inside one list.** You want unordered pairs of **different** elements from the same list. The product `ca · ca` counts each such pair twice, and also counts each element paired with itself. An element `x` with itself gives the total `2x`. So:

`pairs[s] = (c[s] − (number of elements x with 2x = s)) / 2`.

> [!pause] Quick check
> For the list `{1, 1, 2}`, how many unordered pairs have total 2, and what does the formula do?
>
> <details class="answer">
> <summary>Answer</summary>
>
> One pair: the two ones. The product has `c[2] = 2·2 = 4`. Two elements satisfy `2x = 2`. So `(4 − 2)/2 = 1`. ✓
>
> </details>

### Why it works

**In one breath.** When powers are multiplied, exponents add, and the exponents are the values.

**In more detail.** Write `A(x) = Σ x^a`, one term for each element `a` of the first list. Collecting equal powers gives `Σ ca[v]·x^v`. Do the same for `B`. Expanding `A(x)·B(x)` with one term per element gives `x^(a+b)` exactly once for each ordered pair of elements. So the coefficient of `x^s` counts the pairs with `a + b = s`. Multiplying the collected forms gives the same polynomial, since collecting terms does not change it.

**Check on the tiny example.** The four coefficients add up to 4, the number of pairs `2 · 2`. In general the counts must add up to `|A|·|B|`. This is a quick test for any program of this kind. ✓

### What it costs

Building the tallies takes `O(|A| + |B|)`. The product takes `O(V log V)`. The number of elements hardly matters. The **range of the values** does.

| elements per list | range of the values | double loop over pairs | tallies and a transform |
|---:|---:|---:|---:|
| 10 | 10^9 | 100 steps | an array of 10^9 entries: impossible |
| 10^5 | 10^5 | 10^10 steps | about `10^7` butterflies |
| 10^6 | 100 | 10^12 steps | a 101 × 101 double loop on the tallies |

The last row is worth remembering. With a small range you need the tallies, but not the transform.

The counts can be as large as `|A|·|B|`. For `10^5` elements each, that is `10^10`: too big for `int`, but far below `2^53`, so rounding is safe.

### Example problem E1: couples for every total

> **Problem.** Two lists of values between 0 and 20 are given. For every total from 0 to 40, print the number of pairs with that total.
>
> Limits in the local tests: up to 12 values per list.
>
> Example: `{1, 2}` and `{1, 3}` give a 1 at the totals 2, 3, 4 and 5, and 0 elsewhere.

**From first reading to a plan.** "For every total, how many pairs" is the signal. The values are bounded by 20, so the tallies have length 21 and the product length 41. That matches the 41 numbers to print.

**Testing.** The brute force loops over all pairs. The edge cases are a list with a single 0, repeated values, and both lists at the maximum 20.

{{code: ALG-04/pairs.contest.cpp region=snippet}}

### A second example: evenly spaced triples

Given a set of different numbers, count the triples `x < y < z` with `y − x = z − y`. Such a triple has `x + z = 2y`. So:

1. Let `c` be the product of the tally with itself.
2. For each element `y`, look at `c[2y]`. It counts the ordered pairs with total `2y`.
3. Remove the pair `(y, y)` and divide by 2, since `(x, z)` and `(z, x)` are the same triple.
4. Add up over all `y`.

For `{1, 2, 3, 5}`: `c[4]` counts (1,3), (3,1) and (2,2), giving `(3 − 1)/2 = 1` for `y = 2`. For `y = 3`: (1,5), (5,1), (3,3) also give 1. The others give 0. So there are two triples: 1, 2, 3 and 1, 3, 5. ✓

A double loop over `x` and `z` needs `n²` steps. For `n = 10^5` elements in a range of `2·10^5`, the transform finishes in a fraction of a second.

### Pairs with two coordinates

Sometimes a sum has two parts: "how many pairs give the total weight `w` **and** the total price `p`?" Then the counts form a table, and you need a convolution in two directions. You do not need a new transform. Write the table as one long line (this is called Kronecker substitution).

Let each table have `C` columns. The result can have up to `2C − 1` columns. So give every row that much room: cell `(i, j)` goes to position `i·(2C − 1) + j`. Multiply the two lines as usual. Cell `(i, j)` of the result stands at the same kind of position.

Try the tables `1 2 / 3 0` and `1 1 / 0 2`. Here `C = 2`, so each row gets 3 places: `1 2 0 3 0 0` and `1 1 0 0 2 0`. The product is `1 3 2 3 5 4 0 6 0`. Cut it into rows of three: `1 3 2 / 3 5 4 / 0 6 0`. That is the answer.

With rows of only 2 places, the last column of one row would run into the next row and mix with it. The length of the line is the number of result rows times `2C − 1`, so check that it still fits the transform size.

### Where the picture breaks

> [!picture] Where the dance floor misleads
> The host counts couples. A program counts pairs, and it needs to know which pairs you mean.
>
> | The picture suggests | What is true |
> |---|---|
> | a couple has no order | the product of a list with itself counts `(x, y)` and `(y, x)` |
> | nobody dances with themselves | the product pairs each element with itself |
> | numbers on backs are small | memory grows with the largest value, not with the number of dancers |
> | only the count of couples matters | if you need to **name** a pair, you must search for it separately |

### Mistakes and misconceptions

> [!watch] Multiplying the lists themselves
> Convolving the raw values `[1, 2]` and `[1, 3]` gives `[1, 5, 6]`. These are sums of products of values, and they mean nothing here. Convolve the counts.

> [!watch] Treating ordered pairs as unordered
> For the list `{1, 2}` with itself, `c[3] = 2`, from (1, 2) and (2, 1). A statement that asks for pairs `i < j` wants 1. Halve after removing the self-pairs.

> [!watch] Halving before removing self-pairs
> For `{1, 2}`, `c[2] = 1` from the pair (1, 1). Integer division gives `1/2 = 0`, which looks right by luck. For `{1, 1}` the count `c[2] = 4` gives 2, but the right answer is 1. Subtract first.

> [!watch] Using a negative value as an index
> `ca[−3]` writes outside the array. It may not crash at once. Shift all values by the same amount, and shift the reading index by **twice** that amount.

> [!watch] Shifting the answer by the wrong amount
> With values from −5 to 5 and a shift of 5, the total 0 sits at index 10, not at index 5. Test with one pair whose total you know.

> [!watch] Sizing the tally by the number of elements
> With 3 elements and a maximum value of 20, an array of length 3 is far too short. The length is the largest value plus 1.

> [!watch] Storing counts in `int`
> Two lists with 100,000 copies of the same value give one count of `10^10`. In 32 bits this wraps to `1,410,065,408`. Use `long long`.

### Check yourself

**1. Compute by hand.** Two dice with faces 1 to 6. How many ways are there to throw a total of 4?

<details class="answer">
<summary>Answer</summary>

3: 1+3, 2+2 and 3+1. The product of the two tallies has coefficient 3 at `x⁴`.

</details>

**2. Predict.** `A` has 7 elements and `B` has 9. What do all entries of the result add up to?

<details class="answer">
<summary>Answer</summary>

63. Each ordered pair is counted exactly once, at its total.

</details>

**3. True or false.** If both lists grow from 10^4 to 10^6 elements with the same value range, the transform takes 100 times longer.

<details class="answer">
<summary>Answer</summary>

False. The transform depends on the range only. Filling the tallies grows, but that is one step per element.

</details>

**4. Find the bug.** To count pairs with `x − y = d`, a learner reverses `cb` (length `V + 1`) and reads index `d`.

<details class="answer">
<summary>Answer</summary>

The index is shifted by the reversal. Element `y` moved to `V − y`, so the answer is at index `d + V`.

</details>

**5. What changes if.** you count triples `(x, y, z)` with a given total, one from each of three lists?

<details class="answer">
<summary>Answer</summary>

Multiply all three tallies. The result has length `3V + 1`, and a count can reach the product of the three list lengths. Check the size of the numbers again.

</details>

**6. Choose.** 2,000 values up to 10^9, count pairs with total exactly `T`. Which method?

<details class="answer">
<summary>Answer</summary>

Not this one: the range is too large and only one total is asked for. Sort and use two pointers, or store the values in a map. That is `O(n log n)`.

</details>

**7. Explain it back.** Why does a multiplication of polynomials count anything?

<details class="answer">
<summary>Answer</summary>

Each element is a term with coefficient 1 whose exponent is its value. Multiplying picks one term from each factor in every possible way, and the exponents add. Equal totals collect in one coefficient, which is then a count.

</details>

### Change one thing

You are given a binary string of length `10^5`. For every distance `d`, count the pairs of ones that are `d` apart. Predict the arrays before reading on.

The positions of the ones are the values, so the string itself is the tally. Multiply it by its reverse. With length `n`, the count for distance `d` is at index `n − 1 + d`, and index `n − 1` holds the number of ones.

### Quick recap

- Convolve **counts**, not values.
- The index of the result is the total; the coefficient is the number of ordered pairs.
- Reverse one list for differences, shift for negative values.
- Inside one list, remove self-pairs, then halve.
- The cost depends on the range of the values.
