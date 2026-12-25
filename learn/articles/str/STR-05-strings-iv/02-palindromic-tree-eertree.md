---
id: STR-05.02
title: "Palindromic tree (eertree)"
level: L7
hard: false
prereqs: [STR-05.01]
cues: ["palindromic tree", "eertree", "count distinct palindromes", "count palindromic substrings", "palindrome suffix links", "online palindromes"]
---

> [!story] The collector of mirrored words
> A collector copies a long message one letter at a time and wants a list of every mirrored phrase in it, phrases that read the same backwards, together with how often each turns up.
>
> Checking every stretch of the message is far too slow. The collector notices that a new letter can only finish mirrored phrases at the very end, and that each longer one is a shorter one with the same letter added on both sides.

The **palindromic tree**, or eertree, holds one node for every **different** palindromic substring. A string of length `n` has at most `n` of them besides the empty one, so the whole structure is linear, and it is built letter by letter.

It answers questions such as how many different palindromes there are, how many palindromic substrings in total, and which palindrome ends at each position.

### The picture: wrapping a letter around a smaller piece

> [!picture] Each card is an older card wrapped in one letter
> An edge labelled c goes from a palindrome x to the palindrome cxc.
>
> | For the collector | In the program |
> |---|---|
> | a mirrored phrase | a node |
> | adding one letter on both sides | an edge |
> | the next shorter mirrored ending | the suffix link |
> | the ending just read | `last` |
> | a tally on the card | `count` |

![Every palindrome is its inner palindrome wrapped in one letter.](img/eertree.svg)

### The idea in plain words

There are two starting nodes. One stands for a palindrome of length `-1`, an invented object: wrapping a letter around it gives the single letter, of length 1. The other is the empty string: wrapping it gives a double letter, of length 2.

When letter `c` arrives, we need the longest palindrome ending just before it that is **preceded by** `c`. Start at the longest palindrome suffix and follow suffix links until that condition holds. Wrapping it in `c` gives the new longest palindrome suffix. If that node already exists, nothing new has appeared.

### A tiny example by hand

Read `abba`. After `abb`, the longest palindrome at the end is `bb`.

> [!pause] Before the table: predict
> When the final `a` arrives, which palindrome can be wrapped?

> [!pause] Predict first
> How many different palindromes does `abba` contain?

<details class="answer">
<summary>Then check</summary>

Four: `a`, `b`, `bb` and `abba`. The first and the last letter are the same palindrome.

</details>

{{trace: STR-05/eertree.trace.md}}

`bb`, because the letter just before it is `a`. The new node is `abba`.

### The precise version

A node stores its length, its `next` edges, its suffix link and a count. The link of a node is the longest **proper** palindromic suffix of its palindrome.

To append `c`: let `p` be the first node on the link chain from `last` whose occurrence at the end is preceded by `c`. If `p` has no edge `c`, create a node of length `len(p) + 2`. Its link is the edge `c` of the next node after `p` on the chain that can also be wrapped, or the empty node when the new palindrome has length 1. Set `last` to the node and add one to its count.

At the end, a node's true number of occurrences is its own count plus the counts of all nodes linking to it.

{{code: STR-05/eertree.teach.cpp region=solve}}

Rules to remember:

1. **Two roots:** length `-1` at index 0, empty at index 1, and the first links to itself as far as the loop needs.
2. **The length** `-1` **root always fits,** so the search loop terminates.
3. **Single letters link to the empty node,** never to their own search.
4. **Push counts from newest node to oldest,** since links point to older nodes.

### Why it works

**In one breath.** A palindrome suffix of the new string is the new letter wrapped around a palindrome suffix of the old one, and all of them lie on one link chain.

**In more detail.** Let `cqc` be a palindromic suffix after appending `c`. Then `q` is a palindrome ending just before the new letter, so `q` is a palindromic suffix of the old string. Every palindromic suffix of the old string lies on the link chain from the longest one, so the first one on the chain preceded by `c` gives the longest new suffix.

At most one **new** palindrome appears per letter. Any shorter palindromic suffix of the new longest one `X` is a suffix of `X`, and by mirroring it is also a prefix of `X`, which ends earlier in the string. So it has been seen. Therefore the number of nodes is at most `n` plus the two roots.

**Check on the tiny example.** For `abba` the tree has `a`, `b`, `bb`, `abba`. Occurrences: `a` twice, `b` twice, `bb` once, `abba` once, six palindromic substrings in all. ✓

