## The 60-second version

**Hard data-structure problems are rarely one structure.** They ask you to design what a node remembers, how two nodes join, and what a change does. Six patterns cover most of them.

1. **Design the card.** Two rules decide a lazy tree: can a parent be rebuilt from its children, and can a node apply a memo alone? Order-sensitive merges are fine ([[DS-19.01]]).
2. **Break early, and count.** When no memo exists, skip subtrees that cannot change, and pay with a potential. Versions break that payment ([[DS-19.02]]).
3. **Keep both directions.** A reversible sequence with an order-sensitive summary stores forward and backward answers ([[DS-19.03]]).
4. **Undo by walking back, or cut and link.** Known lifetimes go on a tree over time. A changing forest needs link-cut ([[DS-19.04]]).
5. **Paths and queues.** Heavy-light pieces have a direction. Leftist, skew and pairing heaps merge ([[DS-19.05]]).
6. **Frozen arrays.** Disjoint sparse tables and sqrt trees answer any associative range in constant time ([[DS-19.06]]).

### One-minute example

A line of machines turns a size `x` into `a·x + b`. A range question asks what a part becomes. Addition cannot help, since order matters. But two machines in a row behave like one machine. So a tree can store one machine per block. The whole article repeats this move in different settings: find the object that two neighbours can be folded into, then decide what else it must remember.

### The running object

Lessons use a **booth** `x → a·x + b` modulo 998244353, with `then(f, g)` meaning `f` first. It is associative, not commutative, and often not invertible. Those three facts rule out prefix differences and overlapping windows, and they make the designs honest.

## Use this when

- Updates combine in two ways, such as multiply and add, and a query needs a richer total.
- An update is "take the remainder", "take the square root", or another step that shrinks values.
- A sequence is reversed or moved while order-sensitive questions are asked.
- Items appear and disappear, all known ahead, and your structure can only insert.
- A forest changes edge by edge and questions run along paths.
- Queries ask about tree paths where order matters.
- Priority queues must be merged.
- A static array needs huge numbers of range questions.

Choose something simpler when you can. A prefix sum, a Fenwick tree or a plain segment tree is shorter and faster. Reach for these patterns when a basic tree fails one specific test, and say which.

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "multiply, then add" or "set, then add" | one composed tag | [[DS-19.01]] |
| "replace each x by x mod m" | beats break rule with potential | [[DS-19.02]] |
| "from version v" or "as of day d" | persistence, worst-case bounds | [[DS-19.02]] |
| "reverse or move a substring" | treap with both directions | [[DS-19.03]] |
| "change one value, count pairs or distinct" | Mo's with time | [[DS-19.03]] |
| "items added and removed, all given" | tree over time | [[DS-19.04]] |
| "cut and join, along the path, online" | link-cut | [[DS-19.04]] |
| "path on a fixed tree, order matters" | heavy-light, two tables | [[DS-19.05]] |
| "merge queues, add to all" | leftist or skew heap | [[DS-19.05]] |
| "array never changes, huge q" | disjoint sparse table | [[DS-19.06]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[DS-19.01]] | Card design, affine tags, ordered merge |
| [[DS-19.02]] | A new break rule, a budget walk, the versions warning |
| [[DS-19.03]] | Reversal with two directions, Mo's with time |
| [[DS-19.04]] | Time tree with knapsack, path booths in a changing forest |
| [[DS-19.05]] | Directed paths, leftist, skew and pairing heaps |
| [[DS-19.06]] | Walls and XOR levels, a three-piece layered tree |

Read .01 first. The booth it introduces appears in every later lesson. The other lessons depend on it and can be read in order.

## When you're stuck on a problem like this

