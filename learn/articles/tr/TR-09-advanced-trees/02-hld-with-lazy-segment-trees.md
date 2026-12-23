---
id: TR-09.02
title: "HLD with lazy segment trees"
level: L7
hard: true
prereqs: [TR-09.01]
cues: ["HLD with lazy segment trees"]
---

> [!story]
> A network supports three path operations: assign every vertex along a path to x, add d to every vertex along a path, and query the total. Standard lazy range addition cannot represent a replacement, because a replacement discards earlier values. Heavy-light decomposition already produces the necessary intervals. The harder part is composing assignment and addition tags in the correct time order.

### The picture

> [!picture]
> Imagine a ledger of budget entries. A manager can issue a replacement instruction setting every entry in a block to five, followed by a supplement of three. The result is eight per entry. If the supplement happened before the replacement, the result would be five. Record pending instructions in chronological effect, rather than treating them all as interchangeable.
>
> | In the situation | In the method |
> |---|---|
> | Replacement instruction | Assignment tag |
> | Supplement instruction | Addition tag |
> | A block's current aggregate | Segment sum |
> | Combined instruction | Function composition in update order |

![A later assignment discards old tags, while a later addition augments the pending effect.](img/02.svg)

### The idea in plain words

Heavy-light decomposition already solves the structural problem. It turns a vertex path into logarithmically many half-open array intervals. Any range data structure that implements our desired operations can process those intervals.

A lazy segment tree stores pending operations over whole intervals. For range addition alone, two tags combine by addition. For assignment plus addition, the chronological order matters. Replacing a value discards everything that happened before that replacement. A later addition changes the replacement value or increases an existing pending addition.

We can represent a pending operation by three fields. A Boolean says whether the operation starts by assigning a fixed value. The value field stores that assignment. The add field stores an addition that happens afterwards.

A new assignment discards the older tag. A new addition preserves whether the older tag had an assignment and increases its add field. This representation describes every sequence of the two allowed operations.

### A tiny example by hand

Use the eight-vertex tree from TR-07 and initially give every vertex value zero. Heavy-first array order is [0,1,3,5,4,2,6,7].

Assign value five along path 4 to 7. Its three intervals are [4,5), [5,8), [0,2). After the update, the flattened array is [5,5,0,0,5,5,5,5]. The path sum is thirty.

Add three along path 3 to 4. This route contains vertices 3,1,4. Their positions are 2,1,4. The new array is [5,8,3,0,8,5,5,5]. Path 4 to 7 still contains six vertices, of which 1 and 4 gained three, so its sum becomes 36.

Now assign -2 along path 1 to 3. Their positions are one and two in the same chain. The array becomes [5,-2,-2,0,8,5,5,5]. Path 4 to 7 includes vertex 1 but excludes vertex 3, so its sum decreases by ten to 26.

| Operation | Array in heavy-first order |
|---|---|
| Start | 0,0,0,0,0,0,0,0 |
| Assign 5 on path 4-7 | 5,5,0,0,5,5,5,5 |
| Add 3 on path 3-4 | 5,8,3,0,8,5,5,5 |
| Assign -2 on path 1-3 | 5,-2,-2,0,8,5,5,5 |

> [!pause] What would happen if the final assignment were accidentally implemented as an addition of -2?

Vertices 1 and 3 would become six and one. Their values are required to become -2 regardless of earlier values. The path sum would be wrong.

### The precise version

Represent a tag f by fields set, value and add. Its action on a single old value x is f(x)=value+add if set=true. If set=false, its action is x+add. The identity tag has set=false and add=0.

To compose old with next in time order, the combined tag must represent next(old(x)). If next.set is true, it ignores its argument and the result is next. Otherwise next adds next.add to its argument. Keep old's assignment flag and value, and increase old.add by next.add.

For a segment node covering [l,r), applying f affects r-l entries. When f.set=true, replace the node sum by f.value*(r-l). Then increase its sum by f.add*(r-l). Update its lazy tag with compose_tag(older_pending,f).

Before accessing its children for a partial overlap, push the parent's pending tag to each child with the same apply routine. Clear the parent tag afterward. Updates recompute the parent sum from child sums after recursion.

To modify a tree path, use the HLD callback and apply the tag to every emitted interval. For an assignment command use Tag{true,x,0}. For an addition command use Tag{false,0,d}. A path sum queries all emitted intervals and adds their results.

### Why tag composition is correct

Consider old and next acting on an arbitrary initial value x. If next.set is true, next(old(x)) equals next.value+next.add, independent of old(x). Returning next exactly represents that function.

