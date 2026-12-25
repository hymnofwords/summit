---
id: DP-04.07
title: "Sum over subsets (intro)"
level: L5
hard: false
prereqs: [DP-04.06]
cues: ["sum over subsets", "SOS DP", "for every mask sum over its submasks", "count elements that are submasks of x", "pairs with a AND b equal to zero", "n * 2^n", "zeta transform"]
---

> [!story] The shop of bundles
> A shop keeps a sales figure for every bundle made of three extras: case, charger and strap. The manager asks, for each bundle, the total sales of **all bundles contained in it**. For three extras that is easy by hand. For 20 extras there are a million bundles and 3.5 billion bundle-and-part pairs.
>
> There is a way that needs only about 20 million additions. It handles one extra at a time.

The task is: given `a[mask]` for every mask of `n` bits, compute `F[mask] = sum of a[sub]` over all submasks `sub`. The loop of [[DP-04.06]] does it in `3^n`. Processing one bit per pass does it in `n * 2^n`.

### The picture: one question at a time

> [!picture] Adding the case, then the charger, then the strap
> First, every bundle that has a case adds in the figure of the same bundle without it. Now each total covers "with or without the case". Repeat for the charger, then the strap. After three passes, each total covers every choice.
>
> | In the shop | In the program |
> |---|---|
> | an extra | a bit |
> | one pass over all bundles | the loop over masks for one bit |
> | "with or without the case" | adding `a[mask ^ bit]` |
> | total after all passes | `F[mask]` |

![Three passes; in pass b the masks with bit b add the entry without it.](img/sos.svg)

### The idea in plain words

**After processing bits** `0..i-1`**, each entry holds the sum over submasks that differ from it only in those bits.** Processing bit `i` adds the half that lacks bit `i`. It is exactly the prefix sum of an `n`-dimensional box whose every side has length 2.

### A tiny example by hand

Start with the values 1 to 8 on the masks `000` to `111`.

> [!pause] Before the table: predict
> What is the final entry at mask `011`? Which original values does it add?

{{trace: DP-04/sos.trace.md}}

Mask `011` ends at `1 + 2 + 3 + 4 = 10`: the values at `000, 001, 010, 011`. Mask `111` ends at the total, `36`.

### The precise version

```text
for bit = 0 .. n-1:
    for mask = 0 .. 2^n - 1:
        if mask has bit:
            a[mask] += a[mask without bit]
```

{{code: DP-04/sos.teach.cpp region=solve}}

Rules to remember:

1. **The bit loop is outside.** Swapping the loops gives wrong sums.
2. **The update is in place,** because the entry read does not have the bit and so is not changed in this pass.
3. **Use 64-bit sums** when values are large.
4. **To undo,** run the same passes and subtract. This is the inverse, used to recover `a` from `F`.

### Why it works

**In one breath.** Each submask is added exactly once, through the unique sequence of bits where it differs from the mask.

**Proof by induction on the number of passes.** Claim: after passes `0..i-1`, `a[mask]` is the sum of the original values over submasks that agree with `mask` on bits `i` and higher. Before any pass, that is only `mask` itself. In pass `i`, if `mask` has bit `i`, we add `a[mask without bit i]`, which by induction covers the submasks that lack bit `i` and agree above. Together with the old value, covering those that have it, we get all submasks agreeing on bits above `i`. If `mask` lacks bit `i`, nothing changes and the claim still holds. After `n` passes every submask is covered.

**Check on the tiny example.** Column after bit 0 shows `3` at mask `001`, which is `1 + 2`. ✓

### What it costs

`n * 2^n / 2` additions and no extra memory. For `n = 20` about 10 million; for `n = 23` about 100 million.

| method | work for `n = 20` |
|:---|:---:|
| test every pair | about `10^12` |
| submask loop | about 3.5 billion |
| one bit at a time | about 10 million |

### Example problem E1: the shop totals

> **Problem.** Given `2^n` numbers, print for every mask the sum over all its submasks.
>
> Limits: `0 ≤ n ≤ 20`, values may be negative.

**Plan.** The passes above.

**Testing.** The program was compared with a direct double loop for `n <= 6`.

**Contest version** walks the array in blocks of length `2^bit`:

{{code: DP-04/sos.contest.cpp region=snippet}}

**Why it is the same.** In each block of `2h` entries, the second half is exactly the masks with that bit set, and each pairs with the entry `h` places earlier.

### What it is for

**Counting submask elements.** Put `a[v] = number of items with value v`. After the transform, `F[mask]` is the number of items that use only bits inside `mask`.

