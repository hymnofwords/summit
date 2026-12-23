---
id: GRD-02.04
title: "Two-key sorting and Huffman coding"
level: L3
hard: false
prereqs: [GRD-02.03]
cues: ["two-key sorting", "two groups then sort each group", "Johnson's rule", "two machines in a row", "flow shop makespan", "pairwise comparison from an exchange", "min(a_i, b_j) <= min(a_j, b_i)", "Huffman coding", "prefix code", "merge the two rarest", "optimal prefix code", "code length", "encoded length", "greedy tree building"]
---

> [!story] The bakery with an oven and an icing table
> A baker makes cakes. Every cake goes into the oven first and is then decorated at the icing table. There is one oven and one icing table, and each can do one cake at a time. Cake `i` needs `a_i` minutes in the oven and then `b_i` minutes of icing. The baker wants **all cakes finished as early as possible**. The order of the cakes is the only thing she can choose, and the same order is used at both stations.
>
> She notices two things. The oven never has to wait: it can start the next cake the moment the last one comes out. The icing table, though, may stand idle waiting for a cake to come out of the oven. So the order decides how long the icing table is idle, and the best order **gets cakes with a short oven time to the table early** (so the table is never starved) and **leaves cakes with a short icing time for the end** (so the table is free soon after the oven stops).

That rule is **Johnson's rule**, and it is a nice small example of **two-key sorting**: the sort key has two parts, a group and then a number inside the group, and the number is sorted in a different direction in each group. The second half of this section is **Huffman coding**: building the best code for a text by a greedy tree-building rule ([[book:KT:187|(KT §4.8)]], [[book:CPH:72|(CPH ch. 6, data compression)]], [[book:CLRS:570|(CLRS §15.3)]], [[book:ERK:183|(Erickson, Huffman codes)]]).

### The picture: oven first, then icing

> [!picture] Two stations in a row
> The oven row never has a gap, because every cake is ready to go in as soon as the last one is out. The icing row can have gaps. The finish time of the last cake is the end of the icing row. Putting a cake with a short oven time first starts the icing table early. Putting a cake with a short icing time last means that, when the oven stops, the table only has a little work left.
>
> | In the bakery | In the program |
> |---|---|
> | a cake with oven time `a` and icing time `b` | a pair `(a, b)` |
> | the order of the cakes | the order of the sorted array |
> | the oven row | `endA += a` (never waits) |
> | the icing row | `endB = max(endB, endA) + b` |
> | the icing table waiting for the oven | `endB < endA` before the `max` |
> | "short oven time first" | group 1 (`a <= b`) sorted by `a`, smallest first |
> | "short icing time last" | group 2 (`a > b`) sorted by `b`, largest first |

![Five cakes E, A, D, C, B go through an oven row that never pauses and an icing row. The oven finishes at 26 and the last cake leaves the icing table at 27.](img/bakery.svg)

### The idea in plain words

**The problem (two machines in a row).** There are `n` jobs. Each needs `a_i` on machine A and then `b_i` on machine B. The jobs go through both machines in the same order, and a machine does one job at a time. Minimise the time when the last job leaves machine B.

**Where the rule comes from: an exchange of two neighbours.** Take two jobs `1` and `2` standing next to each other in a schedule, and compare `1, 2` with `2, 1`. Let `x` be the time machine A is free when the pair starts, and `y` the time machine B is free. After the pair, machine B is free at

`max(y + b1 + b2, x + a1 + b1 + b2, x + a1 + a2 + b2)` for the order 1, 2.

(It is the largest of three chains: B was already busy until `y`; or B waited for job 1 to leave A; or B waited for job 2 to leave A.) For the order 2, 1 it is the same with the numbers 1 and 2 exchanged. Subtract the common amount `x + a1 + a2 + b1 + b2` from the last two terms: they become `-a2` and `-b1` for the order 1, 2, and `-a1` and `-b2` for the order 2, 1. The first term, `y + b1 + b2`, is the same for both orders. So the order 1, 2 is **no worse** whenever

`min(a1, b2) <= min(a2, b1)`.

(The largest of the negatives is minus the smallest of the numbers.) This is a pairwise rule: put job `i` before job `j` when `min(a_i, b_j) <= min(a_j, b_i)`. A local rule like this only becomes a sorting rule when it is consistent with one order.

