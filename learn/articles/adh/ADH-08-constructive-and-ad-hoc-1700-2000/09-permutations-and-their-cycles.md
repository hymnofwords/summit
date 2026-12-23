---
id: ADH-08.09
title: "Permutations and their cycles"
level: L5
hard: false
prereqs: [ADH-08.08]
cues: ["apply a shuffle k times", "find q with q applied twice equal to p", "cycle lengths decide", "very large number of repetitions"]
---

> [!story] The shuffle pressed twice
> A card machine rearranges seven cards in a fixed way each time its button is pressed. You are shown the effect of **two** presses. Find a single-press rearrangement that would produce it, or prove there is none.
>
> Seven cards allow 5,040 rearrangements, so you could try them all. With 200,000 cards you cannot.

Draw an arrow from each position `i` to `p(i)`. The arrows fall into separate circles, the **cycles**. [[ADH-06.05]] used them to count swaps. Here they tell you what happens when a rearrangement is repeated.

### The picture

> [!picture] Children passing balls in rings
> Children stand in rings, each throwing to the next. After one beat every ball moves one child on. After two beats it moves two children on.
>
> | In the playground | In the permutation |
> |---|---|
> | a child | a position |
> | who they throw to | p(i) |
> | a ring of children | a cycle |
> | beats | repeated applications |
> | a ring of length L | after L beats every ball is home |
>
> **Where the picture breaks:** children stay put and balls move. In code, decide once whether `p[i]` means "goes to" or "comes from", and keep that meaning.

### The idea in plain words

Repeating never mixes rings. Inside a ring of length `L`, pressing `k` times moves everything `k` places round. So only `k mod L` matters. With `k = 2`, an odd ring stays one ring, but an even ring splits into two rings of half the length.

### A tiny example by hand

The double effect is `p = 2 3 1 5 4 7 6`: one ring of 3 and two rings of 2.

{{trace: ADH-08/09.trace.md}}

The two rings of 2 came from **one** ring of 4 in `q`. The ring of 3 came from a ring of 3.

![A ring of four numbers. Jumping two places at a time gives two rings of two.](img/09.svg)

*Squaring a ring of 4 tears it into two rings of 2.*

### The precise version

$p^k$ means: apply $p$ $k$ times. In a cycle listed as $v_0, v_1, \dots, v_{L-1}$, with $v_{t+1} = p(v_t)$,

$$p^k(v_t) = v_{(t+k) \bmod L}$$

In words: step `k` places round the ring.

**Theorem.** $p$ has a square root $q$ exactly when, for every even length, the number of cycles of that length is even.

### Why it works

> [!why] What squaring can produce
> A ring of `q` of odd length `L` becomes one ring of `p` of length `L`. A ring of even length `2h` becomes two rings of length `h`. So rings of even length in `p` can only come from the second kind, in pairs.

> [!why] Building the root
> **Odd ring** of length `L`: let `q` step `(L + 1)/2` places. Two such steps move `L + 1`, which is one place. That is `p`.
>
> **Two even rings** `u_0 …` and `w_0 …` of length `L`: let `q` visit them in turns, `u_0 → w_0 → u_1 → w_1 → …`. Two steps of `q` take `u_t` to `u_{t+1}` and `w_t` to `w_{t+1}`. That is `p` on both.

Both directions together give the test. Notice how much it resembles lesson .08: describe all squares, then build one.

### The proof, walked through the example

The ring of three in `p` is `1 → 2 → 3`. Its length is odd, so `q` steps `(3 + 1)/2 = 2` places: `1 → 3`, `3 → 2`, `2 → 1`. Two steps of `q` move four places, and four places round a ring of three is one place. That is `p`.

The two rings of two are `4 5` and `6 7`. Taking turns gives `4 → 6 → 5 → 7 → 4`. Two steps from 4 reach 5, which is `p(4)`. Two steps from 6 reach 7, which is `p(6)`. The same holds from 5 and 7.