### What it costs

`O(n)` amortised link steps for a fixed alphabet, `O(n)` nodes, each with 26 edges. For `n = 10^6` that is about 120 MB; use a small map if the alphabet is large or memory is tight.

| method | different palindromes | total palindromic substrings |
|:---|:---|:---|
| check every substring | cubic | cubic |
| Manacher | needs hashing for distinct | linear |
| eertree | linear | linear |

### Example problem E1: mirrored pieces

> **Problem.** For a string, print the number of different palindromic substrings and the number of palindromic substrings counted with repetitions.
>
> Limits: `n ≤ 14` in the tests; `10^6` in contests, so the total needs 64 bits.
>
> Example: `abba` gives `4 6`.

**Plan.** Build the tree, then accumulate counts along links from the newest node down.

**Testing.** Compared with listing every substring, reversing it, and keeping a set.

**Contest version.**

{{code: STR-05/eertree.contest.cpp region=snippet}}

### Worked example: the four steps of abba

**Letter a.** The chain starts at the empty node. The empty palindrome ends at the current position and would need an `a` before itself, which is the letter just read: wrapping length 0 needs two equal letters and there is only one. So we follow the link to the length `-1` root, which always fits. New node `a`, linked to the empty node.

**Letter b.** From `a`: the letter before `a` does not exist. From the empty node: the previous letter is `a`, not `b`. From the root of length `-1`: fits. New node `b`.

**Letter b again.** From `b`: the letter before it is `a`. From the empty node: the previous letter is `b`, so we wrap the empty string and get `bb`. Its link is found by continuing down the chain: the length `-1` root gives `b`.

**Letter a.** From `bb`: the letter before it is `a`, so we get `abba`. Its link: continue from the link of `bb`, which is `b`; `b` is preceded by `b`, not `a`; then the empty node, preceded by `b`; then the root, which gives the node `a`.

### What can be read off the tree

**Longest palindrome ending at each position:** the length of `last` after that letter. From these, the best split of a string into two palindromes, or a dynamic program that splits it into the fewest palindromes, follows.

**Palindromic partitions.** The naive program walks the whole link chain at every position, which can be quadratic on `aaaa...`. The lengths on a chain form `O(log n)` arithmetic progressions; keeping one value per progression, called series links, makes it `O(n log n)`.

**Common palindromes of two strings.** Build one tree, then read the second string after resetting `last`, and keep two counts per node.

### Manacher or eertree

Manacher gives, for every centre, the widest palindrome, in a few lines and with less memory. It is the right tool for the longest palindrome or for counting them all. The tree is the right tool when the question is about **different** palindromes, about how often each appears, or when letters arrive one at a time and the answer is needed after each.

### Removing letters

Because a letter adds at most one node, the structure can be rolled back: remember the previous `last` and whether a node was created. That allows the tree to be used inside a depth-first walk over a trie of strings.

### Where the picture breaks

> [!picture] Where the cards differ
> One card per different phrase, not per place.
>
> | The picture says | What to remember |
> |---|---|
> | every mirrored stretch gets a card | equal palindromes share a node |
> | counts are known at once | they are pushed down links at the end |
> | any phrase can be wrapped | only one that ends at the current position |
> | letters can be removed freely | only the latest, with saved state |

### Mistakes and misconceptions

> [!watch] Building it with one root
> With only the empty string as a root, wrapping gives `aa`, `bb` and so on, always of even length. The single letter `a` has no place to come from. The root of length -1 solves this: `-1 + 2 = 1`. It also stops every search for a wrap.

> [!watch] Reading in front of the text
> For the first letter of the text the test compares with position `i - len - 1`. For the empty palindrome that is -1, outside the text. Check that the position is at least 0, or put a character in front that occurs nowhere else.

> [!watch] Linking a single letter to itself
> The longest proper palindromic ending of `a` is the empty word. If the link of `a` points to `a`, the search "try the link, then its link" stays at the same node and never ends. Nodes of length 1 need a special case: their link is the empty node.

> [!watch] Reading the counters too early
> In `aaa` each of `a`, `aa` and `aaa` is once the longest at its position. The raw counters say 1, 1, 1, which adds up to 3. In truth `a` occurs three times and `aa` twice: 6. Each palindrome also contains its longest palindromic ending, so pass the count on along the link.

