---
id: GAM-02.05
title: "Computing Grundy values and spotting patterns"
level: L5
hard: false
prereqs: [GAM-02.04]
cues: ["computing Grundy values and spotting patterns"]
---

> [!story]
> A game statement allows removing certain sizes of stones, but the initial pile can contain up to 10^18 stones. Computing Grundy values up to that bound is impossible. You can generate a short table for smaller sizes, discover a candidate pattern, and then prove it from the legal moves. The proof is what separates a correct fast solution from a pattern that happens to fit the first few tests.

### The picture

> [!picture]
> Imagine a machine printing labels on successive boxes. Each new label depends on several labels at known earlier offsets. If the machine ever encounters the same complete recent history, the future labels repeat because its rule is deterministic. A visible repeated fragment suggests a pattern; the relevant history proves it.
>
> | In the situation | In the method |
> |---|---|
> | Printed label | Grundy number |
> | Previous labels used by the rule | Reachable smaller states |
> | Recent history window | Last maxMove Grundy values |
> | Repeating complete history | Periodic continuation |

![A finite subtraction game produces repeating windows, while a structured move set yields a closed-form Grundy function.](img/05.svg)

### The idea in plain words

First solve the game on small inputs with a correct Grundy recurrence. Write down the actual nimbers, rather than only the winning and losing states. A losing pattern may be sufficient for a game played alone but inadequate when that game is combined with independent components.

Next search the computed sequence for a proposed rule. It might be periodic, based on parity, based on powers of two, or determined by another invariant. The rule is only a conjecture at this stage.

Finally prove the conjecture by checking the mex property. At each state, every nonnegative integer smaller than the proposed value must occur in one legal option, and the proposed value itself must not occur. If the recurrence uses only earlier states and these conditions hold inductively, the formula is correct.

For certain subtraction games the recurrence has a finite history window, which guarantees eventual periodicity. For special structured games we can derive a closed formula much faster than enumerating a period.

### A tiny example by hand

Use a heap game where a legal move removes one, three or eight stones. The Grundy recurrence is g[s]=mex of reachable g[s-1], g[s-3] and g[s-8], omitting moves that are not legal for size s.

| Size | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| g | 0 | 1 | 0 | 1 | 0 | 1 | 0 | 1 | 2 | 3 | 2 |

For size eight, the legal options have values g[7]=1, g[5]=1 and g[0]=0. Their mex is two. For size nine the values are g[8]=2, g[6]=0 and g[1]=1, giving three. For size ten they are g[9]=3, g[7]=1 and g[2]=0, giving two.

Continue the calculation through size twenty-one.

| Size | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 | 21 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| g | 0 | 1 | 0 | 1 | 0 | 1 | 0 | 1 | 2 | 3 | 2 |

The two displayed blocks agree, suggesting period eleven. In particular losing states are the heap sizes whose residues modulo eleven are 0,2,4,6. The full nimber table also records the positive values needed for independent game sums.

> [!pause] If a table repeats for twenty consecutive sizes, does that alone prove it repeats forever?

Not by itself. We need to use the recurrence to show that the information determining future entries also repeats. For this fixed removal game, the required history window has length eight.

### The precise periodicity argument

Let M be a finite nonempty set of positive allowed removal sizes. Let L=max(M) and d=|M|. Each Grundy value satisfies 0<=g[s]<=d because there are at most d legal moves.

For every s>=L, all removals are legal and the recurrence depends only on a subset of the previous L Grundy values. Consider the ordered window of the last L values. There are at most (d+1)^L possible such windows because each entry lies between zero and d.

The next Grundy value is a deterministic function of that window. Once the same complete ordered window appears at two points after the full recurrence has started, the next values are equal. Removing the oldest entries and appending the equal new values creates equal next windows.

Induction shows every subsequent value repeats with the distance between the two matching windows. By the pigeonhole principle, some window eventually repeats. Therefore every fixed finite subtraction game has an eventually periodic Grundy sequence.

This argument may not give a usable bound on the period, since (d+1)^L can be enormous. It also allows a nonperiodic prefix before repetition starts.

For our particular game M={1,3,8}, to prove period eleven starting at zero, check g[s+11]=g[s] for s=0 through 7 using the explicitly computed table. Suppose equality is known for every smaller nonnegative index than s, where s>=8. All three moves are legal at both s and s+11. Their successor values match pairwise by induction, because s-1,s-3,s-8 are smaller than s. The mex values match as well. This proves g[s+11]=g[s] for every s.

