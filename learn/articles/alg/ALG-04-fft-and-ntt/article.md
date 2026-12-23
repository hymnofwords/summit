## The 60-second version

A **convolution** takes two lists and adds every product `a[i]·b[j]` into position `i + j`. Multiplying polynomials is the best-known case. Counting pairs by their sum, matching a pattern at every shift, and adding dice are the same operation in other clothes.

Two loops do it in `O(n·m)`. The **fast Fourier transform** does it in `O(n log n)`, in three moves: turn both lists into values at special points, multiply the values one by one, and turn the result back. For two lists of `10^5` numbers, that is 0.15 seconds instead of 6.5 on this machine.

There are two versions. The **FFT** uses complex numbers and rounds at the end. The **NTT** uses whole numbers modulo a special prime and is exact, but tells you only the remainder.

Read the lessons in this order:

- **The job and its cost:** [[ALG-04.01]].
- **Why values are easier to multiply than coefficients:** [[ALG-04.02]].
- **The fast version:** [[ALG-04.03]].
- **When rounding is safe:** [[ALG-04.04]].
- **The exact version modulo a prime:** [[ALG-04.05]].
- **Counting pairs by their sum:** [[ALG-04.06]].
- **Matching with wildcards:** [[ALG-04.07]].
- **Powers of a polynomial, and the AtCoder Library:** [[ALG-04.08]].
- **Any modulus:** [[ALG-04.09]].
- **Saving transforms, and the circuit view:** [[ALG-04.10]].

## Use this when

- **The answer for index `k` is a sum over `i + j = k`,** and you need it for many `k`.
- **The indices have a fixed difference** instead. Reverse one list, and it becomes a fixed sum.
- **You count pairs by total,** and the values have a small range, say up to `10^6`.
- **A pattern slides along a text,** and for each position you want a sum of products.
- **You combine many independent choices** and want the number of ways for each total.
- **The modulus is 998244353.** On its own this proves nothing, but together with a sum over `i + j` it is a strong hint.

**Not this article:**

- The indices are combined with AND, OR or XOR instead of `+`: the subset transforms in [[ALG-03]].
- A linear recurrence with few terms and a huge index: [[ALG-01]].
- The operation is a maximum or a minimum instead of a sum. No transform like this one exists for it. Look for convexity or another structure.
- Only **one** total is asked for. A single loop or a hash map is enough.

## When you're stuck on a problem like this

Work through these in order and stop at the first one that gives a next step.

1. **Write the answer as a formula with a sum.** Which index is fixed, and which ones move? If two moving indices have a fixed sum or a fixed difference, you have a convolution.
2. **Is the list of values or the list of counts the right one?** For questions about pairs of values, build counts first.
3. **Look at the sizes.** If the shorter list has fewer than about 60 entries, or `n·m` is below `10^8`, use two loops.
4. **Look at the modulus.** 998244353: use the NTT. Another modulus: three primes or splitting. None: compute the largest possible coefficient and choose.
5. **Compute the largest coefficient** as length times largest value times largest value. Compare it with `2^53` for the FFT and with the prime for the NTT.
6. **Is the condition not a product?** Try to write it as a polynomial in the two letters or values. Each term becomes one convolution.
7. **Are there many factors?** Multiply in halves. If they are all equal, use repeated squaring.
8. **Does the problem go round in a circle?** Compute the ordinary product and add entry `k + n` onto entry `k`.

## Cheat card

| You want | Use | Watch out for |
|---|---|---|
| product, small integers | FFT with rounding | the bound `L·M² ≪ 2^53` |
| product modulo 998244353 | NTT, root 3 | size at most `2^23` |
| product modulo anything | three primes and Garner | 128 bits in the last step |
| short lists | two loops | overflow of the sum |
| pairs by sum | counts, then a product | ordered pairs, self-pairs |
| pairs by difference | reverse one list of counts | the answer moves by the largest value |
| matching with holes | `p·t·(p − t)²`, three products | index `s + m − 1` |
| number of agreements per shift | one product per letter | many letters are slow |
| `k` equal factors | repeated squaring, cut after each step | keep `L + 1` entries |
| circular product | fold the ordinary product | choose the full size first |