**Partner with no common bits.** Two numbers have `x AND y = 0` exactly when `y` is a submask of the complement of `x`. So for each item, `F[all ^ x]` counts its partners. With a million items and 20 bits this takes about 30 million steps, far better than `10^12` pairs.

**Superset sums.** Swap the condition: for masks **without** the bit, add the entry with it. Then `F[mask]` sums over supersets.

**Best value over submasks.** Replace `+=` by `max`. Keeping the best two values gives the two largest items fitting inside each mask.

### Example problem E2: pairs with nothing in common

> **Problem.** Four devices have feature sets 1, 2, 3 and 4, written as three-bit numbers. How many pairs share no feature?

Count each value once, then run the transform. `F[mask]` is now the number of devices whose features all lie inside `mask`. For device `v`, ask for `F` at the complement of `v`.

| device | binary | complement | devices inside the complement |
|:---:|:---:|:---:|:---|
| 1 | 001 | 110 | 2, 4 |
| 2 | 010 | 101 | 1, 4 |
| 3 | 011 | 100 | 4 |
| 4 | 100 | 011 | 1, 2, 3 |

The counts are `2 + 2 + 1 + 3 = 8`. Each pair was seen from both sides, so there are **4** pairs: (1, 2), (1, 4), (2, 4) and (3, 4).

A device with no features is inside its own complement. It would count itself once, so subtract one for each such device before halving.

### Undoing the transform

Run the same loops with `-=`. After the passes, each entry again holds its own value only. This gives a way to count "exactly this mask" when "inside this mask" is easy to count.

For example, the number of ways to choose items whose OR is **inside** `mask` is `2^F[mask]`, since any choice of the items inside will do. Undo the transform on that table, and each entry becomes the number of choices whose OR is **exactly** `mask`.

That is two transforms and one pass of powers, `O(n 2^n)` in total, for a question that looks like it needs all subsets of the items.

### Why it beats the submask loop

The submask loop computes each `F[mask]` from scratch. The transform shares partial sums between masks: the sum over "with or without the case" is built once and used by every bundle that needs it. It is the same saving as prefix sums on a line, carried into `n` dimensions.

The order of the bit passes does not matter. Any order gives the same final table, though the columns in between differ.

### Worked example: two people, all skills

Every candidate has a set of skills as a mask. You want two candidates with **no** common skill and the largest product of their wages. For 200,000 candidates and 20 skills all pairs are too many.

Replace the sum with a maximum. Let `best[mask]` be the largest wage of a candidate whose skills all lie inside `mask`. It starts with the wages at the exact masks, and the passes take `max` in place of `+`.

Then for each candidate with skills `s` the best partner lies inside the complement of `s`: `wage · best[~s]`. That is 20 million steps for the table and one look-up per candidate.

Small example with three skills: candidates `011` (wage 4), `100` (wage 3), `001` (wage 6), `110` (wage 2). After the passes `best[100] = 3`, `best[110] = 3`, `best[001] = 6`, `best[011] = 6`. For the first candidate the complement is `100`: `4 · 3 = 12`. For the third it is `110`: `6 · 3 = 18`. For `110` the complement is `001`: `2 · 6 = 12`. The best is 18. ✓

A maximum cannot be undone afterwards, unlike a sum. If a candidate may not be paired with himself, that is no problem here: he would have to have no skills at all.

### Worked example: the other direction

Often you need the sum over all **supersets**. Then the same loops run with the roles reversed: if the bit is **not** in the mask, add `F[mask | bit]`.

How many non-empty choices from the numbers `3, 5, 6` have a bitwise AND of 0? Let `c(m)` be the number of values that contain all bits of `m`.

- `c(000) = 3`, `c(001) = c(010) = c(100) = 2`, `c(011) = c(101) = c(110) = 1`, `c(111) = 0`.
- The number of non-empty choices whose AND contains `m` is `2^c(m) - 1`: that is 7, then 3 each, then 1 each, then 0.
- Inclusion–exclusion over the bits: `7 - 3·3 + 3·1 - 0 = 1`.

Only all three together have the AND 0. Check: `3 & 5 = 1`, `3 & 6 = 2`, `5 & 6 = 4`. ✓

The pattern is the same as with divisors in [[NT-05.05]]. "Divisible by `d`" becomes "contains the bits `m`". First count the loose condition, then remove what is too much.

### Order of the loops

The loop over the **bits** must be outside, the loop over the masks inside. With the loops exchanged, some submasks are counted repeatedly. Test on two bits with the values `1, 1, 1, 1`: the right answer is `1, 2, 2, 4`. With masks outside, `F[11]` would add `F[10]` and `F[01]`, which already contain `F[00]`: `1 + 2 + 2 = 5`.

