---
id: DS-18.01
title: "Splay trees"
level: L7
hard: true
prereqs: [DS-15.01]
cues: ["splay tree", "splaying", "zig-zig", "amortised balanced tree", "self-adjusting search tree", "move to root"]
---

> [!story] The shelf that rearranges itself
> A radio station keeps 200,000 records in a search tree, ordered by title. Listeners ask for the same few songs again and again. A record that lands at depth 17 costs 17 comparisons every single time it is asked for.
>
> The librarian has a habit: whatever was just fetched goes to the front. Can a search tree do the same, and still stay a search tree?

A **splay tree** is a binary search tree with no balance information at all. No heights, no colours, no random tickets. It has one habit. **Every time you touch a node, you rotate it up to the root.** The way it is rotated up matters very much, and that is the whole lesson.

You know rotations and search order from [[DS-04.03]], and a tree kept balanced by random priorities from [[DS-15.01]]. A splay tree keeps the search order and drops the priorities. In exchange, one operation may be slow. A long run of operations is still fast. That promise is called an **amortised** bound.

This topic has no book source in the Learn shelf. The claims rest on the proofs below, on public references and on tests against a plain sorted list.

### The picture: a pile of papers on a desk

> [!picture] The working pile
> You keep papers in a pile. Whenever you use one, it goes on top. Papers you use often stay near your hand without any plan.
>
> | On the desk | In the tree |
> |---|---|
> | the top of the pile | the root |
> | taking a paper out | searching down to a node |
> | putting it on top | splaying that node |
> | a paper untouched for a week | a deep node |
> | the pile is still a filing system | the left-to-right order never changes |

**Where the picture breaks.** A pile has one direction. A tree has two sides, and lifting a node must also repair its relatives. Lifting it carelessly leaves the rest as bad as before.

### A second picture: folding a long chain

> [!picture] Coiling a garden hose
> A hose stretched in a straight line is awkward. Pulling one end to you one joint at a time keeps it straight. Folding two joints at a time halves its length.
>
> | With the hose | In the tree |
> |---|---|
> | a straight hose | a chain, height n |
> | pulling joint by joint | rotating x one level at a time |
> | folding two joints together | a zig-zig step |
> | the shorter coil afterwards | a tree about half as deep on that path |

**Where the picture breaks.** A hose keeps its length. A tree only gets shallower along the path you touched, and a little elsewhere.

### The first idea, and why it fails

The obvious habit is: rotate x above its parent, again and again, until x is the root. This is called **move to root**.

Insert the keys 1 to n in rising order. The tree is a single chain. Now ask for 1, then 2, then 3, and so on. A program counted the rotations.

| n | splaying | move to root |
|---:|---:|---:|
| 1,000 | 4,374 | 500,499 |
| 2,000 | 8,804 | 2,000,999 |
| 4,000 | 17,620 | 8,001,999 |

Doubling n doubles the splaying column. It multiplies the other column by four. Move to root is quadratic here, because it lifts one node and leaves a new chain behind.

### The idea in plain words

Look two levels up, not one. If x, its parent and its grandparent lie in a straight line, turn the **parent** first. If they make a bend, turn x twice. If there is no grandparent, turn x once. Repeat until x is the root.

> [!pause] Predict
> Keys 1 to 7 form a left chain with 7 at the top. You splay the key 1. Is the tree afterwards a chain again?
>
> <details class="answer">
> <summary>Count the levels after three steps</summary>
>
> No. The height drops from 7 to 5. Move to root would leave it at 7.
>
> </details>

{{trace: DS-18/01.trace.md}}

A shape is written `key(left right)`, and a dot means an empty side. Read the last line twice. The same node ends at the root both ways, yet only one tree got better.

![Before and after one zig-zig step on a left chain of three nodes with four hanging subtrees.](img/01.svg)

### The precise version

Let p be the parent of x, and g the parent of p.

| Case | When | Rotations, in order |
|---|---|---|
| zig | p is the root | x over p |
| zig-zig | x and p are both left children, or both right | p over g, then x over p |
| zig-zag | one is a left child and the other a right child | x over p, then x over g |

**The rule that makes it work:** after any walk down the tree, splay the deepest node you visited. That includes a failed search.