**Numbers to remember**

- `998244353 = 119·2^23 + 1`, primitive root 3.
- `2^53 ≈ 9·10^15`: beyond it, `double` skips integers.
- A transform of size `2^20` has about `10^7` butterflies.
- Two lists of lengths `n` and `m` give `n + m − 1` numbers. The transform size is the next power of two.

**The mistakes that cost the most time**

1. The size covers the inputs and not the output, so the last terms wrap onto the first ones.
2. The division by `n` is missing, and every result is too large by the same factor.
3. After reversing a list, the answer is read at the wrong index.
4. Small tests pass and large values fail, because of rounding or because one prime is not enough.

**Before you submit.** Test two lists of length 1. Test lengths where `n + m − 1` is exactly a power of two, and one more than that. Test all values at the maximum. Compare with two loops on random small inputs. In a contest, change only the code that fills the lists and reads the answer, never the transform itself.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/ALG-04/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The catering list

Print the coefficients of the product of two polynomials.

`n m`, then `n` and `m` coefficients in `[-100, 100]`.

**Sample input**

```input
2 2
1 2 3 1

```

**Sample output**

```output
3 7 2
```

<details class="spoiler">
<summary>Hint for 01</summary>

FFT and round.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
3 2
1 2 3 4 5

```

```output
4 13 22 15
```

**Test 2** — An edge case

```input
1 1
-7 8

```

```output
-56
```

**Test 3** — A random case

```input
12 11
-77 58 70 91 62 31 -91 61 -6 12 35 -73 74 16 53 -28 -4 88 8 13 -64 -88 -77

```

```output
-5698 3060 2027 13084 8438 -859 -1292 8224 8843 16607 1872 -27686 -11948 -20567 2027 5107 -3965 -5066 -3783 668 3729 5621
```

**Test 4** — A larger case

```input
4 4
1 1 1 1 1 1 1 1

```

```output
1 2 3 4 3 2 1
```

**Test 5** — Another large case

```input
8 3
39 -27 -8 65 80 10 50 44 -7 63 80

```

```output
-273 2646 1475 -3119 2895 10170 6680 3642 6772 3520
```

</details>

<details class="spoiler">
<summary>Task 02 · The dance floor</summary>

#### 02 · The dance floor

For each sum from 0 to 40, print how many pairs (one value from each list) reach it.

`n m`, then two lists of values in `[0, 20]`.

**Sample input**

```input
2 2
1 2 1 3

```

**Sample output**

```output
0 0 1 1 1 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
```

<details class="spoiler">
<summary>Hint for 02</summary>

Histograms, then multiply.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
3 3
1 1 1 2 2 2

```

```output
0 0 0 9 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
```

**Test 2** — An edge case

```input
2 1
0 20 0

```

```output
1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
```

**Test 3** — A random case

```input
2 5
16 13 2 0 0 20 16

```

```output
0 0 0 0 0 0 0 0 0 0 0 0 0 2 0 1 2 0 1 0 0 0 0 0 0 0 0 0 0 1 0 0 1 1 0 0 1 0 0 0 0
```

**Test 4** — A larger case

```input
4 2
5 5 5 5 5 5

```

```output
0 0 0 0 0 0 0 0 0 0 8 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
```

**Test 5** — Another large case

```input
7 3
18 7 0 10 11 16 5 0 0 6

```

```output
2 0 0 0 0 2 1 2 0 0 2 3 0 1 0 0 3 1 2 0 0 0 1 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The stencil</summary>

#### 03 · The stencil

Print the count and positions where the pattern matches the text; `?` matches anything.

Two words: text and pattern.

**Sample input**

```input
abacab a?a

```

**Sample output**

```output
2
0 2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Three convolutions.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
aaaa aa

```

```output
3
0 1 2
```

**Test 2** — An edge case

```input
abc b

```

```output
1
1
```

**Test 3** — A random case

```input
cc?bbac? b?

```

```output
3
2 3 4
```

**Test 4** — A larger case

```input
a??b ab

```

```output
3
0 1 2
```

**Test 5** — Another large case

```input
cacba?aaccb? a

```

```output
6
1 4 5 6 7 11
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The clockmaker</summary>

