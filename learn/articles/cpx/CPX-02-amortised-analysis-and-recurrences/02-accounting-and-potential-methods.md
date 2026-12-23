---
id: CPX-02.02
title: "Accounting and potential methods"
level: L4
hard: false
prereqs: [CPX-02.01]
cues: ["accounting method", "potential method", "banker's method", "stored credit", "potential function", "queue from two stacks", "amortised cost proof"]
---

> [!story] The bus queue
> A depot builds a first-in first-out line out of two stacks of chairs, because chairs can only be taken from the top. New arrivals go on the left stack. Departures come from the right one. When the right stack runs out, someone moves the whole left stack across, one chair at a time.
>
> That move can be long. Yet over a day, no chair is moved across more than once. Give each arriving passenger two spare tokens, and the move pays for itself.

The aggregate method adds everything up at once. Sometimes the total is hard to see, while a local rule is easy: **charge cheap operations a little extra, and spend the savings on the expensive ones**. That is the accounting method. The potential method writes the same savings as a single number computed from the current state.

### The picture: tokens on the chairs

> [!picture] Pay early, spend later
> Every passenger pays three tokens on arrival: one for being placed on the left stack and two kept on their chair. When the chairs are moved across, each chair pays for its own lift and placement with its two tokens. Departures cost one token, paid on leaving.
>
> | At the depot | In the analysis |
> |---|---|
> | a token | one unit of work |
> | tokens paid on arrival | amortised cost of `add` |
> | tokens left on a chair | stored credit |
> | moving a chair | spending its credit |
> | a balance that never goes negative | total real cost at most total charged |

![Elements in the in stack each carry two coins; pouring them into the out stack spends the coins.](img/coins.svg)

### The idea in plain words

**Choose a fixed price per operation, and prove the bank never runs dry.** If the money in the bank is never negative, the total real cost cannot exceed the total price. The price is then an upper bound on the amortised cost.

The potential method does the same, but instead of putting coins on items, it defines the bank balance as a formula of the current state, such as "twice the size of the in stack".

### A tiny example by hand

> [!pause] Before the table: predict
> Four elements pass through the two-stack queue. How many moves from `in` to `out` happen in total?

{{trace: CPX-02/queue2.trace.md}}

Each element is moved once. The third element waits in `out` while the fourth is added to `in`, and the order is still correct.

### The precise version

**Accounting method.** Give operation `i` an amortised charge `a_i`. Let `c_i` be its real cost. If for every prefix of the sequence `sum a_i >= sum c_i`, then the total real cost is at most `sum a_i`.

**Potential method.** Choose a function `P` of the state with `P(start) = 0` and `P(state) >= 0` always. Define the amortised cost of an operation as `c + P(after) - P(before)`. Summed over the sequence, the potentials telescope:

`sum of amortised = sum of real + P(end) - P(start) >= sum of real`.

For the two-stack queue take `P = 2 * size(in)`.

| operation | real cost | change in P | amortised |
|:---|:---:|:---:|:---:|
| add | 1 | +2 | 3 |
| remove, `out` not empty | 1 | 0 | 1 |
| remove, pouring `k` | `2k + 1` | `-2k` | 1 |

{{code: CPX-02/queue2.teach.cpp region=solve}}

Rules to remember:

1. **The balance must never be negative,** for every possible sequence.
2. **Start the potential at zero.** Otherwise add the initial potential to the bound.
3. **The potential is a proof device.** The program never stores it.
4. **A good potential is large just before an expensive step** and falls during it.

### Why it works

**In one breath.** Savings that were never overdrawn mean the customers paid at least what was spent.

**Proof of the potential bound.** Write the amortised costs and add them. The terms `P_1 - P_0`, `P_2 - P_1`, and so on cancel in pairs, leaving `P_end - P_start`. Since this difference is not negative, the real total is at most the amortised total.

**Why the queue order is right.** `out` holds the oldest elements with the oldest on top. `in` holds the newer ones. Pouring happens only when `out` is empty, so newer elements are never placed above older ones.

**Check on the tiny example.** Four adds are charged 12 and four removes 4, total 16. The real work is 4 adds, 4 moves (each a pop and a push, 8 units) and 4 removes: 16. The balance ends at zero. ✓

### What it costs

The queue does `O(1)` amortised work per operation. A single remove can cost `O(n)`. Memory is the elements themselves.

### Example problem E1: the depot

