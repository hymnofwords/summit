---
id: ADH-10.08
title: "Permutations and cycles"
level: L6
hard: false
prereqs: [ADH-10.07]
cues: ["permutation cycles", "minimum swaps to sort", "cycle decomposition", "n minus cycles", "transpositions"]
---

> [!story] The cloakroom
> Every coat hangs on the wrong hook. You may take two coats and exchange them. What is the smallest number of exchanges until every coat hangs on its own hook?
>
> You could always put the first coat right, then the second, and so on. That takes at most `n − 1` exchanges. But sometimes one exchange puts **two** coats right at once. How do you know in advance how often this luck occurs?

Follow the coats. On hook 1 hangs the coat of 3. On hook 3 hangs the coat of 2. On hook 2 hangs the coat of 1. You are back at the start. Every arrangement falls into such closed loops.

### The picture: loops of coats

> [!picture] Follow the owner
> Draw an arrow from each hook to the hook where its coat belongs. Exactly one arrow leaves each hook and one arrives.
>
> | In the cloakroom | In the program |
> |---|---|
> | hook `i` holds the coat of `j` | `p[i] = j` |
> | the arrow | from `i` to `p[i]` |
> | a closed loop of hooks | a **cycle** of the permutation |
> | a coat on its own hook | a cycle of length 1 |
> | everything in order | `n` cycles |

![An exchange inside a loop cuts it into two](img/swaps.svg)

### The idea in plain words

An exchange changes the number of loops by exactly one: it cuts one loop into two, or joins two loops. The goal has `n` loops, the largest possible number. So every exchange should cut. If there are `c` loops at the start, you need `n − c` exchanges.

### A tiny example by hand

The permutation 3 1 2, counted from 1:

{{trace: ADH-10/swaps.trace.md}}

There is one loop: 1 to 3 to 2 to 1. `3 − 1 = 2` exchanges are needed.

> [!pause] Predict first
> How many exchanges does 2 1 4 3 5 need?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The loops are (1 2), (3 4) and (5). So `5 − 3 = 2`.
>
> </details>

Follow the loop with your finger. Place 1 holds 3, place 3 holds 2, and place 2 holds 1, where you started. The first exchange brings the 3 home: it now stands at place 3. What is left is a shorter loop between places 1 and 2.

Each exchange can cut one loop into two, never more. The sorted order has one loop per place, which makes three. Going from one loop to three takes two cuts, and that is the count in the formula.

### The precise version

For a permutation `p` of 0 to `n − 1`, let `c` be the number of its cycles, fixed points included. The fewest swaps that sort it are `n − c`.

To list the swaps: go through the places. As long as place `i` has the wrong value `j = p[i]`, swap the places `i` and `j`. Then the value `j` is at home.

{{code: ADH-10/swaps.teach.cpp region=solve}}

The inner `while` ends when the loop through `i` is completely resolved. Each swap brings one value home for good.

### Why it works

**A swap changes the number of cycles by exactly 1.** Let the places `a` and `b` be swapped, so their outgoing arrows are exchanged.

- If both are in the same cycle, `a → x … → b → y … → a`, then after the swap `a → y … → a` and `b → x … → b`. One cycle has become two.
- If they are in different cycles, the same step read backwards joins the two.

**Not fewer.** The sorted order has `n` cycles. From `c` cycles, each swap adds at most one. So at least `n − c` swaps are needed. The number of cycles is a potential in the sense of [[GRD-03.07]].

**Not more.** If the order is not sorted, some cycle has length at least 2, and a swap inside it cuts it. The code does this in every step, because `i` and `p[i]` are in the same cycle.

**In one breath.** Each swap can create at most one new loop, and there is always a swap that does.

**Check on the tiny example.** Cycles: 1, 2, 3 after 0, 1, 2 swaps. ✓

### What it costs

`O(n)`: at most `n − 1` swaps, and each place is examined once more at the end. Counting the cycles with a `visited` array is `O(n)` too and leaves the permutation unchanged.

### Example problem E1: the coats