#### 04 · The clockmaker

Print the product modulo 998244353.

`n m`, then the coefficients.

**Sample input**

```input
2 2
1 2 3 1

```

**Sample output**

```output
3 7 2
```

<details class="spoiler">
<summary>Hint for 04</summary>

NTT.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
2 2
998244352 998244352 998244352 998244352

```

```output
1 2 1
```

**Test 2** — An edge case

```input
1 3
5 1 2 3

```

```output
5 10 15
```

**Test 3** — A random case

```input
10 6
146293523 227050818 120210680 745763463 178108002 460616040 622465147 558913402 580473598 983451620 735798235 9110134 383696946 297795543 73067242 604947206

```

```output
644175915 234916635 885950666 816490761 681675927 518907822 356872599 77690628 52796233 745913003 70636788 157668423 770653980 150831584 896164388
```

**Test 4** — A larger case

```input
3 3
998244352 1 2 3 4 5

```

```output
998244350 998244352 5 13 10
```

**Test 5** — Another large case

```input
2 5
809574595 184313070 430930267 479289740 339700438 72439484 208771093

```

```output
505093467 665842814 56651866 363069778 478867859 853764515
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The dice table</summary>

#### 05 · The dice table

Print the number of ways modulo 998244353 to reach each total `0..limit` with `k` dice.

`faces k limit`.

**Sample input**

```input
2 2 4

```

**Sample output**

```output
0 0 1 2 1
```

<details class="spoiler">
<summary>Hint for 05</summary>

Polynomial power.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
6 2 12

```

```output
0 0 1 2 3 4 5 6 5 4 3 2 1
```

**Test 2** — An edge case

```input
3 4 3

```

```output
0 0 0 0
```

**Test 3** — A random case

```input
2 11 7

```

```output
0 0 0 0 0 0 0 0
```

**Test 4** — A larger case

```input
6 30 60

```

```output
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 30 465 4960 40920 278256 1623130 8346780 38594070 162862840 634517796 306965054 862250084 312205105 356106854 418446031 674407606 416778921 14056610 874553386 576890612 391974649 717740525 37467198 675360725 572657833 493544538 679589953 280077621 943607333 132962233
```

**Test 5** — Another large case

```input
3 9 33

```

```output
0 0 0 0 0 0 0 0 0 1 9 45 156 414 882 1554 2304 2907 3139 2907 2304 1554 882 414 156 45 9 1 0 0 0 0 0 0
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The three witnesses</summary>

#### 06 · The three witnesses

Print the product modulo `m`.

`n m mod`, then coefficients below `mod`.

**Sample input**

```input
2 2 1000000007
1000000006 1000000006 1000000006 1000000006

```

**Sample output**

```output
1 2 1
```

<details class="spoiler">
<summary>Hint for 06</summary>

Three primes and CRT.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 1 2
1 1

```

```output
1
```

**Test 2** — An edge case

```input
3 3 1000000007
999999999 999999998 999999997 999999996 999999995 999999994

```

```output
88 195 322 237 130
```

**Test 3** — A random case

```input
9 7 810886892
642534896 43906096 583668908 723089192 211351553 772669322 321663173 686878670 4899251 287213740 622335550 553152333 29841373 279520203 635385457 477334481

```

```output
567218720 612937004 415587256 196405124 674701984 484818954 431384913 322037037 782449070 91428324 682127263 252764112 613398388 766871757 665470463
```

**Test 4** — A larger case

```input
2 2 100
99 99 99 99

```

```output
1 2 1
```

**Test 5** — Another large case

```input
5 7 811392618
220156030 683240035 388054285 121841567 399720178 522584998 73477861 480052665 647813260 665275484 603296253 178724845

```

```output
370009276 197809952 366978833 653827252 380310552 607847419 125564405 47009952 555682140 479041955 482866858
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the butterflies in [[ALG-04.03]].
- Task 02: tallies in [[ALG-04.06]].
- Task 03: the weighted square in [[ALG-04.07]].
- Task 04: roots mod p in [[ALG-04.05]].
- Task 05: squaring in [[ALG-04.08]].
- Task 06: Garner in [[ALG-04.09]].
