---
id: DS-09.03
title: "Range assign combined with add (composing updates)"
level: L5
hard: false
prereqs: [DS-09.02]
cues: ["set every element in a range to x and add v to a range", "range assignment with range addition", "combine two lazy tags", "which tag wins", "composition order of lazy updates"]
---

> [!story] Head office changes its mind
> The office now sends two kinds of bulk message. "Add 3 to desks 4 to 7" gives a bonus. "Set desks 2 to 7 to 10" resets the target figure for a whole floor. They arrive in any order, mixed with questions about totals and minimums.
>
> A node can now receive a second note while a first is still waiting on its door. With only additions, two notes add up. But "set to 10" and "add 3" do not add up, and the order matters. Set then add gives 13. Add then set gives 10. The tree must turn any pile of notes into **one** note without changing its meaning.

The natural first attempt is to keep two tags per node, one for "set" and one for "add", and apply "set" first and then "add". That fails the moment a new "set" arrives, because the old "add" is still waiting and would be applied after it. The fix is a rule for which note survives, and it takes a few lines.

### The picture: rewriting the note on the door

> [!picture] One sticky note that says both things
> Imagine a manager who refuses to leave more than one note on the door. Each note has two lines: **first** set everyone to some value, **then** add some amount. Either line may be blank.
>
> A new "add 2" arrives. The manager adds 2 to the second line. A new "set 4" arrives. The manager writes a fresh note: set 4, add nothing. Whatever was on the old note no longer matters, because everyone's number is about to be replaced.
>
> | In the office | In the tree |
> |---|---|
> | The first line, "set to x" | `sets` flag and `value` |
> | The second line, "then add y" | `add` |
> | A blank note | The identity tag |
> | Rewriting the old note with a new message | **Composition** of two tags |
> | A reset wipes the old text | A newer assignment discards everything older |

**Where the picture breaks.** A manager can read the old note and think about it. In code, the rule must work for every pair of notes without looking at the team. The blank note must also be told apart from "set everyone to 0", which is a real instruction.

### The idea in plain words

A lazy tag is a promise to change every element in a block. Two promises made one after another are still one promise. Find a form that every pile of promises can be written in. Here the form is "maybe set to x, then add y". Then only two things remain to define: how a node's summary reacts to a tag, and how a new tag merges with an old one.

### Composing two notes by hand

Write `older then newer` for two notes arriving in that order. There are four cases.

{{trace: DS-09/03.trace.md}}

The first table lists them. Two additions pile up. A set after anything wipes out the past. An add after a set stays behind the set, on the second line of the note.

![Each pair of notes, the older one and the newer one, becomes a single note.](img/03.svg)

The second table runs four messages on the office. Watch the note on node 3, the block of desks 4 to 7. It holds "add 3" after the first message. The next message sets desks 2 to 7, which covers node 3 completely, so the note becomes "set 10" and the addition disappears. After "add 2 to [4, 7]" the note reads "set 10, then add 2". The last message sets only desk 5, so it must go inside node 3. The note is pushed to the two children first, and node 3 is left with nothing.

Check one row by hand. After the third message the array is 4, 7, 10, 10, 12, 12, 12, 12. That sums to 79, which matches the table.

> [!pause] Recap: two notes make one note
> What is "set 5" followed by "set 5, then add 1"?

<details class="answer">
<summary>Answer</summary>

A newer set wipes the older note, so the result is "set 5, then add 1".

</details>

### The precise version

A tag is a triple (s, x, y). The flag s says whether there is an assignment. If s is true, every element becomes x + y. If s is false, every element gains y. The identity tag is (false, 0, 0).

**Composition** takes a new tag N and an old tag O and returns the tag that means "apply O, then N":

- If N assigns, return N.
- Otherwise return O with N's addition added to its own.

**Mapping** applies a tag to a summary (sum, min, length):

- If the tag assigns, the sum becomes x·len and the minimum becomes x.
- Then add y·len to the sum and y to the minimum.

The two functions must agree: applying composed tags to a summary must equal applying the old one and then the new one. That is the property you check when you write any lazy tree.