Otherwise next adds next.add. If old.set is true, old(x)=old.value+old.add. Applying next gives old.value+old.add+next.add. The combined tag preserves the assignment and increases add accordingly.

If neither old nor next assigns, the effect is x+old.add+next.add. Keeping set=false and adding the two additions again represents the correct function.

These cases cover every combination of two tags. The composed tag describes their chronological effect for every possible old value, so further compositions are correct by induction.

> [!picture]
> Think of each tag as a small instruction card that either replaces an input or adjusts it. Stack a new card after the old card in execution order. A replacement card can discard the entire preceding stack.
>
> | New instruction | How to simplify the stack |
> |---|---|
> | Assign x | Replace older pending instructions |
> | Add d | Keep previous instructions and increase the final addition |

For segment sums, a tag acts uniformly on every entry. If it assigns, the old total is discarded and replaced by the same value times the segment length. The addition part then increases the total by its value times length. If it does not assign, only the addition changes the total.

When pushing a tag, both child segments receive that same pending effect. Their lengths partition the parent's length, so the child sums combine to the parent sum. Clearing the parent tag avoids repeating the action. Partial operations push first so they operate on the latest values.

Finally, HLD intervals partition a vertex path, as established in [[TR-07.04]]. Applying a replacement or addition to each disjoint piece gives the requested effect at every vertex once. Summing the segment totals gives the correct total.

> [!pause] A parent has a pending assignment to two followed by addition three
> One child already has older pending addition seven. When the parent pushes, what effect should survive at that child?

The newer parent tag assigns two then adds three, giving five regardless of the older addition. Composition discards the child's previous tag.

### What it costs

The tag operations take constant time and storage. A segment node stores its sum and one Tag. Range assignment, addition and sum each take O(log n) time. A path emits O(log n) intervals, so the full path operations take O(log^2 n).

The segment arrays use O(n) storage, with 4n slots for sums and 4n tags in this implementation. A Tag includes two 64-bit integers plus a Boolean and alignment padding. This is more memory per node than a single lazy addition integer, but still linear.

Values and additions use long long. With n,q<=200,000 and absolute assignment values or deltas at most one million, a single vertex's magnitude can be at most about 200 billion after repeated additions. A path total is at most about 40 quadrillion, well within signed 64-bit range. Greater bounds may require wider arithmetic.

### C++20 code

{{code: TR-09/advanced.hpp region=tags}}

Composition receives the older pending tag and the newer tag. The return value applies the older effect first, followed by the newer effect. The if next.set branch captures the replacement rule. Otherwise adding next.add is sufficient irrespective of old.set.

{{code: TR-09/advanced.hpp region=lazy}}

The segment tree starts with zero values, the initial condition for this exercise. In apply, the assignment branch replaces sum before the addition part updates it. Then compose_tag records the correct pending effect for descendants.

Push has an identity check. A zero assignment is not identity, so it must be propagated when set=true even if value and add are zero. Query handles disjoint regions with zero and pushes only when splitting a covered portion. Update pulls after recursion.

{{code: TR-09/advanced.hpp region=advanced_path}}

The tree wrapper holds the earlier HLD and the new lazy segment structure. The update method accepts a Tag directly. The path callback sends it into each extracted interval. This reuses the previous topic's tested position and path logic while extending the update algebra.

### Example problem E1

A power network starts with zero load at every junction. Command set assigns a load x to every junction on a specified path. Command add increases those loads by d. Command sum asks for total load on a path.

Read the tree and construct HLD and AdvancedPath. On set, call update with a tag whose set field is true and value is x. On add, pass a tag with set=false and add=d. Query uses the existing sum method.

Test a chain of four vertices. Assign five from 0 to 3. The full sum is twenty. Add two from 1 to 2, giving [5,7,7,5], total 24. Assign zero from 2 to 3, giving [5,7,0,0], total twelve. Add -1 from 3 to 3, giving [5,7,0,-1]. Query from 0 to 3 now returns eleven.

This tests full-range assignment, a partial addition beneath a pending assignment, a zero assignment and a single-vertex update. A program using zero as a sentinel for no assignment would fail when assigning zero to the last two vertices.

Consider a second sequence: add four to every vertex, then assign all vertices to three. The final value must be three, not seven. Reverse these operations and the final value must be seven. This distinguishes composition order directly.

### Extensions to other aggregates

For maximum values, a full assignment sets the segment maximum to the assigned value, while a uniform addition increases it by d. The same tag composition applies. For minimum values, the same reasoning holds.