1. **Write what one node must answer.** List the fields, then ask whether a parent can be computed from two children.
2. **Write what one update does to a node.** If it needs the items themselves, there is no memo.
3. **Ask what shrinks.** A rule that halves or collapses values can be done by force with a break test.
4. **Ask whether order matters.** If yes, keep both directions when anything is reversed or walked backwards.
5. **Ask what you know in advance.** All queries, all removal times, or nothing.
6. **Ask whether the array moves.** Treap for sequences, link-cut for forests, heaps for queues.
7. **Check the persistence rule.** If old versions can be branched, only worst-case bounds count.
8. **Write the brute force first.** A plain loop is the only reliable judge of composed tags.

## Cheat card

| You want | You write |
|---|---|
| Affine tag | `then(old, new)`; update `sq` before `sum` |
| Sum of squares | `a²·sq + 2ab·sum + b²·len` |
| Range mod | skip if largest `< m`; else go down |
| Persistence | copy the node, then edit the copy |
| Reversal | swap `fwd`, `bwd` and the children |
| Mo with time | sort by block of `l`, block of `r`, `t`; block `n^(2/3)` |
| Time tree | items on lifetime nodes; pass the table by value |
| Path in a link-cut tree | `make_root(u)`, check root, `access(v)` |
| Heavy-light, ordered | `u` side upward table, `v` side prepends |
| Leftist merge | smaller root; merge right; keep `npl(left) ≥ npl(right)` |
| Skew merge | same, always swap |
| Pairing pop | pair left to right, fold right to left |
| Disjoint sparse query | level = highest bit of `l^r` |

**Costs.** Lazy and time trees `O(log n)` per step. Beats and skew amortised. Disjoint sparse `O(1)` per query after `O(n log n)`.

**The three most common bugs.** Composing in the wrong order. Updating a card in the wrong field order. Forgetting to push before reading.

### Practice assignment · Six problems

Six original tasks, one per lesson. Task 01 is open. Solve the others with the lesson closed, then compare. Each has starter files and a local checker in the practice folder. Run `node check.mjs 01` there.

#### 01 · Spread of the price file

A price list has `n` entries. `1 l r a b` changes each price `x` in positions `l..r` to `a·x + b`. `2 l r` asks for the sum of the squares in positions `l..r`, modulo 998244353. Positions start at 0 and ranges include both ends. Input `n q`, the prices, then the lines. `n, q ≤ 100,000`, all numbers below 998244353.

```input
4 4
2 5 1 4
2 0 3
1 0 1 3 1
2 0 3
2 1 2
```

```output
46
322
257
```

The first answer is 4 + 25 + 1 + 16 = 46. Prices 0 and 1 then become 7 and 16, giving 322 for everything and 257 for positions 1..2.

<details class="answer">
<summary>Hint</summary>

Keep `sum` and `sq`, and update `sq` first. See [[DS-19.01]].

</details>

<details>
<summary>02 · Cooling tanks</summary>

Tanks hold whole numbers. `1 l r` changes each value in positions `l..r` to its square root, rounded down. `2 i v` sets tank `i` to `v`. `3 l r` asks for the sum. Positions start at 0. Input `n q`, the values, then the lines. `n, q ≤ 100,000`, values up to 10^9.

```input
4 5
16 80 3 1
3 0 3
1 0 2
3 0 3
2 3 50
3 1 3
```

```output
100
14
59
```

The tanks first total 100. Cooling positions 0..2 leaves 4, 8 and 1, so the total is 14. After refilling tank 3 with 50, positions 1..3 hold 59.

<details class="answer">
<summary>Hint</summary>

Which values never change again? See [[DS-19.02]].

</details>
</details>

<details>
<summary>03 · Ridge walk</summary>

A path is a list of height changes. `1 l r` reverses the changes in positions `l..r`. `2 l r` starts at height 0, walks changes `l..r`, and asks the highest height reached, counting the start. Positions start at 0. Input `n q`, the changes, then the lines. `n, q ≤ 100,000`, changes from −10^9 to 10^9.

```input
5 4
3 -5 4 2 -1
2 0 4
1 0 2
2 0 4
2 2 4
```

```output
4
4
5
```

Starting from 0, the heights are 3, −2, 2, 4, 3, so the answer is 4. After reversing positions 0..2 the changes are 4, −5, 3, 2, −1, and the answer is still 4. Positions 2..4 give 3, 5, 4, so 5.