> **Problem.** Process `q` operations on a queue built from two stacks: `1 x` adds `x`, `2` removes the oldest and prints it, or `-1`. At the end print how many elements were carried across.
>
> Limits: `1 ≤ q ≤ 2 x 10^5`.
>
> Example: add 5, remove, remove prints `5`, `-1`, then `1`.

**Plan.** Pour only when `out` is empty.

**Testing.** The program was compared with one built on a real double-ended queue that counts the elements it would have had to carry.

**Contest version.**

{{code: CPX-02/queue2.contest.cpp region=snippet}}

### The same method on the binary counter

Charge two tokens to set a bit to one: one pays for the flip, one stays on the bit. When the bit is later reset, its own token pays. Every increment sets exactly one bit, so each costs two tokens amortised. In potential terms, `P = number of ones`. An increment that resets `t` bits costs `t + 1` and changes `P` by `1 - t`, so the amortised cost is `t + 1 + 1 - t = 2`.

That also explains the exact total `2n - ones(n)` from the last section: the tokens still in the bank are exactly the ones left standing.

### Choosing a potential

A potential is usually a count of "work waiting to happen".

| structure | good potential | why |
|:---|:---|:---|
| stack with `popMany` | number of items | each item will be popped once |
| binary counter | number of ones | each one will be reset once |
| two-stack queue | twice the size of `in` | each will be popped and pushed |
| monotonic stack | stack size | each entry is removed at most once |
| doubling array | `2 * size - capacity` | next section |

If your first choice goes negative, shift or double it. If an operation's amortised cost is still large, the potential does not rise enough before the expensive step.

### Where the picture breaks

> [!picture] Where tokens stop helping
> Tokens must sit on something that will still be there.
>
> | The picture says | What to remember |
> |---|---|
> | each chair is moved once | if elements can return to `in`, two tokens are not enough |
> | charges are chosen freely | they must cover every sequence, including hostile ones |
> | the bank is real | no memory or time is spent on it |
> | it proves an upper bound | a smaller charge might also work; it is not automatically tight |

### Mistakes and misconceptions

> [!watch] Pouring on every remove
> If the code moves `in` to `out` even when `out` has items, the newest elements end on top and come out first. The queue turns into a mixture.

> [!watch] A potential that can go negative
> Take `P = size(out) - size(in)`. After two adds it is −2. The proof says "real cost = charges minus the rise of P", and a negative P hides real cost: the total could be larger than the charges. Choose a P that is never below its starting value, such as `2 · size(in)`.

> [!watch] Forgetting the start
> The queue begins with 1000 elements in `in`. The first remove moves all of them, and no charge has paid for that. The sum of the charges is then smaller than the real cost, by up to `P(start)`. Add this amount once to the bound, or begin with an empty structure.

> [!watch] Charging too little
> An element is pushed onto `in`, later popped there, and pushed onto `out`: three moves. If `add` pays only two tokens, one is left after the first push, but two moves are still to come. When a large pour comes, the account is empty. Follow one element through its whole life, and charge for every move.

> [!watch] Mixing amortised and worst case
> "`remove` is `O(1)`" is wrong for a single call. After 100,000 adds, the next remove moves all 100,000 elements. Only the total over all calls is small. This matters if every single call must be fast, for example in a game that draws 60 pictures a second. Always write the word "amortised".

> [!watch] Proving only one sequence
> "Add, remove, add, remove" never moves more than one element at a time. From this you conclude that everything is cheap. But 1000 adds and then one remove cost 1000 moves in one call. The proof must cover **every** sequence. A potential or tokens do that, an example does not.

> [!watch] A price that grows with `n`
> If every add pays `n` coins, the bank is never empty, and the proof is correct. But it only says "at most `n²` in total", which you knew before. Look for the **smallest** price that still works: here a constant, because each element is moved once.

### Check yourself

**1. Predict.** After three adds and no removes, what is `P` for the queue?

<details class="answer">
<summary>Twice the size of in</summary>

`6`: three elements wait in the in stack, and each counts twice.

</details>

**2. True or false.** The potential method and the accounting method can prove different bounds for the same structure.

<details class="answer">
<summary>They record the same savings</summary>

They are two ways of writing one argument. With matching choices they give the same numbers; poor choices in either give weak bounds.

</details>

**3. Find the bug.** `if (in.size() > out.size()) pour();`

<details class="answer">
<summary>What is already in out?</summary>

Pouring onto a non-empty `out` puts newer elements above older ones.

</details>

**4. What changes if...** we also want `peek`?

<details class="answer">
<summary>Same pour rule</summary>

`peek` pours if `out` is empty, then reads the top. Its amortised cost is `O(1)`, since the pour spends stored tokens.