For sums with affine updates x -> a*x+b, the tag can represent the pair (a,b). Composition of x -> a1*x+b1 followed by x -> a2*x+b2 gives a2*a1*x+a2*b1+b2. Assignment corresponds to a=0 and addition to a=1. This generalisation is useful for modular arithmetic tasks but needs its own numeric-range analysis.

Some operations such as reversing a sequence depend on the order of elements and are not handled by this sum-only lazy structure. The HLD interval decomposition stays valid, but the range tree and path reconstruction must support the requested semantics.



### Where the picture breaks

The instruction-card analogy assumes every operation acts uniformly on each element. A per-position varying update would require a richer tag and aggregate. Assignment plus addition can be compressed into these three fields because their composition stays within the same family of functions.

### Mistakes and misconceptions

> [!watch] Adding the assignment to the old sum
> A segment of length 2 has the sum 8. After "set to 5" the sum is `2 · 5 = 10`, not `8 + 10 = 18`. An assignment forgets the past. Replace the sum, and add only later additions.

> [!watch] Combining the notes in the wrong order
> First "set to 5", then "add 3": 8. The other way round: 5. If the new note is applied **before** the old one, the example gives 5. Read the combination as "new after old", and test it with exactly these two.

> [!watch] Using 0 for "no assignment"
> "Set to 0" is a legal order. If 0 also means "nothing to do", the order is ignored when it is pushed down, and the old values stay. Keep a separate flag: set or not set.

> [!watch] Losing an addition behind an assignment
> First "set to 5", then "add 3": the value is 8. If the waiting assignment swallows the addition, 5 remains. The combined tag is (set, 5, plus 3). An addition is thrown away only when a **new** assignment comes.

> [!watch] Forgetting the length of the segment
> Four vertices are set to 5. Their sum is 20, but the node gets 5. A question for a single vertex is still right, one for the whole path is not. Multiply by the number of places.

> [!watch] Pushing without clearing
> The note +3 goes to both children and stays in the parent. At the next visit it goes down again, and the values are 3 too large. Ask the same question twice: if the answers differ, this is the reason.

> [!watch] One range between the two ends of a path
> In the order `0 1 3 5 4 2 6 7` vertex 4 stands at place 4 and vertex 7 at place 7. The range between them holds 4, 2, 6, 7, but the path also passes 1 and 0. A path consists of several pieces. Let the chain walk deliver them, and update each one.

### Check yourself

What is the identity tag?

<details class="answer">
<summary>No assignment and no change.</summary>

`set = false, add = 0`: it changes nothing, whatever it is combined with.

</details>

Compose add 3 then assign 7.

<details class="answer">
<summary>Which instruction discards the previous one?</summary>

Only the assignment to 7 remains, because it overwrites everything before.

</details>

Compose assign 7 then add -2.

<details class="answer">
<summary>Keep the assignment followed by addition.</summary>

The same as assigning 5: `7 - 2`.

</details>

What is the sum after assigning a length-six segment to -3?

<details class="answer">
<summary>Multiply by length.</summary>

-18: `6 · (-3)`. The old values do not matter.

</details>

Why must a zero assignment be distinguishable from identity?

<details class="answer">
<summary>Zero replacement still changes values.</summary>

"Nothing to do" keeps the old values, "set to 0" destroys them. If both are stored as 0, one of them is executed wrongly. Use a flag or an impossible value for "nothing".

</details>

Why does pushing a tag need composition at each child?

<details class="answer">
<summary>The child may have older pending updates.</summary>

The child may still hold an older note of its own. The parent's note is newer and acts after it. Overwriting would lose the old one, so both must be combined in this order.

</details>

What is the path-operation complexity?

<details class="answer">
<summary>Count chain pieces and segment cost.</summary>

`O(log² n)`: at most about `log n` chains, and one tree operation of `log n` steps for each.

</details>

### Change one thing

On a four-vertex chain, add two to every vertex and then assign the entire path to -1. The final total is -4. Reversing the two operations produces value one per vertex and total four. Use this pair of tests to verify tag order.

### Variants and extensions

If assignment and addition need to be applied to edges, use the edge-mode intervals from the previous topic and store incoming-edge values at deeper endpoints. For modulo affine operations, calculate composition and aggregate effects in the ring required by the problem.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: TR-09/02.trace.md}}

### Quick recap

Treat pending tags as functions in chronological order. A newer assignment discards older effects; a newer addition augments them. Apply composed tags over the HLD intervals and maintain segment sums with length-aware updates.