<details class="answer">
<summary>Hint</summary>

Keep the best front climb and the best back climb. See [[DS-19.03]].

</details>
</details>

<details>
<summary>04 · Expiring vouchers</summary>

`1 v` adds a voucher worth `v`, numbered 1, 2, 3 and so on. `2 id` expires voucher `id`. `3 s` asks whether some current vouchers total exactly `s`. The empty set totals 0. Input `q`, then the lines. `q ≤ 4,000`, `v, s ≤ 5,000`, at most 1,000 vouchers.

```input
8
1 3
1 5
3 8
2 1
3 8
3 5
1 4
3 9
```

```output
YES
NO
YES
YES
```

With 3 and 5 present, 8 is possible. After voucher 1 expires, 8 is not, but 5 is. Adding 4 makes 9 possible.

<details class="answer">
<summary>Hint</summary>

A `bitset` row can gain a voucher with one shift. See [[DS-19.04]].

</details>
</details>

<details>
<summary>05 · Clinic queues</summary>

`k` queues start empty. `1 h x` adds a patient with number `x`. `2 h g` moves queue `g` into queue `h`. `3 h d` adds `d` to every number in queue `h`. `4 h x` removes everyone below `x` and prints how many left. Input `k q`, then the lines. `k, q ≤ 100,000`, numbers up to 10^9.

```input
3 9
1 1 7
1 1 2
1 2 9
3 1 10
2 1 2
4 1 10
4 1 15
3 1 1
4 1 100
```

```output
1
1
1
```

Queue 1 holds 7 and 2, then 17 and 12, and then also 9 from queue 2. Only 9 is below 10. Only 12 is below 15. After adding 1, the last patient has 18 and leaves below 100.

<details class="answer">
<summary>Hint</summary>

Pop while the smallest is below `x`. Each patient leaves once. See [[DS-19.05]].

</details>
</details>

<details>
<summary>06 · Lift stations</summary>

Station `i` turns floor `x` into `min(hi, max(lo, x + add))`. Stations never change. Each question `l r x` asks the floor after stations `l` to `r`. Stations start at 1. Input `n q`, the stations, then the questions. `n, q ≤ 100,000`, other numbers from −10^9 to 10^9.

```input
3 4
5 0 10
-3 2 8
4 -100 9
1 1 2
1 2 2
1 3 7
3 3 100
```

```output
7
4
9
9
```

From floor 2, station 1 gives 7. Stations 1 and 2 give 4. Stations 1 to 3 from floor 7 give 9. Station 3 alone takes floor 100 to 9.

<details class="answer">
<summary>Hint</summary>

Two stations in a row are one station of the same shape. Work out its three numbers. See [[DS-19.06]].

</details>
</details>

### Where to return if you get stuck

| If this went wrong | Go back to |
|---|---|
| Squares drift after a change | [[DS-19.01]] |
| Cooling is too slow or a refilled tank is ignored | [[DS-19.02]] |
| Answers flip after a reversal | [[DS-19.03]] |
| An expired voucher still counts | [[DS-19.04]] |
| Queues lose patients after a join or a raise | [[DS-19.05]] |
| Range answers are wrong only for long stretches | [[DS-19.06]] |

### Book shelf

| Book | Where | What to read |
|---|---|---|
| CLRS | [[book:CLRS:633\|§17.1 (ch. 17)]] | Order statistics by subtree size |
| CLRS | [[book:CLRS:640\|§17.2]] | How to augment a data structure |
| CLRS | [[book:CLRS:644\|§17.3]] | Interval trees, a second augmentation |
| CLRS | [[book:CLRS:653\|Problems 17-1, 17-2]] | Exercises worth doing: maximum overlap and Josephus |

Beyond CLRS chapter 17, no book in the shelf covers these patterns in one place. The earlier topics hold the detailed sources. Lessons .05 and .06 are marked **no book source**.