> [!watch] Passing the counts on in the wrong order
> From old to new, `a` gives its 1 away before it has received anything from `aa`. For `aaa` the result is then 2, 2, 1 instead of 3, 2, 1. Newer nodes link to older ones. Go from the newest node back to the oldest.

> [!watch] The total in an `int`
> The text `aaaa…` with 10^5 letters has 5,000,050,000 palindromic substrings. Each single counter fits in 32 bits, but the sum does not. Use `long long` for the sum.

> [!watch] Reserving two new nodes per letter
> You may fear that a letter creates many new palindromes. All palindromes that end here are endings of the longest one. By symmetry, each shorter one already occurred at its beginning. So at most **one** is new, and `n + 2` nodes are enough.

### Check yourself

**1. Predict.** How many different palindromes are in `aaaa`?

<details class="answer">
<summary>One per length</summary>

Four: `a`, `aa`, `aaa` and `aaaa`, one for each length.

</details>

**2. True or false.** A string of length n can contain more than n different non-empty palindromes.

<details class="answer">
<summary>One new per letter</summary>

False. Each letter adds at most one new palindrome, so there are at most `n`.

</details>

**3. Find the bug.** The search loop compares `s[i - len(v)]` with `c`.

<details class="answer">
<summary>Position before the palindrome</summary>

It compares the first letter of the palindrome itself. The letter in front of it, for a palindrome that ends at `i - 1`, is at `i - len(v) - 1`.

</details>

**4. What changes if....** you need the palindrome ending at each position?

<details class="answer">
<summary>Already there</summary>

Store the length of the current longest palindrome after each letter. That is the node `last`.

</details>

**5. Compute by hand.** Total palindromic substrings of `aaa`.

<details class="answer">
<summary>Three, two, one</summary>

6: three times `a`, twice `aa`, once `aaa`.

</details>

**6. Explain it back.** Why does the length minus one root exist?

<details class="answer">
<summary>Parity</summary>

It lets single letters be formed by the same rule as every other palindrome.

</details>

**7. Cost.** What is the total number of link steps?

<details class="answer">
<summary>Amortised</summary>

Linear: the depth of the current chain rises by at most one per letter.

</details>

### Worked example: series links on a run

Take `aaaa`. After the fourth letter the link chain from the longest palindrome is `aaaa`, `aaa`, `aa`, `a`. The lengths 4, 3, 2, 1 step down by one each time. A partition program that visits each of them at every position does about `n^2 / 2` work on a string of one letter.

The remedy is to group a chain into runs with equal differences. Each node stores the difference to its link and a jump to the first node with another difference. There are only a logarithmic number of runs on any chain, because the difference at least doubles from one run to the next often enough. The partition program then keeps one partial result per run and reuses the value computed at an earlier position for the same run. It is a short addition once the plain tree is right, and it should only be written after the plain version passes its tests.

### Testing your tree

Two checks catch nearly every mistake. First, the number of nodes minus two must equal the number of different palindromes found by brute force. Second, the sum of the pushed counts must equal the number of palindromic substrings. Run both on strings over one, two and three letters. A string of one letter tests long chains, two letters test frequent reuse of nodes, and three letters test the plain case where most letters create only a single-letter palindrome.

A third check is useful while debugging: for every node, rebuild its palindrome from the first position where it was found, and confirm that it reads the same backwards and that its link is also a palindrome and a suffix of it.

### Change one thing

You must count palindromes of even length only. Predict. Sum the counts over nodes with even length, which are exactly the descendants of the empty root.

### Variants and extensions

- **Cutting into palindromes.** Palindromes that end at one place form `log n` groups with equal steps. Series links jump from group to group ([[STR-06.02]]).
- **Several strings.** Restart at the empty palindrome for each string and count per string in the same tree.
- **On a trie.** The amortised cost breaks when you go back up. Store direct links per letter, so that each step costs a constant.
- **Growth at both ends.** Keep the longest palindrome at the front and at the back. A new letter changes the one at its own end. The other changes only if the whole string becomes a palindrome.

### What to practise next

- Build the tree of `abacaba` by hand.
- Compare the totals with Manacher.
- Then study Lyndon words.

### Quick recap

- One node per different palindrome.
- Edges wrap a letter on both sides.
- Links give the next shorter palindrome suffix.
- Linear, online.
