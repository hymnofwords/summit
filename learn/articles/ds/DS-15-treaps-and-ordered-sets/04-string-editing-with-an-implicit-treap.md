---
id: DS-15.04
title: "String editing with an implicit treap"
level: L6
hard: true
prereqs: [DS-15.02]
cues: ["string editing operations", "cut a substring and paste it", "insert text in the middle", "delete a substring many times", "reverse a substring", "text editor simulation", "rope data structure", "print substring after edits"]
---

> [!story] The collaborative script
> A theatre group writes a play in one long string of 200,000 characters. All week they send commands: insert a line at position 5,000, delete twenty characters, move a speech from act two to act one, reverse a palindrome they are testing, show me characters 800 to 860.
>
> With `std::string`, one insertion near the start shifts the whole tail. 100,000 insertions can move 2 · 10^10 characters.

The treap of the last lesson already cuts and glues sequences. What does a text editor need on top?

### The picture: film on the editing table

> [!picture] Cutting and splicing film
> An editor of old films holds strips of frames. To move a scene, they cut before it and after it, lift the strip, and splice it in elsewhere. No frame is redrawn. To insert new footage, they splice a whole new strip into a cut.
>
> | In the cutting room | In the editor |
> |---|---|
> | the reel | the treap of characters |
> | one frame | one node with one character |
> | cutting at a point | `split(root, pos)` |
> | splicing strips | `merge` |
> | new footage, spliced in one go | `build(s)`, then two merges |
> | a strip held in your hand | the root returned by `cut` |
>
> **Where the picture breaks:** a strip cannot be in two places. You may not splice the same piece into two reels, because both would share the same nodes.

> [!picture] A second view: the skyline for building
> To make a new strip from a string, imagine drawing a skyline from left to right. Each new building has a height, its ticket (small means tall). Buildings shorter than the new one are tucked under it on its left. A taller one to the left takes the newcomer under its right side.
>
> | On the skyline | In `build` |
> |---|---|
> | the buildings still visible from the right | the stack `spine` |
> | a shorter building hidden by the newcomer | popped, it becomes the left child |
> | the last taller building | gets the newcomer as right child |
> | a building that can no longer change | `pull` it |
>
> **Where the picture breaks:** skylines only show outlines. The stack stores whole subtrees hanging below each visible roof.

![The text milestone cut into mile and stone, then glued in the other order to give stonemile.](img/04.svg)

### The idea in plain words

Store one character per node in an implicit treap. Every editor command is then a few splits and merges. Printing a range means cutting it out, walking it in order, and putting it back.

### A tiny example by hand

> [!pause] Predict first
> The buffer is `stone`. Insert `mile` at position 0. Then move the first four characters to the end. What is the text?
>
> <details class="answer">
> <summary>Cut, then paste into what remains</summary>
>
> The buffer becomes `milestone`. Removing `mile` leaves `stone`, and pasting at the end gives `stonemile`.
>
> </details>

{{trace: DS-15/04.trace.md}}

Each row is one command. Length changes only for insert and delete.

### The precise version

Positions are 0-indexed. A command names a start `pos` and a **length** `len`. This avoids off-by-one trouble with empty ranges.

- `insert(pos, s)`: split at `pos`, build a treap of `s`, merge the three.
- `cut(pos, len)`: split at `pos`, split the rest at `len`, merge the outer two, return the middle root.
- `paste(pos, piece)`: split at `pos` and merge the piece between.
- `move`: `cut`, then `paste` at a position counted **after** the cut.
- `read(pos, len)`: cut, walk the piece, paste it back.

### Building in linear time

Merging one character at a time costs `O(n log n)`. A stack does it in `O(n)`. The stack holds the **right spine**: the root and each right child below it. A new character goes at the far right, so only the spine can change.

```pseudo
for each character c:
    v = new node
    below = nothing
    while stack top has a larger ticket than v:
        below = pop; recompute below
    left(v) = below
    if stack not empty: right(top) = v
    push v
pop everything, recomputing each; the last popped is the root
```