> **Problem.** Given a permutation, print the smallest number of swaps that sorts it, and the swaps.
>
> Limits in the local tests: `n ≤ 6`.
>
> Example: `3 1 2` gives 2 swaps; a sorted input gives 0.

**From first reading to a plan.** Any two elements may be swapped, not only neighbours. That word decides: any two means cycles, neighbours means inversions. The numbers are a permutation. If they are not, first replace each value by its place in the sorted order.

**Testing.** For all permutations up to `n = 6`, the number is compared with a breadth-first search, and the swaps are carried out.

{{code: ADH-10/swaps.contest.cpp region=snippet}}

### Which moves are allowed?

| Allowed move | Fewest moves | Reason |
|---|---|---|
| swap any two | `n − cycles` | each swap changes the number of cycles by 1 |
| swap two neighbours | number of inversions | each swap changes them by 1 |
| move one element anywhere | `n − LIS` | elements that are never moved form an increasing subsequence |
| swap with place 1 only | see below | each foreign cycle must be entered first |
| rotate any three | half of `n − cycles`, if all cycles are odd | a rotation can add two cycles |

**Swaps with place 1 only.** A cycle of length `L ≥ 2` that contains place 1 costs `L − 1`. Every other one with `L ≥ 2` costs `L + 1`: one swap joins it to place 1, and then `L` swaps resolve the joint cycle of length `L + 1`. For 1 3 2 this gives 3 swaps instead of 1.

**Rotations of three places.** A rotation is two swaps. So it never changes the parity of `n − c`. If `n − c` is odd, sorting is impossible.

**Moving one element anywhere.** For 2 3 4 1 the longest increasing subsequence is 2 3 4. So one move is enough: take the 1 out and put it in front. With swaps of any two places, the same order needs three. The allowed move changes the answer completely, so read that sentence of the statement twice.

### Parity of a permutation

Swaps and inversions belong together: `n − c` and the number of inversions are both even or both odd. The reason: each swap, of neighbours or not, changes both parities. This gives fast answers to "can this be reached?". In a sliding puzzle, for example, half of all positions can never be reached.

> [!pause] Quick check
> Is 2 3 1 even or odd? Check it in both ways.
>
> <details class="answer">
> <summary>Answer</summary>
>
> Inversions: (2, 1) and (3, 1), so 2. Cycles: one, so `3 − 1 = 2`. Even in both ways.
>
> </details>

### Applying a permutation many times

What happens if the same rearrangement is done `k` times? Within a cycle of length `L`, each element moves `k mod L` steps along. So `p^k` can be computed in `O(n)`, even for `k = 10^18`.

The rearrangement returns to the start for the first time after the **least common multiple** of all cycle lengths. With cycles of the lengths 2, 3 and 5, that is after 30 rounds. This number can become huge although `n` is small, so read whether a remainder is asked for.

A cycle of even length `L` splits in `p²` into two cycles of length `L/2`; a cycle of odd length stays one cycle. So a permutation has a "square root" exactly when its cycles of each **even** length appear an even number of times.

### Building permutations with cycles

To build a permutation with a wanted property, first choose the cycle lengths, then fill in numbers.

**No fixed point:** one single cycle, `2, 3, …, n, 1`. Impossible only for `n = 1`.

**p(p(i)) = i for all i:** only cycles of length 1 and 2.

**Exactly m swaps needed:** choose `n − m` cycles, for example one cycle of length `m + 1` and the others fixed.

**Exactly one inversion at the end, with the fewest swaps.** The goals are the sorted order with one neighbouring pair exchanged. If some cycle contains two consecutive numbers `v` and `v + 1`, leave out the swap that would separate them: `n − c − 1` swaps. Otherwise sort and do one more: `n − c + 1`.

### Where the picture breaks

> [!picture] Where the cloakroom differs
> The formula is about places and values that are all different.
>
> | The picture suggests | What is true |
> |---|---|
> | equal coats make no difference | with equal values you can choose which goes where, and finding the most cycles becomes hard |
> | all exchanges cost the same | with weights, it can pay to bring in the lightest element from another loop |
> | the loops are visible in the row | they only appear when you follow the arrows |
> | exchanging neighbours is a special case of the formula | it has another answer, the inversions |