```pseudo
splay(x):
    while x has a parent p:
        if p has a parent g:
            if side(x) = side(p): rotate(p)      # zig-zig
            else: rotate(x)                      # zig-zag
        rotate(x)
```

Node 0 stands for "nothing", so node numbers start at 1. Each node stores how many keys lie in its subtree and their sum. Those two numbers answer order questions.

{{code: DS-18/splay.hpp region=node}}

{{code: DS-18/splay.hpp region=splay}}

In `rotate`, call `pull` on the old parent before x. The parent is now below, and x's numbers depend on it.

{{code: DS-18/splay.hpp region=search}}

The new node in `insert` is splayed at once. That walk up passes every ancestor, so their sizes and sums are repaired on the way. No separate repair loop is needed.

> [!pause] Why does `insert` call no repair loop for the sizes?
>
> <details class="answer">
> <summary>Who passes every ancestor?</summary>
>
> The splay of the new node. Each rotation pulls the two nodes it moves, so every ancestor is recomputed on the way up.
>
> </details>

### Removing and counting

To erase a key, find it, which splays it to the root. Cut off both sides. In the left side, splay its largest key. That node has no right child, so the whole right side hangs there.

{{code: DS-18/splay.hpp region=erase}}

Counting and summing walk down once and splay the last node seen.

{{code: DS-18/splay.hpp region=order}}

### Why it works

Rotations keep the in-order sequence, so search stays correct. Speed needs more.

> [!why] One sentence
> A splay that walks a long way also repairs a lot, and the repair can be measured and saved up.

Think of a piggy bank. Give each node x a **rank** r(x) = log2 of the number of nodes in its subtree. The bank holds the sum of all ranks. A badly shaped tree holds much, a bushy one little. The **amortised cost** of a step is its rotations plus the change in the bank.

**Claim (access lemma).** Splaying x costs, amortised, at most 3·(r(root) − r(x)) + 1.

**Proof.** Write r for ranks before one step and r' for ranks after it. It is enough that each step costs at most 3·(r'(x) − r(x)), plus 1 for a zig. The steps then add up like a chain, because each r' is the next r.

*Zig.* One rotation. Only x and p change rank. p can only shrink, so the change is at most r'(x) − r(x).

*Zig-zig.* Two rotations. After the step x covers what g covered, so r'(x) = r(g). The change is r'(p) + r'(g) − r(x) − r(p). Use r'(p) ≤ r'(x) and r(p) ≥ r(x). The cost is at most 2 + r'(x) + r'(g) − 2·r(x). Now comes the key fact. The old subtree of x and the new subtree of g do not overlap, and both fit inside the new subtree of x. Two sizes a and b with a + b ≤ s satisfy log a + log b ≤ 2·log s − 2. So r(x) + r'(g) ≤ 2·r'(x) − 2. Substituting gives at most 3·(r'(x) − r(x)).

*Zig-zag.* The change is at most r'(p) + r'(g) − 2·r(x). Here the new subtrees of p and g do not overlap. So r'(p) + r'(g) ≤ 2·r'(x) − 2. The cost is at most 2·(r'(x) − r(x)). ∎

The zig-zig case is the only one that needs the factor 3. It is also the case that move to root gets wrong: without turning p first, r'(g) has no useful bound.

**From the lemma to a total.** A rank lies between 0 and log n. So one splay costs at most 3·log n + 1 amortised. The bank can lose at most n·log n over a whole run. So m operations on n keys cost O((m + n)·log n). An insert also raises the ranks of the new node's ancestors, but by at most log(n + 1) in total, so the bound holds.

The walk down costs as much as the walk back up. That is why you must splay after it: the splay pays for both.

### What it costs

| Operation | Amortised | Worst single call |
|---|---|---|
| find, insert, erase | O(log n) | O(n) |
| count smaller, k-th, sum of k smallest | O(log n) | O(n) |
| memory | O(n) | |

A release build ran 200,000 inserts and 200,000 counts in about 0.35 seconds on this machine. Keys were random.

Splay trees also adapt. A known theorem says that if key x is asked q_x times out of m, the total is O(m + Σ q_x·log(m / q_x)). Popular keys become cheap without you telling the tree which they are. Another known result says that visiting all keys in order costs O(n) in total, which matches the first table. Neither is proved here.