{{code: DS-09/assign_add.hpp region=tag}}

The update functions use the two primitives exactly as before: `apply` changes this node and stores the composed tag, `push` hands it to the children.

{{code: DS-09/assign_add.hpp region=apply}}

{{code: DS-09/assign_add.hpp region=ops}}

### A second example: a note meets a partial update

The trace above reads notes from the outside. Follow one through by hand on four desks holding 1, 2, 3 and 4. The root covers all four, nodes 2 and 3 cover two desks each, and the leaves are nodes 4 to 7.

**Message 1: set desks 0..3 to 5.** The root is fully covered. It stores the note "set 5", and its sum becomes 20. Nothing below it changes yet, so nodes 2 and 3 still say 3 and 7.

**Message 2: add 3 to desks 1..2.** The root is only partly covered, so it pushes first. Nodes 2 and 3 each receive "set 5" and each show sum 10. The root's note is cleared.

The walk goes into node 2. It is partly covered too, so node 2 pushes "set 5" to leaves 4 and 5, which now hold 5. Only leaf 5, desk 1, is in the range. It receives "add 3" and holds 8. Node 2 recomputes to 13. The right side mirrors this: leaf 6 becomes 8, and node 3 recomputes to 13. The root recomputes to 26, which is 5 + 8 + 8 + 5.

**Message 3: add 1 to desks 0..3.** The root takes "add 1" and its sum becomes 30. It does not touch anything below.

**Question: what is desk 0?** The root pushes "add 1". Node 2 goes from 13 to 15 and keeps "add 1". The walk enters node 2, which pushes to its leaves: desk 0 becomes 6 and desk 1 becomes 9. The answer is 6.

Notice what the old "set 5" did in message 2. It reached the leaves before "add 3" did. If `push` had come after the recursive call, the set would have wiped out the new addition and desk 1 would read 5.

### Why it works

**The reason in one breath:** a pending tag is one function on a block, and composition keeps that one function equal to "all the messages that have not reached the children yet, in the order they arrived".

Say a node holds pending tag O and receives tag N. The children have heard neither. When they are pushed, they should experience O and then N. Composition returns exactly that function:

1. If N assigns x, then whatever O did to the numbers is replaced by x, and N's addition follows. So the result is N alone.
2. If N adds y, and O assigns x then adds z, the result of O then N is x + z + y. That is "assign x, add z + y".
3. If N adds y and O adds z, the total is z + y.

Those cases cover every combination. The node's own summary is updated at the moment the tag arrives, by the mapping rules, so it stays current. The rest of the correctness proof is the one from [[DS-09.02]], with "add v" replaced by "apply the tag". The key property is that a tag can be applied to each half and then combined, with the same result as applying it to the whole. Setting every element to x gives a sum of x·a + x·b = x·(a + b) and a minimum of x. Both agree.

### What it costs

Each node stores two summary numbers and a tag of three fields. A boolean is padded to eight bytes, so a node is about 40 bytes, and 4n nodes for n = 200,000 take about 32 MB. Updates and queries stay **O(log n)**, since composing and applying are constant-time.

Watch the value range. An assignment x with |x| up to 10^9 on 200,000 elements gives a sum of up to 2·10^14. Additions on top can grow beyond that. Use 64-bit and check the statement.

### Example problem E1 · Garage tariffs

A car park has n bays numbered 0 to n − 1. The owner sets a tariff on a stretch of bays, raises a stretch by some amount, or asks two questions about a stretch: the total tariff and the cheapest bay. Bays start at tariff 0.

**Read the verbs.** "Set" is assignment, "raise" is addition. The questions are a sum and a minimum. That is the structure above, with no changes.

**Plan.** Start every leaf at 0. Each request maps to one method: `assign`, `add`, `sum` or `minimum`. A raise could be negative, which is fine.

**A test that catches the ordering bug.** Set bays 0..3 to 10, then raise bays 0..1 by 2, then set bays 1..2 to 4. The bays should read 12, 4, 4, 10. If the old "add 2" were applied after the new set, bay 1 would read 6. Run it and read bay 1.