The table in the trace shows the third row, `q(q(i))`, equal to the first row of `p`. That comparison **is** the verifier. Note that it also checks `q` only if you confirm `q` uses every value once. A function that sends two positions to the same place is not a rearrangement, even if pressing it twice happens to look right on some positions.

### What it costs

Finding the cycles is $O(n)$, and so is building the root.

### The code

{{code: ADH-08/root.hpp region=cycles}}

{{code: ADH-08/root.hpp region=solve}}

`waiting[len]` holds one unpaired even ring of each length. A second one of the same length pairs with it at once.

### Example problem E1: a quintillion presses

> **Problem.** Given `p` and `k ≤ 10^18`, print the arrangement after `k` presses.

**Natural attempt.** Apply `p` `k` times. That is $10^{18} \times n$ steps.

**Use the rings.** Each position moves `k mod L` places round its own ring.

{{code: ADH-08/power.hpp region=solve}}

This costs $O(n)$, whatever `k` is. Another route squares `p` repeatedly, as in [[GR-07]], in $O(n \log k)$. The ring method is faster and clearer.

For five cards in one ring, `10^18 mod 5` is 0, so after 10^18 presses every card is home.

### When does everything return?

All cards are home after `k` presses exactly when every ring length divides `k`. The first such `k` is the **least common multiple** of the lengths. It grows very fast: rings of lengths 2, 3, 5, 7, 11 and 13 already give 30,030. For large `n` it overflows 64 bits, and statements then ask for it modulo a prime. Then you take the highest power of each prime over all lengths. Never take the remainder before finding those powers.

### Other ring facts to carry

- Swapping two items in one ring splits it. Across two rings, it merges them.
- So turning `p` into one single ring takes `c − 1` swaps, where `c` is the number of rings.
- The parity of `p` is the parity of `n − c`, the switch used in [[ADH-08.05]].

### Example problem E2: what does a power do to a ring?

> **Problem.** A ring has length `L`. After replacing `p` by `p^k`, how many rings come from it, and how long are they?

**Try numbers.** A ring of 6 under `k = 2` gives two rings of 3. Under `k = 3` it gives three rings of 2. Under `k = 5` it stays one ring of 6.

**Explain.** Start at position 0 and step `k` places each time, modulo `L`. You return when `t × k` is a multiple of `L`. The smallest such `t` is `L / g`, where `g = gcd(L, k)`. Every ring has that length, so there are `g` of them. A check over all `L, k ≤ 12` agrees.

This one rule answers many questions.

- **One ring stays one ring** exactly when `gcd(L, k) = 1`.
- **Square roots** come from `k = 2`: odd `L` gives one ring, even `L` gives two halves.
- **Cube roots:** a ring of `q` with length divisible by 3 falls into three rings of a third the size. So rings of `p` whose length is divisible by 3 must come in groups of three. A ring whose length is not divisible by 3 can be its own cube.

For a general `k`, rings of length `len` in `p` must be gathered in groups of size `g`, where `g` satisfies `gcd(len × g, k) = g`. Work out the `k = 2` case from that sentence to see that it matches the theorem above.

### Building the root for one pair, on paper

Take `p = (1 2)(3 4)`, written `2 1 4 3`. Line up the rings, `1 2` and `3 4`. Take turns: `1 → 3 → 2 → 4 → 1`. So `q = 3 4 2 1`. Press `q` twice from 1: first to 3, then to 2. That is `p(1)`. Starting the second ring at 4 instead gives `4 3 1 2`, the other root. In general a pair of rings of length `L` can be joined in `L` ways.

### Worked example: a hundred drawers

A hundred people have numbers 1 to 100. In a room there are a hundred drawers with the numbers in random order. Each may open 50 drawers, alone and without telling the others anything. All win only if **everyone** finds their own number. If each opens at random, the chance is `(1/2)^100`.

Use the rings. Each person opens the drawer with their own number, then the drawer whose number they find there, and so on. They are walking along the ring that contains their number. They find it within 50 steps exactly if that ring has length at most 50. So all win together if there is **no ring longer than 50**.