**The two-group form.** It is consistent with this order:

1. Jobs with `a <= b` come first, sorted by `a`, smallest first.
2. Jobs with `a > b` come after them, sorted by `b`, largest first.

The three cases check the pairwise rule. If `i` has `a_i <= b_i` and `j` has `a_j > b_j`, then `min(a_i, b_j)` is at most `a_i <= b_i` and at most `b_j < a_j`, so it is at most `min(a_j, b_i)`: `i` first is right. If both have `a <= b` and `a_i <= a_j`, then `min(a_i, b_j) = a_i` (because `b_j >= a_j >= a_i`) and `min(a_j, b_i) >= a_i`: `i` first is right. If both have `a > b` and `b_i >= b_j`, then `min(a_i, b_j) = b_j` and `min(a_j, b_i) >= b_j`: `i` first is right.

So the sorted order has no adjacent pair that an exchange could improve, and by the exchange argument of [[GRD-02.02]] it is optimal. This is two-key sorting: **first key** the group, **second key** a number whose direction depends on the group.

**Huffman coding: the second problem.** A text is stored as bits. A fixed code gives every letter the same number of bits, which wastes space when some letters are common. A **prefix code** gives each letter a bit string of its own length with the rule that **no code is the beginning of another one**, so the bits can be read from left to right without separators. We want the prefix code that gives the shortest encoded text, when the letter frequencies are known.

A prefix code is a binary tree: each letter is a leaf, and its code is the path from the root, with 0 for the left child and 1 for the right. The encoded length is `Σ frequency × depth`, the sum over the leaves. **Huffman's rule:** take the two letters with the smallest frequencies, join them under a new node whose frequency is their sum, and treat that node as a single new letter. Repeat until one node is left.

> [!picture] A code book that gives common letters short codes
> Think of a telegraph clerk who has to send many messages, and pays by the dot and dash. She gives the most common letters the shortest codes. The tree shows the idea: a letter that is near the root gets a short code, and the rare letters hang deep down, together in pairs.
>
> | At the telegraph office | In the program |
> |---|---|
> | a letter and how often it is sent | a leaf with a frequency |
> | the two rarest letters | the two smallest entries of a min-heap |
> | tying them under one new junction | a new node with the sum of the two weights |
> | the path from the root | the code: 0 for left, 1 for right |
> | the cost of the whole message | `Σ frequency × code length` |
> | no code starts another | letters are only at leaves of the tree |

![A binary tree for letters a to f with frequencies 45, 13, 12, 16, 9 and 5. Letter a is one step below the root with code 0. Letters c, b and d are at depth three. Letters f and e are at depth four.](img/telegraph.svg)

**Why merging the two rarest is right.** Two facts. First, in some best tree, the two rarest letters are **siblings at the deepest level**. (Take any best tree. If a rare letter `x` is shallower than a common letter `z`, swap their places: the sum changes by `(f_x - f_z)(depth_z - depth_x) ≤ 0`, so it does not rise. Repeating moves the rarest letters to the bottom, and two leaves at the bottom can be made siblings.) Second, once the two rarest are siblings, replace them by one letter of the combined weight. The cost of a tree for the original problem is the cost of the tree for the smaller problem plus the combined weight (every leaf below the junction is one level deeper). So solving the smaller problem optimally solves the original. Induction on the number of letters completes the proof ([[book:KT:196|(KT §4.8)]]).

### A tiny example by hand

Cakes `A (4, 5)`, `B (4, 1)`, `C (10, 4)`, `D (6, 10)`, `E (2, 3)`.

{{trace: GRD-02/flow.trace.md}}

Jobs with `a <= b` are E, A, D. Sorted by `a` they run E, A, D. Jobs with `a > b` are C and B. Sorted by `b`, largest first, they run C, B. The icing table starts cake E at 2 and is never idle after that: it starts A at 6 (when A leaves the oven), D at 12 (the moment D leaves the oven), C at 22 and B at 26. The last cake leaves at 27. The oven is busy until 26, and the table needs one more minute for B, the cake with the shortest icing time.