### Worked example: a tiny ordered bag

Add 40, 15, 40. Ask for the sum of the 2 smallest. The walk passes keys until it has counted two, and the answer is 55. Remove 15 and ask again: 80. Ask for the 3 smallest of two keys, and there is no answer. The first practice task uses exactly these calls.

### Example problem E1: the ticket desk

> A desk holds tickets with numbers. Tickets arrive and are withdrawn. A clerk asks: how many tickets are below x, and what is the k-th smallest?

**First attempt.** A sorted `vector` answers in O(log n) but shifts up to n items on each arrival.

**The observation.** Both questions depend only on subtree sizes. Keep `size` in every node. At a node with `before` keys in its left subtree, the k-th key (from 0) is left if k < before, here if k = before, and otherwise right with k reduced by before + 1.

**Why not the STL set?** It cannot tell you a rank without walking. The policy tree of [[DS-15.03]] can, and you should prefer it when ranks are all you need. Write a splay tree when you also need sums, reversals or the moves of the next lesson.

**Sequences.** If nodes are ordered by position instead of key, the same splay gives cut and paste on a sequence, as in [[DS-15.02]]. The next two lessons use splay trees in that way.

### Mistakes and misconceptions

> [!watch] Pulling in the wrong order
> Calling `pull(x)` before `pull(p)`. Add 0 and -2, then count the keys below 2. The bag size at the end came out 3 instead of 2.

> [!watch] Forgetting the parent of the moved subtree
> Drop `if (moved) t[moved].parent = p;`. Add 4, -3 and 17, count the keys below -2, add 8, then remove 3, which is not there. The final size should be 4 and came out 3.

> [!watch] Not joining the grandparent to x
> Then g still lists p as its child. Add -3 and 17, count the keys below -2, add 8. The final size came out 4 instead of 3.

> [!watch] No pull after erase
> The new root keeps the size of before. Add 2, 6, -6, remove 2, and the final size is printed wrong: 1 where 2 is right.

> [!watch] Counting equal keys as smaller
> `count_less(-7)` in a tree with the single key -7 must be 0. With `<=` the search goes past the equal key and counts it: 1. Then every rank of a stored key is one too high. Go to the right only if the key is **strictly** smaller.

> [!watch] Skipping the splay after a failed search
> The answers stay right. The bound is lost, because a long walk is never paid for. A chain can then be walked again and again.

> [!watch] Splaying x twice in the zig-zig case
> This is move to root in disguise. It passes every correctness test and fails the time limit, as the first table shows.

### Check yourself

**1. Name the case.** x is a right child, p is a left child. Which step?

<details class="answer">
<summary>They bend</summary>

Zig-zag: rotate x over p, then x over g.

</details>

**2. True or false.** After a splay the tree is balanced.

<details class="answer">
<summary>Look at the last row of the trace</summary>

False. The height was still 5 for 7 nodes. Only the amortised cost is bounded.

</details>

**3. Predict.** You splay the root. How many rotations?

<details class="answer">
<summary>It has no parent</summary>

None. The loop ends at once, because the vertex has no parent.

</details>

**4. Find the bug.** A `find` splays only when it finds the key.

<details class="answer">
<summary>Who pays for a miss?</summary>

A miss walks a long path for free. Repeated misses can cost O(n) each.

</details>

**5. Compute.** What is the sum of ranks of a chain of 4 nodes?

<details class="answer">
<summary>Sizes 4, 3, 2, 1</summary>

log 4 + log 3 + log 2 + log 1 = 2 + 1.585 + 1 + 0, about 4.58.

</details>

**6. What changes if** you need the minimum of a subtree instead of the sum?

<details class="answer">
<summary>Only one function</summary>

`pull` takes a minimum of the node and its children. Rotations stay as they are.

</details>

**7. Explain it back.** Why can one operation be slow while the total is fast?

<details class="answer">
<summary>Savings</summary>

A slow operation happens only when the tree is badly shaped, so the bank is full. The repair spends those savings.

</details>

**Change one thing.** Splay only every second access. Predict first. The answers stay right, but the proof no longer applies: the unsplayed walks are not paid for.