How likely is a ring of length `k` for `k > 50`? There can be at most one, and the chance is `1/k`. So they win with chance `1 − (1/51 + 1/52 + … + 1/100)`, about 0.31.

Check it with 4 people and 2 drawers each: `1 − 1/3 − 1/4 = 5/12`. Counting gives 1 identity, 6 single swaps and 3 double swaps, and 10 of 24 is `5/12`. ✓

Each person alone still succeeds only half the time. But now they succeed and fail **together**.

### Where the picture breaks

The rings describe **one** fixed rearrangement repeated. If the machine alternates between two different buttons, the combined effect has its own rings. Find that combination first.

### Mistakes and misconceptions

> [!watch] Pairing rings of different even lengths
> A ring of 2 and a ring of 4 give no root, although each is even.

> [!watch] Rejecting every ring of even length
> `2 1 4 3` has two rings of length 2, and still a root exists: `3 4 2 1`. Pressing it twice gives `2 1 4 3`. A ring of 4 splits into two rings of 2. So even rings are fine if each length occurs an **even number of times**.

> [!watch] Stepping L/2 on an odd ring
> On a ring of 3, stepping `3 / 2 = 1` gives `q = p`, and `q` twice is not `p`.

> [!watch] Using the odd rule on an even ring
> On a ring of 2, the formula gives `q` with `q(q(i)) = i`, not `p`.

> [!watch] Joining two rings without the shift
> From the rings `u` and `w` you build one with `u_t` to `w_t` and `w_t` to `u_{t+1}`. If you send `w_t` back to `u_t`, two presses bring every card home, and the double effect is "nothing". Test your root: apply it twice and compare.

> [!watch] Pressing the button one by one
> For `k = 10^18` no loop ends. But in a ring of length 3 everything is home again after 3 presses. Only `k mod 3` matters there. Compute the remainder for each ring on its own.

> [!watch] Reading `k` into an `int`
> 10^18 does not fit. The input fails or is cut, and the remainder modulo the ring length belongs to another number. Keep `k` in `long long`, and convert only after `k % L`.

### Check yourself

**1. Does** a single ring of 6 have a square root?

<details class="answer">
<summary>Count even rings</summary>

No. Squaring tears an even ring into two equal halves, so even rings of one length must come in pairs. Here there is only one.

</details>

**2. What does** a ring of 6 become when squared?

<details class="answer">
<summary>Jump two places</summary>

Two rings of 3. Jumping two places at a time visits only every second card.

</details>

**3. After** 7 presses, where is `v_0` in a ring of 3?

<details class="answer">
<summary>Reduce 7</summary>

At `v_1`: 7 presses are two full rounds and one more step.

</details>

**4. Is** the square root unique?

<details class="answer">
<summary>Think of two fixed points</summary>

No. Two fixed points come from the identity, but also from a swap of the two, because swapping twice changes nothing.

</details>

**5. When do** all cards first return for rings of 4 and 6?

<details class="answer">
<summary>Least common multiple</summary>

After 12 presses. The ring of 4 returns at multiples of 4, the other at multiples of 6, and 12 is the first common one.

</details>

**6. Explain** why a parity argument also shows that an odd rearrangement has no root.

<details class="answer">
<summary>Square the parity</summary>

The parity of q twice is even. So an odd p is never a square. The converse fails: two rings of 2 and 4 are even, yet have no root.

</details>

### Change one thing

Ask for a **cube** root. Which ring lengths now cause trouble, and into how many pieces does cubing split them? Work out lengths 3 and 6 first.

**Book shelf.** [[book:PAPS:289|Sannemo, section 15.6]] uses cycle decomposition with parity. [[PRB-02.05]] counts cycles of random permutations.

> [!pause] The end of the article
> Invariants, induction, walks, bits, parity, certificates, colourings, descriptions and rings. In each one you said what **must** be true, then built something that meets it.