For Huffman, the classic example has letters `a` to `f` with frequencies 45, 13, 12, 16, 9, 5 per hundred letters.

{{trace: GRD-02/huffman.trace.md}}

The first merge joins `f` and `e` (5 and 9), the two rarest. The second joins `c` and `b` (12 and 13). The third joins the new node of weight 14 with `d` (16). The fourth joins 25 with 30. The last joins `a` (45) with 55. The codes are `a = 0`, `c = 100`, `b = 101`, `d = 111`, `f = 1100`, `e = 1101`, and the encoded length of 100 letters is 224 bits, against 300 bits for a fixed three-bit code.

### The precise version

**Johnson's rule.**

{{code: GRD-02/snippets.cpp region=johnson-order}}

`johnsonOrder` splits the jobs into two groups, sorts each with its own comparator, and puts the second group after the first. `makespan` simulates the two machines: `endA` grows by `a`, and `endB` starts at the later of the machine becoming free and the job coming out of A. The check on the five cakes returns 27, and 500 random sets of up to six jobs gave the same value as trying every order.

**Huffman codes.**

{{code: GRD-02/snippets.cpp region=huffman-codes}}

The heap holds `(weight, node)` pairs, smallest first, and the node number breaks ties, so the answer is the same on every run. Each merge creates a node with the two children. A walk from the root writes the bits: the rarer child gets 0. For the six letters above the code is exactly the one in the trace. The check ran on 300 random frequency lists of 2 to 6 letters: no code was the beginning of another, and the encoded length equalled the best length found by trying every sequence of merges.

### Why it works

**For Johnson's rule.** The pairwise comparison comes from the formula for the finish time of the pair. Only three chains of work can end the pair, and the common terms cancel. Then the three cases show that the two-group order never has a neighbouring pair in the wrong order, so no adjacent exchange helps. Exactly as in [[GRD-02.02]], a schedule with no improving adjacent exchange can be reached from any schedule by exchanges that never make it worse, so it is optimal.

**For Huffman.** Both facts in the plan above are exchanges. The first moves the rarest letters down; the second is the merge: the cost splits as "cost of the tree with the junction as a leaf" plus "the junction's weight", which is a constant for a fixed pair. So the best tree for the full alphabet is the best tree for the smaller alphabet, with the junction replaced by its two children.

**What greedy means here.** Huffman's rule does not pick the best code for the most common letter first. It builds from the bottom, joining the rarest. The most common letter ends up near the root as a side effect.

**Check on the tiny example.** In the Huffman trace, the table's last column adds up to 224. A brute force that tries every sequence of merges gives 224 as well. In the Johnson trace, the icing table is idle from 0 to 2, from 5 to 6 and from 11 to 12, and after time 12 it never waits. Its total busy time is fixed, so the makespan is that busy time plus the idle time, and the rule keeps the idle time as small as the order allows.

### What it costs

| Step | Cost |
|---|---|
| Johnson: split and sort | `O(n log n)` |
| makespan | `O(n)` |
| Huffman: `n - 1` merges, each with two pops and one push on a heap | `O(n log n)` |
| reading the codes off the tree | `O(n + total code length)` |
| size of the answer | the makespan is at most `Σ a + Σ b`, up to `4·10^14` for the limits below: use `long long` |

### Example problem E1: the two stations

> **Problem.** There are `n` jobs. Job `i` needs `a_i` minutes on machine A and then `b_i` minutes on machine B. Every job visits A first. Both machines run the jobs in the same order, and a machine does one job at a time. A job waits if machine B is busy. Print the smallest time at which the last job leaves machine B.
>
> Limits: n up to 2·10^5, 1 ≤ a_i, b_i ≤ 10^9.

**Plan.**
1. Split the jobs into those with `a <= b` and those with `a > b`.
2. Sort the first group by `a`, smallest first, and the second group by `b`, largest first.
3. Run the two groups one after the other with two clocks: `endA += a`, and `endB = max(endB, endA) + b`.
4. Print `endB`.

{{code: GRD-02/flow.teach.cpp region=solve}}

The two sums reach 2·10^14 each, so both clocks are `long long`.

