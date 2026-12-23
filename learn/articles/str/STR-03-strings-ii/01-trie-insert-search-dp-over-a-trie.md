---
id: STR-03.01
title: "Trie (insert, search, DP over a trie)"
level: L5
hard: false
prereqs: [GR-03, STR-02]
cues: ["trie", "prefix tree", "many words share beginnings", "count words with a prefix", "split a text into dictionary words"]
---

> [!story]
> A phone book app holds 100,000 names. Every time you type a letter, it shows how many names still fit. Checking each name against the typed letters means 100,000 comparisons per keystroke. With 100,000 keystrokes to answer, that is 10¹⁰ steps, far past a one-second limit of about 10⁸.

The names do not change much, but the question is always about their **beginnings**. A beginning of a string is called a **prefix**: `an` is a prefix of `ant`. If many names start the same way, you would like to store that shared start once.

### The picture

> [!picture] Contact search on a phone
> Type a letter and the list shrinks to the names that start with it. Type another and it shrinks again. You never look back at the rejected names. Names with the same start travel together until their letters differ.
>
> | On the phone | In the trie |
> |---|---|
> | the full list before typing | the root node |
> | typing one letter | following one child link |
> | the names still shown | the words that pass through this node |
> | a shared start such as `an` | one shared path from the root |
> | a complete name | a node with an end mark |

### Where the picture breaks

A phone may skip to a name that contains your letters in the middle. A trie only follows beginnings. To find letters in the middle of words you need other tools, such as the suffix structures of STR-04.

### The idea in plain words

A **trie** is a tree where every edge carries a letter. Reading the letters from the root down to a node spells a prefix. Two words with the same prefix walk the same path and split only where they first differ. To ask about a word, you walk its letters. The number of other words in the store does not matter.

### A tiny example by hand

Add the words `an`, `ant`, `and` and `bee`, one at a time.

{{trace: STR-03/01.trace.md}}

The first table counts nodes. The root is already there, so `an` creates two nodes and the total becomes 3. `ant` finds `a` and `n` already there and adds only `t`. `and` adds only `d`. `bee` shares nothing and adds three nodes.

![A trie with the root branching to a and b, then an with children t and d, and bee, each node marked with how many words pass through it.](img/01.svg)

Look at the node for `an`. It has a highlight, because the word `an` ends there, and it also has children, because `ant` and `and` continue. A node can be both.

> [!pause] How many nodes would adding `bet` create?
> <details class="answer">
> <summary>One letter is new</summary>
>
> One. The path `b`, `e` exists, so only `t` is new.
>
> </details>

### The precise version

Each node stores three things:

1. `go[v][c]`: the child of node v along letter c, or 0 if there is none. Node 0 is the root. No edge leads to the root, so 0 is free to mean "no child".
2. `pass[v]`: how many stored words go through v.
3. `ends[v]`: how many stored words stop at v.

**Insert** a word: start at the root, add 1 to its `pass`, and for each letter move to the child, creating it if missing. Add 1 to `pass` of every node you enter, and 1 to `ends` of the last.

**Search** a word: walk the letters. If a child is missing, the word is absent. If you reach the end, the word is present only if `ends` of that node is above 0.

**Count a prefix:** walk the letters and read `pass`.

**Remove** a stored word: walk it and subtract 1 along the way, using the same code as insert with delta −1. The nodes stay in memory with count 0, and counting still works.

### Why it works

The idea in one breath: a node stands for exactly one prefix, so anything you keep in the node is a fact about that prefix.

Different prefixes lead to different nodes, because a tree has one path to each node. Insert walks through precisely the nodes that spell the prefixes of the word. So after all inserts, `pass[v]` counts the words that have the prefix spelled by v. That is true at the start, when everything is 0. Each insert keeps it true, since it adds 1 to the prefixes of that word and to nothing else. Removal subtracts from the same nodes.

This also shows why the end mark is needed. A path can exist only because a longer word uses it. With only `and` stored, the path `a`, `n` exists, but the word `an` was never added.

### What it costs

Insert, search and prefix count each take O(L) time for a word of length L. The number of stored words plays no part.

Memory is the price. The number of nodes is at most one plus the total length of all words. With 26 letters and a total length of 10⁶, there are at most 10⁶ + 1 nodes. Each holds 26 child numbers of 4 bytes. That is about 104 MB for the children alone. Check the memory limit. If it is tight, keep the children in a `map` per node. That costs a logarithmic factor in the alphabet and saves the empty slots.

**Other ways to store the children.** Pointers and `new` work, as in several textbooks. A vector of arrays is shorter to write, with no memory to free. A `map<char, int>` also lists children in alphabetical order, at a slower speed.

### C++20 code

The structure used in this lesson:

{{code: STR-03/str3.hpp region=trie}}

Note the order inside `add`. The new node number is written into `go[v][c]` **before** `push_back`. Growing the vector may move all the nodes. A reference to `go[v][c]` taken before the growth would then point to old memory.

The teaching program stores four words and asks some questions.

{{code: STR-03/teach01.cpp}}

It prints `101`: `an` and `ant` are words and `a` is not. The counts are 3 words starting with `an`, 1 with `b` and 0 with `c`. After removing `ant`, the check prints 0 and `an` still counts 2 words.

### Walking the whole trie

A depth-first walk that visits children in letter order meets the words in dictionary order. This sorts a set of words in time linear in their total length. To print them, keep the letters of the current path in a string, pushing on the way down and popping on the way up. A node with `ends` above 0 is reported when you first arrive, so `an` comes before `ant`.

The same walk explains a neat fact. Typing every word once, deleting letters between words, moves along each trie edge twice, down and back up. PAPS builds a printer puzzle on this, listed in the book shelf for you to try.