We can therefore answer even s=10^18 by calculating its residue modulo eleven and looking up the small proven table. No conjectural extension is needed.

### A closed-form example

In another game, a player must remove at least half of the stones from the chosen pile, rounding the removal count up. Thus a pile of size n>0 can move to any remaining size r between zero and floor(n/2).

Generate the first values.

| n | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| g[n] | 0 | 1 | 2 | 2 | 3 | 3 | 3 | 3 | 4 | 4 | 4 | 4 | 4 |

The pattern is the binary length of n: g[0]=0, and for positive n, g[n]=1+floor(log2 n). Equivalently, g[n] is the unique positive integer b satisfying 2^(b-1)<=n < 2^b.

### Why the binary-length formula works

Use induction on n. At n=0, the set of successors is empty and the mex is zero.

Suppose n>0 has binary length b. When b=1, n=1. The only possible successor is zero, whose Grundy number is zero, so the mex is one.

For b>=2, the largest remaining size is floor(n/2), which lies between 2^(b-2) and 2^(b-1)-1. Its binary length is b-1. By the induction hypothesis, every available remaining size r has g[r] equal to its binary length, at most b-1.

Moreover the range of available remaining sizes includes zero and, for every j from one through b-1, the number 2^(j-1). Those sizes have binary lengths zero, one, ..., b-1 respectively. So all Grundy values zero through b-1 occur among successors.

Value b does not occur, since no allowed remaining size has that binary length. The mex is therefore b. This proves the formula for every positive n.

The implementation counts bit length by repeatedly shifting the unsigned input right until it becomes zero. This avoids floating-point rounding near exact powers of two.

### What it costs

A bottom-up table for a finite subtraction move set M up to size N costs O(N|M|) time and O(N+|M|) memory. At each position, the mex helper examines at most |M| successor values.

For the at-least-half game, a direct implementation loops over up to floor(n/2)+1 successors per size. The total to size N is O(N^2), which is unsuitable for huge N. The proved bit-length formula instead computes the individual Grundy number in O(log n) shifts and O(1) additional memory.

For a proved periodic table of period p starting at index a, queries at n>=a can map to index a+(n-a)%p. Store the prefix and one period. Once the proof is established, a query takes constant time. The preprocessing required to discover or verify the period is separate from the query bound.

Unsigned 64-bit integers can represent n up to 10^18. Counting their binary length requires at most sixty shifts for this range. For a sum of independent at-least-half piles, xor these small integer nimbers.

### C++20 code

{{code: GAM-02/grundy.hpp region=subtraction}}

This function is useful for generating candidate sequences and independent small checks. It fills g in ascending order of stone count. Do not use it directly at an input size of 10^18; the state count is too large.

{{code: GAM-02/grundy.hpp region=half}}

The second helper implements the proved bit-length formula. Start with answer zero. Repeatedly increment it and shift n right by one until n is zero. The count is exactly the number of binary digits in the original positive n, or zero for n=0.

### Example problem E1

A Nim-like game has several independent heaps. The player selects one heap and removes at least half its stones, rounded up. Each initial heap may contain as many as 10^18 stones. Determine the winner.

Calculate the bit length of every pile using half_grundy and xor all returned values. A heap of size five has Grundy number three, a heap of size seven also has three, and a heap of size two has two. Their xor is 3 XOR 3 XOR 2=2, so the first player wins.

To find a winning move, choose a component whose target nimber is smaller than its current value. The size-two heap has Grundy two, so its target is zero. Remove both stones. The remaining two nimbers equal three and three, whose xor is zero.

If a target is a positive number t smaller than the current binary length b, choose to leave exactly 2^(t-1) stones. This size has binary length t and is at most floor(n/2), as the induction proof established. Therefore it is a legal option and achieves the required target. For target zero, remove the entire pile.

Boundary tests around powers of two are especially useful. For sizes seven and eight, the formula gives three and four respectively. Size fifteen has four, while sixteen has five. A floating-point logarithm could misclassify a very large number close to a power of two due to rounding. Counting bits gives the exact result.

### What pattern testing can and cannot establish

Consider the period-eleven subtraction example. If you compute just the first eight terms, the sequence looks alternating: 0,1,0,1,0,1,0,1. Guessing parity from these terms fails at size eight, where the legal removal of eight introduces the value zero as a new option and changes mex.