The program was checked against a brute-force program that tries every order of the jobs (`next_permutation`, up to 7 jobs). The random inputs have 1 to 7 jobs with the two times drawn from 1 to 3 (many ties between the groups), 1 to 9, and up to 10^9. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover a single job, two jobs that must be put in the right order to save time, three identical jobs, four jobs with extreme ratios (1 against 9 and 9 against 1), three jobs with times up to 10^9, and the five-cake example (27).

**Cost.** `O(n log n)` time, `O(n)` memory.

**Contest version.** One sort with a tuple key: `(0, a)` for the first group, `(1, -b)` for the second.

{{code: GRD-02/flow.contest.cpp region=snippet}}

The negative `b` in the second group turns "largest first" into "smallest first" for the default order of tuples. It passed the same tests.

The Huffman part was tested in the same way. One program builds the tree and adds up `frequency × depth`. A shorter program adds up the weights of all the merges, which gives the same number, because each merge adds one bit to every letter below it. Both agreed with a brute force that tries every sequence of merges, on 1 to 7 letters with frequencies from 1 to 2, 1 to 12 and up to 10^9, plus 6 hand-made cases (one letter, two letters, four equal letters, powers of two, six large equal letters, and the textbook list).

### Where the picture breaks

- **Two stations only.** With three machines in a row the problem is hard, and there is no neat rule (except in special cases). Johnson's rule is about exactly two.
- **A real bakery has queues of different kinds.** If the icing table could work on cakes in a different order from the oven, the problem is different (and easier or harder, depending on the rules).
- **A cake never needs the oven twice.** The rule assumes every job visits A, then B, once. With returns, the exchange calculation changes.
- **Bits come whole.** In a real code, a letter uses a whole number of bits, and Huffman is optimal only among codes that give each letter its own bit string. Methods that spread bits over several letters (such as arithmetic coding) can beat it.
- **The clerk knows all the frequencies.** Huffman needs them in advance. For a live stream there are adaptive versions, with a different analysis.

### Mistakes and misconceptions

> [!watch] Sorting everything by `a`
> Sorting by the oven time alone is right for the first group and wrong for the second. For `(5, 2)` and `(2, 5)` the order `(5, 2)` first gives 12, and `(2, 5)` first gives 9.

> [!watch] Forgetting that group 2 is sorted the other way
> The second group is sorted by `b`, **largest first**. A single comparator that sorts both groups by the same direction gives a wrong answer on inputs with both kinds of job.

> [!watch] Putting ties in the wrong group
> A job with `a = b` can go in either group. The proof allows both, but the code must pick one consistently (here `a <= b` goes first).

> [!watch] Computing the makespan without the waiting
> `endB = endB + b` ignores the cake that is still in the oven. It must be `max(endB, endA) + b`.

> [!watch] Mixing up Huffman with "sort and assign"
> Sorting the letters by frequency and giving the shortest codes to the most common is not enough: the code lengths come from the tree, and they depend on the sums.

> [!watch] Reading the codes off a tree whose letters are inside, not at leaves
> A prefix code needs every letter at a leaf. If a letter sits at an inner node, its code is the start of the codes below it.

> [!watch] Assuming the Huffman code is unique
> Different tie-breaks give different codes with the same total length. If a problem asks for the length, any of them works. If it asks for the codes, it will say how to break ties.

### Check yourself

**1. Predict.**
Jobs `(a, b)`: `(3, 6)`, `(5, 2)`, `(1, 4)`, `(4, 4)`. What is Johnson's order, and what is the makespan?

<details class="answer">
<summary>Show answer</summary>

The `a <= b` group is `(3,6)`, `(1,4)`, `(4,4)`, sorted by `a`: `(1,4)`, `(3,6)`, `(4,4)`. The `a > b` group is `(5,2)`. The order is `(1,4)`, `(3,6)`, `(4,4)`, `(5,2)`. Machine A finishes the jobs at 1, 4, 8, 13. Machine B: `(1,4)` from 1 to 5, `(3,6)` from 5 to 11, `(4,4)` from 11 to 15, `(5,2)` from 15 to 17. The makespan is 17.

</details>

**2. Find the bug.**
A program sorts all jobs by `min(a, b)`, smallest first, and runs them. On `(5, 2)` and `(2, 5)` what happens?

