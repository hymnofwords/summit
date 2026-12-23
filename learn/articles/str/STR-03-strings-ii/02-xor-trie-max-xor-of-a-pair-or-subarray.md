---
id: STR-03.02
title: "XOR trie (max XOR of a pair or subarray)"
level: L5
hard: false
prereqs: [STR-03.01]
cues: ["maximum xor", "xor of a subarray", "count pairs with xor below k", "binary trie", "pick the best partner bit by bit"]
---

> [!story]
> A network gives every device a 30-bit identifier. The "distance" between two devices is the XOR of their numbers. You have 200,000 devices and want, for each new one, the most distant device seen so far. Comparing against all of them is about 2 · 10¹⁰ XORs in total.

**XOR** compares two numbers bit by bit. A result bit is 1 when the two input bits differ. For 6 = `0110` and 10 = `1010`, the XOR is `1100`, which is 12.

### The picture

> [!picture] Contact search, choosing the other letter
> Picture the contact search from the last lesson, but each name is a row of 30 bits, highest first. You want the name as unlike yours as possible. At each position you ask for the opposite of your bit. If someone has it, you follow them. If nobody does, you must take your own bit.
>
> | On the phone | In the XOR trie |
> |---|---|
> | a contact's letters | the bits of a stored number, highest first |
> | the letter you type | the bit you want, the opposite of yours |
> | a list that is now empty | a missing branch |
> | the contact you end on | the best partner |

### Where the picture breaks

A phone search finds names that agree with you. Here you hunt for disagreement. Also, every number has exactly the same length, so no number is a prefix of another and no end marks are needed.

### The idea in plain words

Store every number as a path of 30 bits in a trie with two children per node. To make an XOR as large as possible, decide the **highest** bit first. At each level, step to the opposite bit if that branch holds a number, and to the same bit otherwise.

### A tiny example by hand

Store 3, 10, 5 and 12, and ask for the best partner of x = 6. Only the lowest four bits matter here, so the table starts at bit 3.

{{trace: STR-03/02.trace.md}}

At bit 3, x has a 0, so we want a 1. The numbers 10 and 12 have it, so we go there and record 1 in the answer. At bit 2, x has 1 and we want 0. The branch under `1` has 10 = `1010`, so we go there. At bit 1 we want 0, but 10 has a 1. We must take 1, and that answer bit is 0. At bit 0 we want 1 and only 0 exists. The result is `1100` = 12, and the partner is 10.

The second table lists all four XORs. Nothing beats 12.

![Four rows of bits: 6, the wanted bits, the bits of 10 that are taken, and the XOR 12.](img/02.svg)

> [!pause] What is the best partner of x = 0 among 3, 10, 5 and 12?
> <details class="answer">
> <summary>Look for the biggest number</summary>
>
> 12. XOR with 0 leaves the number unchanged, so the answer is the largest stored value.
>
> </details>

### Why greedy from the top is safe

The idea in one breath: one bit at position b is worth more than all the bits below it put together.

**Claim.** The walk finds a stored y that maximises x XOR y.

1. A bit at position b is worth 2^b. All lower bits together are worth at most 2^b − 1.
2. So among all partners, those that give a 1 at the highest possible bit beat all others, whatever happens lower down.
3. The walk keeps exactly the set of numbers that are still tied for best in the bits decided so far. The trie node is that set.
4. At the next bit, if some number in the set gives a 1 there, only those numbers stay. Otherwise all remain and the bit is 0.
5. After 30 bits, every number left gives the same, best result.

This argument needs the highest bit first. Going from the lowest bit, with 2 and 1 stored and x = 0, the walk takes 1 for the bit of value 1. It returns 1, although 2 is better.

### What it costs

Each add and each query visits 30 nodes, so O(30) per number. For n numbers the total is O(30 n). With n = 200,000 that is 6 · 10⁶ node visits. Memory is at most 30 new nodes per number plus the root, so 6 million nodes of two children and a counter. That is about 72 MB. Values must be below 2³⁰. For bigger values raise `BITS` and use `long long`.

### C++20 code

{{code: STR-03/str3.hpp region=xortrie}}

`alive` checks the count as well as the link, because a number may have been removed. The teaching program:

{{code: STR-03/teach02.cpp}}

It prints 12, then the number of partners with `6 ^ y < 11`, then the best block XOR of 4, 1, 7, 2.

### Blocks of neighbours: prefix XOR

How large can the XOR of a **subarray**, a stretch of neighbouring values, be? Checking all stretches costs O(n²).

Use the trick you know from prefix sums. Let P[i] be the XOR of the first i values, with P[0] = 0. Since `v ^ v = 0`, the XOR of values l to r − 1 is `P[r] ^ P[l]`. The shared start cancels. So the question is now about **pairs**: which two prefix values have the largest XOR?

Scan from left to right. Keep every earlier prefix in the trie, including P[0]. For each new prefix, ask for its best partner, then add it.

{{code: STR-03/str3.hpp region=subxor}}

For 4, 1, 7, 2 the prefixes are 0, 4, 5, 2, 0. The best pair is 5 and 2, with XOR 7. It is the block from index 2 to index 2, the single value 7.

**Asking before adding** matters. Then the partner is always an earlier prefix, and the block is never empty.

### A window of limited length