**Why it is linear.** Every node is pushed once and popped once. The loop runs at most `2n` times in total.

**Why the order is right.** The popped nodes all come earlier in the string, so they belong on the left of `v`. The node left on top has a smaller ticket, so `v` hangs below it on the right.

### A second tiny example: the stack at work

Build `plan` with tickets 40, 20, 30, 10. Before reading the table, guess which letter ends up at the top.

{{trace: DS-15/07.trace.md}}

The letter `n` has the smallest ticket, so it pops everything. When several letters are popped, only the last becomes its direct left child, here the old root `l`. The finished tree has `n` on top, `l` below it on the left, and `p` and `a` under `l`. Reading left, node, right gives `plan`.

Notice what a pop means. The popped letter can never gain another child, because later letters go further right than `v`. That is the moment its size is final.

### Why it works

> [!why] A piece is a treap of its own
> After a split, each part is a valid treap of a contiguous stretch. Merge of two valid treaps is valid. So any sequence of cuts and pastes keeps a legal treap.

**Order is preserved.** `split` returns the first `k` characters and the rest, in order. `merge(a, b)` gives `a` followed by `b`. So `cut` then `paste` changes the order exactly as film splicing would.

**Read does no harm.** `read` cuts out a piece and pastes it at the same position. The sequence is the same as before. Only the shape of the tree may differ.

**Check.** In the trace, `paste them at the end` produced `stonemile`. The five letters of `stone` kept their order.

> [!pause] One quick question
> Why may `read` change the tree's shape but not its text?
>
> <details class="answer">
> <summary>Order is the promise</summary>
>
> Merge picks roots by ticket, and tickets are fixed. It restores the same in-order sequence, whatever links it used.
>
> </details>

### What it costs

Each command costs `O(log n)` plus the size of what it creates or prints: `O(len)` for `build` and `read`. A node takes a character, a ticket, a size, two links and a flag, about 24 bytes. A 200,000-character buffer is about 5 MB. A `std::string` needs 200,000 bytes, so the treap pays about twenty-four times more memory for fast edits.

Deleted pieces stay in the node pool. That is fine when the total number of inserted characters is bounded, as in most problems. A long-running editor would keep a free list.

### The code

{{code: DS-15/editor.hpp region=build}}

`below` tracks the last node popped, which becomes `v`'s left child. Nodes popped here get no more children, so their size is final.

{{code: DS-15/editor.hpp region=commands}}

`append` pushes before it descends, so flagged pieces print in the right order. `reverse` flags only the cut piece, as in [[DS-15.02]].

### Example problem E1: the label maker

> A label starts as a word. Commands: copy a stretch and add the copy at the end; delete a stretch; reverse a stretch. After all commands, print the label.

The delete and reverse commands are direct. Copying is different: the piece is needed twice, and one strip cannot be in two places.

The simplest answer is `read` followed by `insert`. It costs `O(len)`, which is fine when the total copied length is bounded. The label `tea`, copy `0..1` to the end, gives `teate`. Reverse the last three letters, `ate`, to get `teeta`.

If copies can be huge, you need **persistence**: copy only the nodes you change, as in [[DS-13.01]]. That is a bigger topic. One warning: copied nodes share tickets. Some codes therefore choose the root by subtree size at random instead.

### A second example: scroll to a character

"What is the character at position `p`?" needs no cut. Walk down as in `kth`: push, compare with the left size, and turn. It is `O(log n)`.

### Variant: the library rope

g++ also ships a rope container in `ext/rope`. It stores text in shared chunks, so copying a substring is cheap.

{{code: DS-15/snips.cpp region=rope}}

It prints `housetree`. It is handy for plain copy and paste, but it has no reverse and no aggregate queries. Learn the treap first.

Read the finished word aloud once more; both ways must agree.