<details class="answer">
<summary>Show answer</summary>

Both jobs have `min = 2`, so the order depends on the sort's tie handling. If `(5, 2)` goes first, the makespan is 12; if `(2, 5)` goes first, it is 9. A key like `min(a, b)` has to say which machine the small number belongs to, which is what the two groups do.

</details>

**3. Huffman by hand.**
Frequencies `1, 1, 2, 4`. Merge, and give the code lengths and the encoded length.

<details class="answer">
<summary>Show answer</summary>

Merge 1 and 1 into 2. Merge 2 and 2 into 4. Merge 4 and 4 into 8. The code lengths are 3, 3, 2, 1 for the frequencies 1, 1, 2, 4. The encoded length is `1·3 + 1·3 + 2·2 + 4·1 = 14`. (The sum of the merged weights is `2 + 4 + 8 = 14`.)

</details>

**4. Is it a prefix code?**
Are `0`, `10`, `110`, `111` a prefix code? Are `0`, `01`, `11`?

<details class="answer">
<summary>Show answer</summary>

The first set is prefix-free. The only code beginning with 0 is `0`, the only one beginning with 10 is `10`, and the remaining two have equal length and different last bits. The second set fails because after reading `0` a decoder cannot tell whether the code ends there or continues to `01`.

</details>

**5. The cost of a merge.**
In Huffman's algorithm, why does one merge add exactly the merged weight to the total encoded length?

<details class="answer">
<summary>Show answer</summary>

Every letter below the new junction gets one more bit in its code. The total frequency of those letters is the weight of the junction, so the total grows by that weight. Adding the weights of all the merges gives the encoded length.

</details>

**6. Three machines.**
Can you apply Johnson's rule to three machines in a row by sorting on the first and the last?

<details class="answer">
<summary>Show answer</summary>

No. Consider jobs A with times `(1, 3, 2)` and B with `(2, 1, 3)` on the three machines. Using only the first and last times places A first. Then A finishes on the machines at 1, 4 and 6, and B at 3, 5 and 9. Reversing the order gives B finishes of 2, 3 and 6, then A finishes of 3, 6 and 8. Including the middle machine changes which order wins.

</details>

### Variants and extensions

- **Johnson for the smallest idle time.** Machine B must work for `Σ b` in total, so the makespan equals `Σ b` plus the idle time of B. The same order also minimises that idle time.
- **Two-key sorting in general.** Whenever a sorting rule has a first key that splits the items into groups, and a different second key inside each group, write one comparator with the group number first ([[SRT-02.01]]).
- **Weighted letters in other trees.** Trees with different costs per branch (for example, a one costs more than a zero) change the greedy rule; the simple merge no longer works.
- **Huffman codes in practice.** File formats use Huffman codes with the frequencies stored at the start of the file. The depth of a code can be limited by adjusting the tree.
- **Decoding.** To read a stream of bits, walk down the tree, left on 0 and right on 1, and output a letter at each leaf.

### What to practise next

- **Drill 1:** write the pairwise exchange formula for two jobs on two machines from memory, and check by brute force on 1,000 random pairs that "`i` before `j` when `min(a_i, b_j) <= min(a_j, b_i)`" never loses.
- **Drill 2:** for the Huffman code, count the bits for the text `abracadabra` using Huffman against a fixed three-bit code.
- **Drill 3:** build the Huffman tree for frequencies that are Fibonacci numbers (1, 1, 2, 3, 5, 8). What is the shape of the tree, and what are the code lengths?

### Quick recap

- Two machines in a row: sort the jobs with `a <= b` by `a` (smallest first), then the jobs with `a > b` by `b` (largest first). This is Johnson's rule.
- The rule comes from comparing two neighbours: `i` before `j` when `min(a_i, b_j) <= min(a_j, b_i)`.
- Two-key sorting uses a group as the first key and a number as the second, with a direction that can depend on the group.
- A prefix code is a binary tree with the letters at leaves. Its cost is the sum of frequency times depth.
- Huffman's rule: join the two rarest, treat the junction as a letter, repeat. Proof: the two rarest can be siblings at the bottom, and merging them leaves a smaller problem of the same kind.
- The total encoded length equals the sum of the weights of all merges.