### DP over a trie

Now a harder question. How many ways can a text be cut into words from a store? With the words `a`, `ab`, `b`, `ba` and the text `abab`, you could cut `ab|ab`, or `a|b|a|b`, and more.

Let `ways[i]` be the number of ways to cut the text from position i to the end. From position i, any first word may be chosen, as long as it matches the text there. So `ways[i]` is the sum of `ways[j]` over every j where `text[i..j)` is a stored word. The empty rest gives `ways[n] = 1`.

Trying each word at each position costs time proportional to the number of words. The trie finds all words that start at i in **one walk**. Follow the text from i downwards. Every end mark you pass is a word that fits. Stop when the child is missing, since no longer word can fit either.

{{trace: STR-03/01.trace.md}}

The second table reads from the bottom of the text upwards. At i = 2 the rest is `ab`. Both `a` and `ab` fit. `a` leaves `b`, which has 1 way. `ab` leaves nothing, which also has 1 way. So `ways[2] = 2`. At i = 0 the answer is 5: 3 cuts start with `a` and 2 start with `ab`.

{{code: STR-03/str3.hpp region=splits}}

**Why it is right.** Every cut of the rest starts with exactly one first word. Grouping the cuts by that word counts each cut once. **Cost:** at most n times the longest word, so O(n · Lmax) for a text of length n. For n = 5,000 and words up to 5,000 letters that is 2.5 · 10⁷ steps. For n = 10⁵ with long words it can reach 10¹⁰. Then you need Aho–Corasick (STR-04).

The same walk handles other goals. Take the minimum of `cost + best[j]` to find the cheapest cut. Take `or` to ask only whether a cut exists.

### A bigger example

#### Example problem E1 · The shortest way to type

A keyboard suggests words from a fixed list of distinct words. Once the letters typed belong to only one word, one press of Enter finishes it. For each word, find the fewest key presses.

**Read it.** Typing k letters and then Enter costs k + 1. Typing the whole word costs its length. We may press Enter only when one word starts with the k letters.

**The tool.** "How many words start with these letters?" is a prefix count. That is `pass`.

**The rule.** Walk the word. At the first k where `pass` is 1, the cost is k + 1. Stop early when k + 1 would not beat the length. A word that is a prefix of another, such as `an` when `ant` exists, never becomes unique, so its cost is its length.

{{code: STR-03/01.cpp}}

For the words `planet` and `planes`, the first five letters `plane` are shared. The sixth letter settles it, but typing six letters is already the whole word. Both cost 6. For a list containing only `planet`, the cost would be 2: `p` and Enter.

**Cost.** Building the trie and answering all words are both linear in the total length.

> [!why] Why `pass`, and not the number of children
> A node with one child may still have two words below it, such as `ab` ending there and `abc` below. `pass` counts words, which is what the question asks.

### Mistakes and misconceptions

> [!watch] Treating a path as a word
> Only `and` is stored. A search that only checks that the path exists says `an` is present. It is not. Check `ends`.

> [!watch] Counting end marks for a prefix question
> Store `an` and `ant`. The words starting with `an` number 2. Reading `ends` at that node gives 1.

> [!watch] Forgetting to count at the root
> If `pass[0]` is never increased, the count of the empty prefix stays 0 although words are stored.

> [!watch] Removing a word that is not there
> After adding `an`, removing `ant` subtracts along `a` and `n` too. The count of `an` falls to 0 while `an` is stored. Check `contains` first when the input allows it.

> [!watch] Reading a missing child as the root
> If the code keeps walking after meeting 0, it silently restarts at the root. With only `ab` stored, `zab` is then reported as present.

> [!watch] Cutting with the longest word first
> With the words `ab`, `abc` and `cd`, the text `abcd` has one cut. Taking `abc` first leaves `d`, and the greedy method fails. The DP tries both.

> [!watch] Adding the same word twice in a counting DP
> A store given as a list may repeat words. This DP tests `ends > 0`, so `a` added twice still gives 1 way to cut `aa`. Using the value of `ends` as a factor would give 4. Decide what the statement means.

### Check yourself

**1. What is the largest number of nodes for 3 words of length 4?**

<details class="answer">
<summary>Count the root too</summary>

13. If no letter is shared, there are 12 nodes for letters, and the root comes on top.

</details>

**2. True or false: the search time grows with the number of stored words.**

<details class="answer">
<summary>Think about which nodes are visited</summary>

False. A search visits at most one node per letter of the query.

</details>

**3. Why must the new node number be stored before** `push_back`**?**

<details class="answer">
<summary>Think about moving memory</summary>

Growing a vector may move its contents. A reference into it, taken before, then points to freed memory.

</details>

**4. With words** `a` **and** `aa` **and text** `aaa`**, how many cuts are there?**

<details class="answer">
<summary>List the first word</summary>

3: `a|a|a`, `a|aa` and `aa|a`. Each cut is a different way through the text.

</details>

**5. How would you find the longest stored word that starts a text?**

<details class="answer">
<summary>Remember the last mark you passed</summary>

Walk the text and remember the position of the last end mark passed. Stop at a missing child.

</details>

**6. The alphabet has 100,000 symbols. What changes?**

<details class="answer">
<summary>Think about empty slots</summary>

Fixed arrays are too big. Use a `map` or a hash map of children in each node.

</details>

### Change one thing

In the text `abab`, remove the word `ba` from the store. Position 1 reads `bab`. The only word starting there was `b` and `ba`, so only `b` remains. Every cut that used `ba` disappears. Work out `ways` again by hand, then check with the program.