### Where the picture breaks

> [!picture] Where passing one extra at a time stops helping
> The passes work for a simple kind of combination.
>
> | The picture says | What to remember |
> |---|---|
> | adding can be done bit by bit | the same holds for `max` and `min`, but those cannot be inverted |
> | all `2^n` masks exist | if only a few values occur, a sparse method may be better |
> | one array | counting **pairs** by their OR needs the transform, a product, then the inverse |
> | bits are independent | for base-3 digits the same idea works with three values per position |

### Mistakes and misconceptions

> [!watch] Loops swapped
> Start with the values 1 to 8. With `mask` outside, entry `011` adds the finished entries of `010` (4) and `001` (3) to its own 4 and gets 11. The right sum is 10: the value at `000` came in by both ways. Put the **bit** outside, so that each pass opens one new direction.

> [!watch] Adding in the wrong half
> With "if the bit is **not** in the mask, add `F[mask | bit]`", entry `011` becomes `4 + 8 = 12` instead of 10. This is the sum over all masks that **contain** `011`. The program runs without an error and answers a different question. For submasks, test that the bit is in the mask.

> [!watch] Trying to undo a maximum
> For sums you can go back: subtract the half that you added. For maxima the smaller value is lost. From "the best of masks 0 and 1 is 5" nobody can tell what mask 1 had. Keep the original array if you need it later.

> [!watch] Array smaller than 2^n
> Values up to `10^6` need `n = 20` and a table of `1,048,576`.

> [!watch] Counting an item with itself
> For pairs with `x AND y = 0`, the item pairs with itself only when `x = 0`.

> [!watch] Running the transform twice
> With the value 1 on both masks of one bit, the first run gives 1 and 2. A second run gives 1 and 3, since it adds sums of sums. This happens easily if the transform is called inside a loop over test cases without filling the array again.

> [!watch] Sums in `int`
> The last entry adds up all `2^20` values. If each is 10^9, that is 10^15. Small masks are still right, so a small test shows nothing. Use `long long` for the array, even if every input fits in `int`.

### Check yourself

**1. Predict.** `F[101]` for the example.

<details class="answer">
<summary>Four submasks</summary>

`a[000] + a[001] + a[100] + a[101] = 1 + 2 + 5 + 6 = 14`.

</details>

**2. True or false.** `F[0] = a[0]`.

<details class="answer">
<summary>Only one submask</summary>

True. The empty mask has only itself as a submask, so nothing is ever added.

</details>

**3. Find the bug.** `a[mask] += a[mask ^ bit]` for **all** masks.

<details class="answer">
<summary>What happens without the bit?</summary>

For a mask lacking the bit, `mask ^ bit` adds it, so sums flow upward and downward at once.

</details>

**4. What changes if...** you need the number of pairs `(i, j)` with `a_i AND a_j = 0`?

<details class="answer">
<summary>Use the complement</summary>

Sum `F[all ^ a_i]` over all `i`, then halve if unordered, taking care of zeros.

</details>

**5. Compute by hand.** Run the transform on `[5, 1, 2, 0]`.

<details class="answer">
<summary>Two passes</summary>

After bit 0: `[5, 6, 2, 2]`. After bit 1: `[5, 6, 7, 8]`.

</details>

**6. Explain it back.** Why is each submask counted once?

<details class="answer">
<summary>One path per submask</summary>

It enters the sum in the passes for exactly the bits where it differs from the mask, in increasing order.

</details>

### Change one thing

Ask for the sum over submasks that have **the same number of bits minus one**. Predict whether the transform helps. It does not need it: loop over the set bits and add `a[mask without that bit]`, `n` terms each.

### Variants and extensions

- **The way back.** Subtract where you added. That turns sums over subsets back into the values ([[ALG-03.07]]).
- **OR and AND convolution** multiply transforms entry by entry.
- **XOR in place of subsets.** The Walsh–Hadamard transform stores `(a + b, a − b)` per bit and handles XOR ([[ALG-03.08]]).
- **Two sets without overlap.** Keep the number of bits as a second index. Then `A ∪ B = S` with `A ∩ B = ∅` can be summed fast ([[RARE-11.01]]).

### What to practise next

- Code the superset version.
- Count items fitting inside each mask for a random list.
- Continue with set cover.

### Quick recap

- One bit per pass, bit loop outside.
- `O(n 2^n)`, in place.
- Works for sum, max, min.
- Sums can be inverted.