Suppose a block may have at most L values. Then the partner of P[r] must be among P[r−L] to P[r−1]. As r moves, one prefix leaves the window. Removing it is `add(value, -1)`, which lowers the counts along its path. That is why `alive` checks the count. A branch with count 0 is treated as missing, although its nodes still exist.

A removed number also shows the trap. Add 8, add 1, remove 8, and ask for the best partner of 0. The right answer is 1. Code that only checks for the link walks into the dead branch and reports 8.

### Tracing the block scan

Follow the list 4, 1, 7, 2 through the program. The trie starts with the single prefix 0.

1. Read 4. The prefix is 4. The only partner is 0, so the best is 4. Add 4.
2. Read 1. The prefix is 5. Partners are 0 and 4, giving 5 and 1. The best stays 5. Add 5.
3. Read 7. The prefix is 2. Partners 0, 4 and 5 give 2, 6 and 7. The best becomes 7. Add 2.
4. Read 2. The prefix is 0. Partners 0, 4, 5 and 2 give 0, 4, 5 and 2. Nothing improves.

The answer is 7. Each step used only prefixes that came before, so every candidate was a real block.

### Counting pairs below a limit

A second classic question: how many pairs have `x ^ y < limit`? Walk the trie with x and the bits of the limit from the top.

- If the limit bit is 1, the branch where the XOR bit is 0 is **already below** the limit. Add all its numbers, then continue along the other branch.
- If the limit bit is 0, the XOR bit must also be 0. Follow only that branch.

At the end, the numbers still on the path give exactly the limit, which is not below it. So they are not counted. For "at most K", use limit K + 1.

#### Example problem E1 · Quiet pairs

A sensor network calls two readings *quiet together* if the XOR of their values is below a limit. Count the quiet pairs.

**Read it.** n is up to 200,000, so checking pairs one by one is too slow.

**The tool.** For each reading in turn, count earlier readings that satisfy the condition, then add the reading. Each pair is counted once, at its later member. This is the same "ask, then add" order as before.

{{code: STR-03/02.cpp}}

**Why it is right.** The trie holds exactly the earlier readings when we ask. Every pair (i, j) with i < j is counted at j and nowhere else.

**Numbers.** The answer can reach about 2 · 10¹⁰ for 200,000 readings, so it needs `long long`.

### A look at what the trie cannot do

The trie answers "best partner among these" when "best" means the XOR with one x. It does not answer "best XOR of any **subset** of numbers". That is a job for a linear basis over bits, a different tool.

### Mistakes and misconceptions

> [!watch] Walking from the lowest bit
> Stored 2 and 1, x = 0. The lowest-bit walk returns 1. The right answer is 2.

> [!watch] Forgetting the empty prefix
> On the list 4, 1 the best block XOR is 5, the whole list. Without P[0] in the trie, only pairs of later prefixes are tried and the program prints 1.

> [!watch] Adding before asking in a counting loop
> On the single value 3 with limit 1, there are no pairs. Adding first counts the value with itself and answers 1.

> [!watch] Ignoring counts after removal
> Add 8 and 1, remove 8, ask for x = 0. Following dead links answers 8, but 8 is no longer stored.

> [!watch] Too few bits
> Store 2²⁵ with only 20 levels and the high bit is lost: the number looks like 0. Pick `BITS` from the value limit.

> [!watch] Using the limit instead of limit plus one
> Stored 3, 10, 5 and 12 with x = 6. Partners with XOR below 10 number 2, and at most 10 number 3. A "not more than 10" statement needs `count_below(x, 11)`.

> [!watch] Choosing the largest partner
> For x = 6, the largest stored number 12 gives 6 XOR 12 = 10. The number 10 gives 12. XOR rewards difference in the high bits, not size.

### Check yourself

**1. Which prefix values does the list** 5, 5, 5 **produce, and what is the best block XOR?**

<details class="answer">
<summary>Work out the prefixes</summary>

0, 5, 0, 5. The best block XOR is 5, from a single number or from all three.

</details>

**2. Why can the node at depth 30 hold several equal numbers?**

<details class="answer">
<summary>Look at the counter</summary>

Equal numbers share the whole path. `cnt` records how many there are, so removing one keeps the others.

</details>

**3. In** `count_below`**, what do you add when the limit bit is 1?**

<details class="answer">
<summary>Which side is already settled?</summary>

The whole count of the child whose XOR bit is 0. Every number there is below the limit already.

</details>

**4. You need the smallest XOR with x. What changes?**

<details class="answer">
<summary>Flip the preference</summary>

Prefer the same bit first and the opposite bit only if needed.

</details>

**5. Can you find the maximum XOR pair by sorting?**

<details class="answer">
<summary>Try 2, 3 and 5</summary>

Not by looking at neighbours only. Here the best pair is 2 and 5, with XOR 7, and 3 sits between them. The trie or a bit-by-bit method is needed.

</details>

**6. Why is** `long long` **needed for the pair count but not for the XOR?**

<details class="answer">
<summary>Compare the two sizes</summary>

An XOR of two 30-bit numbers is below 2³⁰. The number of pairs can be near n²/2.

</details>

### Change one thing

Change the example to the smallest XOR instead of the largest. Predict the walk for x = 6 among 3, 10, 5 and 12. At bit 3 you now prefer 0, which keeps 3 and 5. At bit 2 prefer 1, which keeps 5. The answer is 6 XOR 5 = 3.
