## The 60-second version

**Many values of one polynomial can be found together by repeatedly replacing it with a shorter remainder.**

For `P` of length `n` and `m` points, a tree of products of the factors `(x - x_i)` is built, `P` is reduced modulo the product at the root, and the remainders are pushed down to the leaves. The cost is about `O((n + m) log^2 m)` instead of `O(n m)`. The same tree, read from the leaves up, rebuilds a polynomial from its values. The full lesson is [[RARE-12.01]].

## Use this when

**One polynomial, very many arguments,** and both sizes are around a hundred thousand.

**The coefficients are wanted from values** at points with no pattern.

**The answer is a product of many linear factors,** or a factorial far beyond what a loop can reach.

**Not this article:**
- The transform that multiplies polynomials: [[ALG-04]].
- One new value from consecutive samples: [[RARE-07.01]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Count the pairs.** If `n` times `m` is below about a hundred million, use Horner for each point.
2. **Look at the points.** Powers of one number mean the chirp-z transform; consecutive integers mean factorials.
3. **Check the modulus** for an NTT-friendly prime.
4. **Build the product tree** over the points.
5. **Reduce and descend,** finishing small blocks with Horner.
6. **To interpolate,** evaluate the derivative of the root and combine upwards.
7. **Test** against Horner, and by a round trip for interpolation.

## Cheat card

| Task | Tool | Cost |
|---|---|---|
| value at one point | Horner | O(n) |
| product of m linear factors | product tree | O(m log^2 m) |
| 1/F modulo x^k | Newton doubling | O(k log k) |
| quotient and remainder | reversed inverse | O(n log n) |
| values at m points | tree and remainders | O(m log^2 m) |
| coefficients from m values | tree and derivative | O(m log^2 m) |
| points q^i | chirp-z | one convolution |

**Identities to remember.** `P(a)` is the remainder of `P` divided by `x - a`. `rev(Q)` equals `rev(A)` times the inverse of `rev(B)`, cut to `n - m + 1` terms. The Newton step is `G` times `(2 - F G)`. The derivative of the root product at `x_i` is the product of the differences from all other points.

**The three most common bugs.** A quotient that is one term short or still reversed. A leaf factor with the wrong sign. A child that divides the wrong product.

**Before you submit.** Try one point, one coefficient, the point 0, repeated points, and a polynomial much longer than the point list. Then time the largest input, because a correct but slow transform is the usual failure.

### Is it worth it?

The code is long, about a hundred lines with the transform. Before typing it, spend a minute on the limits. A judge that gives several seconds and sizes of fifty thousand may accept the double loop written with care: the inner step is one multiplication and one remainder, and modern machines do a few hundred million of those per second. Above a hundred thousand on both sides there is no such escape.

### What to prepare in advance

Keep the transform, the series inverse and the division as a tested block that you paste without reading. The tree code is then twenty lines, and errors in a contest are almost always in those twenty. Test the block once against school multiplication and school division on random input, and do not edit it afterwards.

### Worked examples of the recognition step

**Scores under many settings.** A game gives a score that is a fixed polynomial of a multiplier, and a hundred thousand players each choose their own multiplier. One polynomial, many arguments: this is evaluation as it stands.

**Counting subsets by size.** Given numbers `a_i`, the coefficient of `x^k` in the product of all `(1 + a_i x)` is the sum of products over all subsets of size `k`. No points are involved at all; the product tree alone answers every `k` at once, by multiplying neighbouring factors in pairs so that the sizes stay balanced.

**Recovering a hidden formula.** A black box can be queried at chosen positions and is known to be a polynomial of degree below a hundred thousand. Query any distinct positions and interpolate. If you may choose the positions, choose roots of unity and use the inverse transform, which is far shorter.

**A factorial beyond the loop limit.** The argument is near a billion and the modulus is a large prime. Group the factors into blocks of about thirty thousand and evaluate one block polynomial at the block starts.

### A note on balance

Every method here depends on splitting into halves of nearly equal size. Multiplying factors one after another into a growing product costs the square of the count, because each step touches the whole product so far. Multiplying in pairs, then pairs of pairs, keeps both operands the same size, and that is what the transform is good at. The same idea, merge the two smallest first, applies when the factors have different degrees.

### Reading the answer you get back

The values come back in the order the points were given, one for each point, including repeats. Coefficients from interpolation start at the constant term and may end in zeros when the true degree is lower than the number of points; keep them or trim them as the statement asks. All results are residues between zero and the modulus minus one, so a negative quantity appears as a large number, and a quotient of two integers appears as the residue that satisfies the multiplication, not as a rounded decimal.

### Practice assignment · Three problems

Three tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 and 03 are folded.

**Run your code locally.** Open `learn/work/RARE-12/Practice`, write your solution in `01.cpp` (through `03.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The sensor readings

Print the value of a polynomial at each of `m` points, modulo 998244353.

`n m`, then `n` coefficients from the constant term up, then `m` points.

**Sample input**

```input
3 2
1 2 3
0 1

```

**Sample output**

```output
1 6
```

<details class="spoiler">
<summary>Hint for 01</summary>

Which smaller polynomial has the same values on half of the points?

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
1 1
5
7

```

```output
5
```

**Test 2** — An edge case

```input
4 4
1 2 0 1
1 2 3 4

```

```output
4 13 34 73
```

**Test 3** — A random case

```input
1 3
9
1 2 3

```

```output
9 9 9
```

**Test 4** — A larger case

```input
3 3
0 0 1
5 5 998244352

```

```output
25 25 1
```

**Test 5** — Another large case

```input
30 40
1 2 5 10 17 26 37 50 65 82 101 122 145 170 197 226 257 290 325 362 401 442 485 530 577 626 677 730 785 842
0 3 6 9 12 15 18 21 24 27 30 33 36 39 42 45 48 51 54 57 60 63 66 69 72 75 78 81 84 87 90 93 96 99 102 105 108 111 114 117

```

```output
1 669321137 875489959 682281676 413549266 708696880 828446196 800101779 112575148 547318910 328061457 231583971 964677572 626156012 922425711 391733427 305573080 740641095 374108718 791500415 579763734 831623062 366181889 226409472 615900489 108790530 512785303 880729036 233368583 313990741 177219304 27916822 528900923 718643550 930787193 694734430 376212325 92696308 283321709 463558119
```

</details>

<details class="spoiler">
<summary>Task 02 · The long division</summary>

#### 02 · The long division

Print the quotient and the remainder of `A` divided by `B`, modulo 998244353. Print `n-m+1` quotient coefficients (an empty line if `n < m`), then `m-1` remainder coefficients, both from the constant term up.

`n m`, then `A`, then `B`; the last coefficient of `B` is not zero.

**Sample input**

```input
4 3
1 2 0 1
2 998244350 1

```

**Sample output**

```output
3 1
998244348 9
```

<details class="spoiler">
<summary>Hint for 02</summary>

Read both polynomials backwards.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
2 2
6 1
3 1

```

```output
1
3
```

**Test 2** — An edge case

```input
3 3
5 6 7
1 2 3

```

```output
332748120
665496238 332748119
```

**Test 3** — A random case

```input
3 2
0 0 1
998244352 1

```

```output
1 1
1
```

**Test 4** — A larger case

```input
5 2
2 4 6 8 10
2 1

```

```output
998244297 30 998244341 10
114
```

**Test 5** — Another large case

```input
6 3
1 1 1 1 1 1
1 0 1

```

```output
0 0 1 1
1 1
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Rebuilding the curve</summary>

#### 03 · Rebuilding the curve

Print the `m` coefficients, from the constant term up, of the polynomial of degree below `m` through the given points, modulo 998244353.

`m`, then `m` distinct positions, then `m` values.

**Sample input**

```input
2
1 2
4 13

```

**Sample output**

```output
998244348 9
```

<details class="spoiler">
<summary>Hint for 03</summary>

The derivative of the product of all factors gives the weights.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1
5
9

```

```output
9
```

**Test 2** — An edge case

```input
3
0 1 2
0 0 0

```

```output
0 0 0
```

**Test 3** — A random case

```input
4
1 2 3 4
4 13 34 73

```

```output
1 2 0 1
```

**Test 4** — A larger case

```input
3
998244352 0 1
1 0 1

```

```output
0 0 1
```

**Test 5** — Another large case

```input
5
10 20 30 40 50
1 2 3 4 5

```

```output
0 299473306 0 0 0
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the descent in [[RARE-12.01]].
- Task 02: division through reversal in [[RARE-12.01]].
- Task 03: fast interpolation in [[RARE-12.01]].