**If the owner wanted a percentage instead,** such as "multiply by 2", the tag would need a third kind of instruction. Multiply-then-add, `v → b·v + c`, is closed under composition: (v → b₂(b₁v + c₁) + c₂) equals (v → (b₂b₁)v + (b₂c₁ + c₂)). Sums still work with length, but a minimum only survives when b is not negative. That is a reminder to check the summary as well as the tag.

### Where the books differ

> [!booknote] Order in the books
> Laaksonen notes that a tree can support both increasing and assigning, but does not spell out how to merge the two. ACL's documentation writes composition as f∘g, meaning "g first, then f". Our `compose(newer, older)` has the same order. Swapping the arguments is the most common bug when moving between sources.

### Mistakes and misconceptions

> [!watch] Keeping "set" and "add" without a rule
> Applying "set then add" at push time gives 13 for "add 3, then set 10". A new set must clear the old add.

> [!watch] Taking 0 for "no assignment"
> "Set to 0" is a real order. If 0 also means "nothing waiting", the order gets lost at the next push, and the children keep their old values. Store a flag beside the value. Test: set everything to 5, then a part to 0, and ask for the sum.

> [!watch] Composing in the wrong order
> composition(older, newer) puts the old add after the new set. [[DS-09.06]] shows the trace.

> [!watch] Storing the order but not the change
> A node gets "set to 5", and only the note is written. Its own sum still says 10. A question that stops at this node reads the old value. Change the node **and** store the note, in the same step.

> [!watch] Clearing only the flag
> After pushing, "set" is false, but `add = 4` is still there. The next push adds 4 to the children once more. Reset the whole note: flag, value and addition.

> [!watch] Pushing only if something was set
> The note says "nothing set, add 4". With `if (hasSet) push();` it stays above, and the children never learn of the 4. Test: add 4 to everything, then ask for a single place.

> [!watch] Multiplying the minimum by the length
> After "set 4 elements to 5" the sum is 20, but the minimum is 5. The length belongs only to the sum. If the minimum becomes 20, a later question answers with a value that no element has.

### Check yourself

What is "add 4" followed by "set 1"?

<details class="answer">
<summary>Newest set wins</summary>

Set 1. The assignment overwrites what was added before.

</details>

What is "set 1" followed by "add 4"?

<details class="answer">
<summary>Keep both lines</summary>

set 1, then add 4. Every element is 5.

</details>

A node covers 3 elements and gets "set 2, then add 5". What is its sum?

<details class="answer">
<summary>Assign, then add</summary>

(2 + 5)·3 = 21.

</details>

Why is there no problem with `push` when the tag is empty?

<details class="answer">
<summary>Identity</summary>

Composing with the empty tag changes nothing, so skipping it only saves time.

</details>

Why does an assignment make older tags irrelevant?

<details class="answer">
<summary>Replaces values</summary>

It overwrites every element, so nothing earlier can be seen in the result.

</details>

For the multiply-add tag, why must composition be written as a pair?

<details class="answer">
<summary>Closure</summary>

The composite of two such maps is again a map v → b·v + c, so a single pair describes any history.

</details>

In the second trace table, why does node 3 show "nothing" after the last row?

<details class="answer">
<summary>Partial overlap</summary>

Setting desk 5 goes inside node 3, so its tag is pushed to its children and cleared.

</details>

**Change one thing.** In `compose`, swap the two lines so that "add" is applied before "set". Predict the value of the bays in the E1 test, then run it.

### Variants

**Assign only.** If there is no addition, the tag is just a flag and a value. A newer assignment always replaces the older one.

**Set plus add on a maximum tree.** The same tag works with `max` in place of `min`.

**Arbitrary maps.** Any family closed under composition with a matching effect on summaries works. [[DS-09.06]] turns this into a reusable template.

### Quick recap

One tag per node: maybe set, then add. A newer set erases the past; a newer add joins the second line. Composition must mean "old first, then new".
