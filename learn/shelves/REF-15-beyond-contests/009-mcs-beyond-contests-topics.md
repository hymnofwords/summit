---
id: REF-15.009
title: "Mathematics for Computer Science beyond contests: networks, infinity, and what no program can do"
level: L8
book: MCS
pages: [1, 1]
---

> [!pause] Not needed for contests
> These chapters answer large questions: How does one build a telephone network? Are there more real numbers than whole ones? Is there a program that finds every bug?

> [!picture] Four rooms of a museum
> You will not need the exhibits tomorrow. You will look at things differently afterwards.
>
> | Room | Topic |
> |---|---|
> | A switchboard with cables | Communication networks |
> | A hotel with infinitely many rooms | Infinite sets |
> | A machine that shall judge itself | The halting problem |
> | A table with strange dice | Probability against intuition |

### Networks that never jam

`N` inputs shall send one packet each to `N` outputs, in any arrangement (a permutation). Small switches join the wires. Four numbers describe a network:

- **Diameter:** longest way from an input to an output: the delay.
- **Switch size:** how many wires go in and out of one switch.
- **Number of switches:** the cost.
- **Congestion:** how many packets must pass one switch in the worst case.

| Network | Diameter | Switches | Congestion |
| --- | --- | --- | --- |
| Complete binary tree | `2 log N + 2` | `2N − 1` (size 3 × 3) | `N` |
| Grid `N × N` | `2N` | `N²` | 2 |
| Butterfly | `log N + 2` | `N(log N + 1)` | about `√N` |
| Beneš | `2 log N + 1` | `2N log N` | **1** |

In the tree every packet from left to right goes through the root: jam. The grid has short queues but needs a million switches for 1,000 inputs. The **butterfly** is the picture of the FFT: at level `k`, bit `k` of the target decides whether to go straight or across.

The **Beneš network** consists of two butterflies back to back, and in it **every** arrangement runs without any two packets meeting. The proof is a small jewel. Inputs `i` and `i + N/2` share a first switch, so one must go through the upper half and the other through the lower. The same holds for the two packets that share a last switch. Draw an edge between packets that must be separated. Each packet has at most one edge of the first kind and one of the second. So all cycles alternate between the kinds and have even length: the graph can be coloured with two colours ([[GR-02.06]]). Colour 1 goes up, colour 2 goes down. Then the same argument in each half, by induction.

**Worked example, `N = 4`, targets 2, 0, 3, 1 for inputs 0, 1, 2, 3.** First kind: inputs 0–2 and 1–3 must be separated. Second kind: outputs 0–2 and 1–3 belong together. Output 0 comes from input 1, output 2 from input 0: so inputs 0–1. Output 1 comes from 3, output 3 from 2: so 2–3. The edges form the cycle 0–2–3–1–0. Colours: 0 up, 2 down, 3 up, 1 down. ✓

### How many is infinitely many?

Two sets have the same size if you can pair them off completely. For finite sets that is counting. For infinite sets it gives surprises.

- The even numbers are as many as all whole numbers: pair `n` with `2n`.
- Hilbert's hotel is full, a guest arrives: everyone moves one room on, and room 0 is free.
- The fractions can be listed too. Go through the table numerator/denominator along the diagonals.

Such sets are called **countable**. The real numbers are not. Cantor's proof: suppose someone has a list of all endless rows of 0 and 1. Take the first digit of the first row, the second of the second, and so on, and flip each. The new row differs from every row of the list, at least at the place on the diagonal. So the list was not complete.

First rows `0 1 1 …`, `1 1 0 …`, `0 0 0 …`: diagonal 0, 1, 0, flipped 1, 0, 1. It is not row 1 (differs at place 1), not row 2 (place 2), not row 3 (place 3).

More generally, a set always has more subsets than elements, even if it is infinite. So there are infinitely many sizes of infinity.

### The halting problem

Programs are texts, so there are countably many. Questions "yes or no for each number" correspond to endless rows of 0 and 1, and there are uncountably many. So for most questions **no program exists** that answers them. One of them is this:

> Given a program `P` and an input `x`: does `P(x)` ever stop?

**Proof.** Suppose there were a function `halts(P, x)` that always answers correctly. Then write:

```pseudo
function contrary(P):
    if halts(P, P): run for ever
    else: stop
```

What does `contrary(contrary)` do? If it stops, `halts` said "yes", and it runs for ever. If it runs for ever, `halts` said "no", and it stops. Both contradict themselves. So `halts` does not exist. It is Cantor's diagonal again: `contrary` differs from each program `P` at the input `P`.

**What follows?** No tool finds **all** endless loops, no compiler finds all unreachable code, no program decides whether two programs always do the same. Tools can still be useful: they are allowed to answer "I do not know".

**What does not follow:** that you cannot show for one given program that it stops. You do so with a quantity that falls with every step ([[ADH-08.01]]). For the Collatz loop (`n/2` or `3n + 1`) nobody has managed it yet.

### Dice without a best one

Three dice, each with three numbers, each number twice: A = 2, 6, 7; B = 1, 5, 9; C = 3, 4, 8.

A beats B in 5 of 9 cases: 2 beats 1; 6 beats 1 and 5; 7 beats 1 and 5. B beats C in 5 of 9: 5 beats 3 and 4; 9 beats all three. And C beats A in 5 of 9: 3 and 4 beat 2; 8 beats all three. So for **every** die there is a better one. Whoever chooses second has the advantage. "Beats more often" is not an order. For a contest this is a warning: before you sort by "A beats B", check that this really is transitive ([[LNG-15.04]]).

### What is money next year worth?

At 8 percent interest, 1 today is as much as 1.08 in a year. So a payment in `k` years is worth `1/1.08ᵏ` today. You win 50,000 a year for 20 years, the first payment today. Worth today, by the geometric series ([[MTH-03.01]]):

`50,000 · (1 − x²⁰)/(1 − x)` with `x = 1/1.08`, which is 530,180. The advertisement said "one million". Even if it were paid **for ever**, it would be worth only `50,000 · 1.08/0.08 = 675,000`.

### Asking a few and knowing about all

How many people must one ask to find out how many percent of a country are for something? The surprise: the size of the country does not matter. Ask `n` random people. The share in your sample has a standard deviation of at most `1/(2√n)`. By Chebyshev's bound ([[PRB-02.06]]), `n ≥ 1/(4·ε²·δ)` is enough for an error below `ε` with probability at least `1 − δ`.

For 4 percent error and 95 percent certainty: `1/(4 · 0.0016 · 0.05) = 3,125`. That holds for a town and for the whole world. With finer bounds about 600 to 1,000 are enough. What spoils polls in practice is not the number, but the words "random people".

**How to read the result.** "With 95 percent certainty the share lies between 49 and 57" speaks about the **method**: in 95 of 100 such polls the range contains the truth. The truth itself does not jump about.

**1. Understanding.** Why can the fractions be listed but not the real numbers?

<details class="answer">
<summary>Answer</summary>

A fraction is described by two whole numbers, and pairs can be walked along diagonals. A real number needs endlessly many digits. The diagonal trick builds a missing one for each list.

</details>

**2. Transfer.** Someone sells a program that finds out for every contest solution whether it runs in an endless loop. What do you think?

<details class="answer">
<summary>Answer</summary>

For all programs and inputs that is impossible. With a **time limit** it is easy: run it and stop after two seconds. That is what judges do. The answer is then "too slow", not "endless".

</details>

> [!watch] "Impossible in general" is not "impossible for me"
> The halting problem does not excuse an unproved loop. Your programs are small, and for them you can give a reason why they stop.