The larger table exposes this exception. The proof must consider when all allowed moves first become available. For a move set with maximum removal L, small heaps have fewer options than the full-size recurrence.

The finite-window argument applies to fixed finite subtraction sets. If allowed moves depend on n, or can include unbounded powers, the same window bound may no longer hold. For split games there's no fixed subtraction window either, since a split may depend on a pair of earlier values separated by a growing distance. Do not extrapolate a periodicity claim from another game type.



### Where the picture breaks

The printing-machine picture assumes a fixed recurrence depending on a bounded number of earlier states. If legal moves have unbounded offsets or depend on an expanding configuration, a repeating short window need not determine the future.

### Mistakes and misconceptions

> [!watch] Proving a losing-position pattern and using it as full nimbers
> You may take 1, 3 or 8. The heaps 1 and 9 are both won, and if "won" counts as 1, together they give `1 XOR 1 = 0`, lost. The real values are 1 and 3, and `1 XOR 3 = 2` is won. A list of the lost heaps is enough only for a **single** heap. For sums, compute the full values.

> [!watch] Assuming an initial repeated fragment proves the period
> The move set {1,3,8} looks alternating until size eight. Verify the entire required recurrence window.

> [!watch] Applying full move set below its maximum
> For the heap 5 and the moves 1, 3 and 8, the program asks for `g[5 - 8]`, that is `g[-3]`. It reads a foreign number and may mark a value that does not occur. Eight stones cannot be taken from five. Test `s >= move` for each move.

> [!watch] Using ceil(log2(n)) for the half-removal formula
> For size eight that gives three, but binary length is four. Use floor(log2(n))+1 for positive n.

> [!watch] Taking the logarithm of 0
> `log2(0)` is minus infinity, and converting it to a whole number gives garbage. The empty heap has no move, so its number is 0. Return that before you use the formula. For the rest, count binary digits instead of using floating point.

> [!watch] A table up to 10^18
> Neither memory nor time allows it. The table is only for **finding** the rule, up to a few thousand. Then prove the period or the formula, and answer large sizes with `n mod period` after the irregular start.

> [!watch] Assuming every impartial game has a bounded-window period
> In normal Nim, `g(n) = n`: 0, 1, 2, 3 and so on, and nothing ever repeats. The proof of the period needs a **fixed** finite list of removals. Then only finitely many windows are possible. If moves depend on the size of the heap or split it, compute the table and trust no pattern without a proof.

### Check yourself

What is the maximum possible Grundy number with d fixed removal choices?

<details class="answer">
<summary>Mex bound.</summary>

At most `d`, since `d` successors can block only the numbers 0 to `d - 1`.

</details>

What window length determines the eventual sequence for a fixed subtraction set?

<details class="answer">
<summary>Look at the largest offset.</summary>

The largest removal `L`. If `L` consecutive values repeat, everything after them repeats too.

</details>

When can the recurrence use every removal choice?

<details class="answer">
<summary>Check the pile size.</summary>

From size `L` on, the largest removal. Below it, some removals are larger than the heap and must be left out.

</details>

What is g(8) for at-least-half removal?

<details class="answer">
<summary>Count binary digits.</summary>

Four: `floor(log2(8)) + 1`, the number of binary digits of 8.

</details>

What is g(0) for that game?

<details class="answer">
<summary>The heap is terminal.</summary>

Zero. The empty heap has no move.

</details>

Why does checking one repeated history window prove subsequent repetition?

<details class="answer">
<summary>The recurrence is deterministic.</summary>

The next value depends only on the window. Equal windows give equal next values, so the next windows are equal too, and so on.

</details>

### Change one thing

Replace the subtraction set {1,3,8} with every removal from 1 through 3. The proposed pattern becomes g[n]=n mod 4. For residues one, two and three, legal moves reach every smaller residue; none reaches the same residue. For residue zero, the previous three sizes have residues one, two and three. This proves the pattern by mex induction.

### Variants and extensions

For a finite subtraction game, use a detected repeating window to reduce huge queries after proving the recurrence is periodic from that point. For a game whose moves reduce to all sizes in a structured interval, derive the mex from the Grundy values available in that interval. In both cases, use small dynamic tables as independent checks.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GAM-02/05.trace.md}}

### Quick recap

Generate reliable small Grundy tables, propose a pattern, then prove the mex condition. A finite fixed subtraction set admits eventual periodicity via repeated complete windows. At-least-half removal has the exact binary-length formula.