### Where the picture breaks

Film strips are pieces of one frame after another. A treap piece is a tree, so "the first frame of the strip" takes a walk down. And a splice in the cutting room is permanent. Here, `read` cuts and splices back thousands of times with no harm.

### Mistakes and misconceptions

> [!watch] Using the old index after a cut
> In `abcdef`, you want `ab` just before `e`, which was at index 4. Pasting at 4 gives `cdefab`. After the cut, `e` sits at index 2, and pasting at 2 gives `cdabef`.

> [!watch] Forgetting to paste back
> Print 2 characters from position 1 of `abcdef`. It prints `bc` correctly. But a `read` that skips the paste leaves the buffer as `adef`.

> [!watch] Passing a right end where a length is wanted
> Reverse 2 characters from position 2 of `abcdef`: `abdcef`. Passing `pos + len` as the length gives `abfedc`.

> [!watch] Not finishing the sizes in build
> Pop the leftover stack without `pull`, and the buffer `abcdef` reports size 1. The text still prints, so the bug hides until the first split.

> [!watch] Never popping the stack
> If `build` never pops, each character hangs right of the one before. For 1,000 letters the height is 1,000. With popping, 100,000 letters gave height 39.

> [!watch] Pasting one piece twice
> Cut `ab` from `abcd`, then paste it twice. The program reports size 6 and shares the nodes between two places. Later edits can corrupt the text. Copy the characters instead.

> [!watch] Trusting an index past the end
> Insert `z` at position 100 of `abc`. The program prints `abcz` without complaint, because split gives the whole tree as the first part. Validate positions in your own code.

> [!booknote] Where the books stop
> [[book:GCP:284|GCP §15.3]] shows cut, paste and reversal on arrays, and uses a word as its example. Building from a stack, and persistence, are extra material here.

### Check yourself

**1. Compute.** Buffer `abcde`, `cut(1, 3)`. What remains, and what is in the hand?

<details class="answer">
<summary>Three letters from index 1</summary>

`ae` remains, and the piece in the hand is `bcd`: three characters, beginning at position 1.

</details>

**2. Predict.** Then `paste(2, piece)`.

<details class="answer">
<summary>Position 2 of what remains</summary>

`aebcd`. Position 2 is the end of `ae`, so the piece is attached there.

</details>

**3. True or false.** `read` is `O(1)`.

<details class="answer">
<summary>Count the output</summary>

False. It must visit every printed character, plus `O(log n)` for the cuts.

</details>

**4. What changes if** a command converts a stretch to upper case?

<details class="answer">
<summary>A second lazy note</summary>

Add a lazy flag "make upper case", applied to the character and passed to children in `push`. Reverse and upper case commute, so their order does not matter.

</details>

**5. Explain it back.** Why does `build` take `O(n)`?

<details class="answer">
<summary>Count pushes and pops</summary>

Each node enters and leaves the stack at most once.

</details>

**6. Which technique?** Many inserts at the end only, and random reads.

<details class="answer">
<summary>What never changes position?</summary>

A plain `std::string`. Appending at the end does not move anything, and reading is direct.

</details>

**7. Find the bug.** `move` is written as `paste(to, cut(pos, len))`, and `to` is read as a position of the original string.

<details class="answer">
<summary>Positions after the cut</summary>

If `to > pos`, subtract `len`, after checking that `to` is not inside the moved block.

</details>

### Change one thing

Add "count the vowels in positions `l` to `r`". Store `vowels` per node, recompute it in `pull`, and read it from the cut-out root. Reversal needs no change. Now ask for "the number of places where two equal letters touch". Each node must keep its first letter, last letter and count, and reversal must swap first and last. That is the report card idea of [[DS-08.02]].

**Book shelf for this lesson.** [[book:GCP:284|GCP §15.3, splitting and merging arrays (p. 276 printed)]] · [[book:CLRS:640|CLRS §17.2 (PDF 640)]].