</details>

**5. Compute by hand.** Total real units for add, add, add, remove.

<details class="answer">
<summary>Pop and push count separately</summary>

3 adds, then 3 moves costing 6, then 1 pop: `3 + 6 + 1 = 10`.

</details>

**6. Explain it back.** Why does the balance never go negative?

<details class="answer">
<summary>Who pays for a pour?</summary>

Each element in `in` brought two tokens, which is exactly what its move costs.

</details>

### Worked example: a queue that also reports its minimum

Keep, beside every stack entry, the smallest value from the bottom of that stack up to the entry. Then each stack reports its minimum from its top. The queue's minimum is the smaller of the two. A pour rebuilds the running minimum as it pushes, one extra unit per moved element. The charge per `add` rises from three to four tokens and the bound stays `O(1)` amortised.

This gives a sliding window minimum without any extra idea: add the new element, remove the oldest, read the minimum.

### Worked example: a potential that needs a factor

Suppose a structure does a clean-up costing `3k` when it holds `k` pending items, and adding a pending item costs 1. The potential `P = k` rises by 1 per add and falls by `k` at the clean-up: amortised clean-up `3k - k = 2k`, still large. Scale it: `P = 3k` gives amortised add `1 + 3 = 4` and clean-up `0`. When the sums do not cancel, look for the missing constant factor.

### Worked example: the stack with popMany, charged in full

Give every `push` a price of two tokens and every `popMany` a price of zero. One token pays for the push itself. The other is left on the item. When a later `popMany` removes the item, the token on it pays for that removal.

| operation | real | charged | tokens in the bank |
|:---|:---:|:---:|:---:|
| push | 1 | 2 | 1 |
| push | 1 | 2 | 2 |
| push | 1 | 2 | 3 |
| popMany(2) | 2 | 0 | 1 |
| push | 1 | 2 | 2 |
| popMany(5) | 2 | 0 | 0 |

The bank equals the number of items on the stack at every line. It can never be negative, because a stack cannot hold fewer than zero items. So the total real cost, 8 here, is at most the total charge, also 8. In potential language, `P = size`.

Look at what made the proof short. The price of `popMany` is zero even though a single call can be long. Prices do not have to resemble real costs. They only have to add up to at least as much, over every prefix.

### Worked example: checking a potential on every row

When you propose a potential, test it on a table before you believe it. Here is `P = 2 * size(in)` on the trace above.

| operation | size of in after | P | real units | real + change in P |
|:---|:---:|:---:|:---:|:---:|
| add 1 | 1 | 2 | 1 | 3 |
| add 2 | 2 | 4 | 1 | 3 |
| add 3 | 3 | 6 | 1 | 3 |
| remove | 0 | 0 | 7 | 1 |
| add 4 | 1 | 2 | 1 | 3 |
| remove | 1 | 2 | 1 | 1 |
| remove | 1 | 2 | 1 | 1 |
| remove | 0 | 0 | 3 | 1 |

The real units of the first remove are three pops, three pushes and one final pop. The last column is never above 3. Its total is `16`, equal to the real total `16`, because `P` starts and ends at zero.

A table like this does not prove the bound, but it catches a wrong potential in a minute. If some row of the last column grows with the size of the structure, the potential is not storing enough.

### Which method should you use?

| situation | easiest method |
|:---|:---|
| each element has an obvious fate | aggregate |
| different operations need different prices | accounting |
| the state is one or two numbers | potential |
| the structure reshapes itself in complicated ways | potential |

In contests you almost always want the aggregate sentence. The other two matter when you design a structure of your own, or when an operation undoes work and you must prove it cannot do so too often.

### Change one thing

Suppose each pour moved only half of `in`. Predict what goes wrong. The oldest elements are at the bottom of `in`, so the half that is easy to move is the newest half, and the order is broken. A correct partial move needs a third structure.

### Variants and extensions

- **Real-time queues** spread the pour over later operations to get worst-case `O(1)`.
- **Splay trees and Fibonacci heaps** are analysed with potentials.
- **Union-find** has a potential proof of its near-constant bound.
- **Dynamic arrays** come next.

### What to practise next

- Write the potential table for a stack with `popMany`.
- Add `getMin` to the two-stack queue and test it.
- Continue with dynamic arrays.

### Quick recap

- Accounting: charge early, never overdraw.
- Potential: `amortised = real + change in P`.
- Two-stack queue: `P = 2 * size(in)`.
- Start at zero and stay non-negative.