### Mistakes and misconceptions

> [!watch] Counting the elements in the wrong place
> In 2 1 4 3 four elements are wrong, but two swaps are enough. In 2 3 4 1 also four are wrong, and three swaps are needed.

> [!watch] Dividing that number by 2
> "Each swap repairs two" is only true for cycles of length 2. For 2 3 1 it would give 1.5.

> [!watch] `if` in place of `while`
> After one swap, a new wrong value may be at place `i`. For 2 3 1: after one step it is 3 2 1, and place 1 is still wrong. With `if` the program moves on. In this order of visiting, place 1 is never repaired.

> [!watch] Mixing values from 1 with places from 0
> With `p = 1 2 3` in memory counted from 0, the program sees `p[0] = 1`, thinks the element is misplaced, and later reads beyond the array. Subtract 1 when reading.

> [!watch] Using the formula for repeated values
> For 2 2 1, the values are no permutation, and `p[i]` as an arrow has two arrows into 2. Replace equal values by different ranks. For the smallest number, the choice of the ranks matters.

> [!watch] Swapping `p[i]` and `p[p[i]]` in one line without care
> `swap(p[i], p[p[i]])` works, because both references are fixed before the exchange. Written by hand as `t = p[i]; p[i] = p[p[i]]; p[p[i]] = t;` it fails, since `p[i]` has already changed in the third step.

> [!watch] Overflow in the least common multiple
> A permutation of 381 numbers can have loops of the lengths 2, 3, 5, 7 and so on up to 53. Their least common multiple no longer fits in 64 bits. If only the remainder is wanted, you must not reduce before taking a gcd. Take the highest power of each prime, and multiply these modulo `p`.

### Check yourself

**1. Compute by hand.** The cycles and the number of swaps for 4 3 2 1 5.

<details class="answer">
<summary>Answer</summary>

The cycles are (1 4), (2 3) and (5). Three cycles in five places need `5 − 3 = 2` swaps.

</details>

**2. Predict.** What is the largest number of swaps ever needed for `n` elements?

<details class="answer">
<summary>Answer</summary>

`n − 1`, for a single cycle through all places. There is always at least one cycle.

</details>

**3. Compute by hand.** After how many rounds does 2 1 4 5 3 return to the start?

<details class="answer">
<summary>Answer</summary>

After 6 rounds. The cycle lengths are 2 and 3, and 6 is their least common multiple.

</details>

**4. True or false.** Two different shortest lists of swaps can sort the same permutation.

<details class="answer">
<summary>Answer</summary>

True. For 2 3 1 any of the three swaps can come first, since all of them cut the cycle.

</details>

**5. Find the bug.** To sort with swaps of **neighbours**, a program prints `n − cycles`.

<details class="answer">
<summary>Answer</summary>

That is the number for any two places. For 3 2 1 it gives 1, but with neighbours 3 swaps are needed.

</details>

**6. What changes if.** you want to turn the permutation `a` into `b` instead of sorting it?

<details class="answer">
<summary>Answer</summary>

Give each value the number of its place in `b`. In the new names `b` is sorted, and `a` is some permutation that has to be sorted.

</details>

**7. Explain it back.** Why can no swap create two new cycles?

<details class="answer">
<summary>Answer</summary>

A swap exchanges two arrows. Only the cycles through these two places change: one becomes two, or two become one.

</details>

### Change one thing

You may swap any two coats, but coat 1 is so heavy that it may not be moved. Coat 1 is at hook 4. Predict the smallest number of exchanges.

It is impossible. Coat 1 never leaves hook 4. If it already hangs on its own hook, nothing changes: then its loop has length 1, and the others are resolved without it.

### Quick recap

- A permutation is a set of loops. Follow the arrows from place to value.
- Any swap changes the number of loops by one, so `n − cycles` swaps are needed and enough.
- Neighbour swaps: inversions. Moving one element: `n − LIS`.
- The parity of the swaps is fixed.
- Repeating: move `k mod L` steps in each loop; it returns after the least common multiple.
