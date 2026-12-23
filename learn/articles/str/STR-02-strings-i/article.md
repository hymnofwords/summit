## The 60-second version

**Strings repeat work, and each tool in this topic removes one kind of repetition.** A *polynomial hash* gives any piece of a fixed string a number in O(1) after O(n) preparation. Equal pieces always get equal numbers. Different pieces almost never do, if the modulus is large and the base is random. A *binary search* over those numbers finds where two pieces first differ.

The *prefix function* records, for every beginning of a string, its longest **border**: a piece that is both a beginning and an end. The KMP search uses it to find a pattern in O(n + m) without moving back in the text. The *Z-function* records, for every position, how many letters match the start of the string. Borders give the **periods** of a string. A matching **automaton** turns the same information into a table with one look-up per letter.

**The classic bugs.** Hashing modulo 2⁶⁴, which special strings break. A letter with value 0. Falling back by one in KMP instead of to the next border. Copying a Z value past the edge of its box.

### Where to go

| You want to | Lesson |
|---|---|
| compare many pieces of one string | [[STR-02.01]] |
| order two pieces, or find their common start | [[STR-02.02]] |
| find a pattern, or count borders | [[STR-02.03]] |
| know what matches the start, at every position | [[STR-02.04]] |
| find the smallest repeating block | [[STR-02.05]] |
| run a DP, or handle typing and erasing | [[STR-02.06]] |
| decide between these | [[STR-02.07]] |

Read 01 and 02 as a pair, then 03, 04 and 05. Lesson 06 builds on 03. Lesson 07 works as revision.

## Use this when

- A statement asks **where a word occurs**, or how often, and the text or pattern is long.
- You see **many questions about pieces of one string**: equal, smaller, palindrome, repeated.
- A string is built by **repeating a block**, or two strings must be **overlapped** as far as possible.
- A count or cost must be taken over strings that **avoid or contain** a given word.
- A direct comparison gives the right answer and times out on inputs like `aaaaaaa`.

Look at the limits first. With n · m around 10⁶, compare letters directly. With lengths near 10⁵ or 10⁶, you need one of the linear tools.

Words that usually point here: occurrence, substring, prefix, suffix, period, rotation, border, pattern, forbidden word, concatenation.

## When you're stuck on a problem like this

1. **Which string is fixed?** A fixed pattern suggests preparing the pattern. A fixed text with many questions suggests hashing the text.
2. **What exactly is compared?** Whole pieces, a beginning with a later place, or an end with a beginning? The last is a border problem.
3. **Can you glue the strings?** `p + '#' + t` turns a two-string question into a one-string question. `a + '#' + b` finds how they overlap.
4. **Can you turn it round?** Questions about endings become questions about beginnings on the reversed string.
5. **Is the answer monotone in a length?** If length L works and every shorter length then works too, binary search on L and test with hashes.
6. **What must be remembered after reading a letter?** If it is only how much of a word you hold, use the automaton states.
7. **What happens on all equal letters?** Trace your method on `aaaa`. It exposes slow loops and off-by-one errors.
8. **Is a wrong answer with tiny chance acceptable?** If not, verify hash matches or use the exact method.

To rebuild KMP from memory, write the word `abacab` and fill in its borders by hand. At each letter, ask which earlier border can grow. To rebuild the Z-function, draw the box and ask what you already know about a position inside it.

## Cheat card

| Tool | Cost | Core line |
|---|---|---|
| hash of a piece | O(n) build, O(1) | `pre[l+len] - pre[l] * pw[len]` |
| common prefix of two pieces | O(log n) | binary search, round the middle up |
| prefix function | O(n) | `while (k && s[i] != s[k]) k = pi[k-1];` |
| KMP search | O(n + m) | after a match, `k = pi[m-1]` |
| Z-function | O(n) | start at `min(r - i, z[i - l])` |
| smallest period | O(n) | `n - pi[n-1]` |
| whole repeating block | O(n) | the period if it divides n, else n |
| automaton | O(26 m) build | copy row `pi[k-1]`, then add the matching letter |

Indices start at 0. A border is shorter than its string. Z boxes are half-open. Modulus 2⁶¹ − 1 with a random base is a safe default.

**Three bugs to look for.** A negative or overflowing hash. An `if` where KMP needs a `while`. A missing separator in a glued string.

### Book shelf

[[book:CPH:253|Competitive Programmer's Handbook, PDF pages 253–259]] gives the terms, polynomial hashing, the collision table and the Z-algorithm. [[book:GCP:255|Guide to Competitive Programming, PDF pages 255–261]] adds pattern matching, distinct substrings, minimal rotation and borders with the Z-array. [[book:CP4-2:69|Competitive Programming 4 Book 2, PDF pages 69–73]] walks through a KMP search, and [[book:CP4-2:91|pages 91–94]] cover rolling hash and collision odds. [[book:PAPS:249|Principles of Algorithmic Problem Solving, PDF pages 249–263]] develops KMP from the naive search, lists hash properties, breaks modulo 2⁶⁴ with Thue–Morse strings and treats two-dimensional hashing. [[book:CLRS:1240|Introduction to Algorithms, PDF pages 1240–1269]] proves the Rabin–Karp, automaton and KMP methods. [[book:ADM:693|The Algorithm Design Manual, PDF pages 693–695]] advises which matcher to choose, and [[book:ADM:203|pages 203–204]] motivate Rabin–Karp. [[book:SHP:270|Shoup, PDF pages 270–277]] defines universal hash families, the theory behind picking a random key.

**Notation in the books.** CLRS and PAPS index strings from 1. GCP keeps the right end of the Z box inclusive. CP4 gives the first character the lowest power in its hash and divides it out with a modular inverse. These lessons index from 0 and use half-open boxes.

### Before practice

For each task, say which part of the input is fixed and which tool fits before you write code. Then test by hand on a word of equal letters and on a word with no repeats. Each task has a different decision behind it.

### Practice assignment

#### Task 01 · Stitched labels

A label printer must print one strip that begins with the word a and ends with the word b. The two words may share letters in the middle of the strip.

**Input.** Two lowercase words a and b, each of length 1 to 200,000.

**Output.** The shortest string that begins with a and ends with b.

**Sample input**

```input
summit
mitten
```

**Sample output**

```output
summitten
```

The end `mit` of `summit` is also the beginning of `mitten`, so those three letters are printed once.

<details class="spoiler">
<summary>A hint for task 01</summary>

You want the longest end of a that begins b. Glue the two words in a helpful order.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
abc
abc
```

```output
abc
```

```input
ab
cd
```

```output
abcd
```

```input
aaaa
aa
```

```output
aaaa
```

```input
ab
abab
```

```output
abab
```

</details>

Return to [[STR-02.03]] if the overlap puzzles you.

<details class="spoiler">
<summary>Task 02 · One smudged letter</summary>

A scanner sometimes reads one letter wrongly. Find how many places in a text could be the pattern.

**Input.** A text t, then a pattern p, both lowercase, with 1 ≤ |p| ≤ |t| ≤ 200,000.

**Output.** The number of start positions where the piece of length |p| differs from p in at most one letter. Overlapping positions count separately.

**Sample input**

```input
cabbageabbey
abba
```

**Sample output**

```output
2
```

Index 1 reads `abba` exactly. Index 7 reads `abbe`, with one letter wrong. Every other start has at least two wrong letters.

<details class="spoiler">
<summary>A hint for task 02</summary>

How far does the window agree with p from the left? How far from the right? Reverse both strings for the second question.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
a
z
```

```output
1
```

```input
abc
abc
```

```output
1
```

```input
aaaaa
aa
```

```output
4
```

```input
abcabd
abc
```

```output
2
```

</details>

Return to [[STR-02.04]] for the matching lengths.

</details>

<details class="spoiler">
<summary>Task 03 · Loom inspector</summary>

A woven strip is a row of coloured threads. An inspector asks whether a stretch of it repeats every k threads.

**Input.** A string s, then q, then q lines `l r k`. The stretch holds indices l to r − 1, with 0 ≤ l < r ≤ |s| and 1 ≤ k ≤ r − l. Both |s| and q are at most 200,000.

**Output.** `YES` if every letter in the stretch equals the letter k places later, whenever both are inside the stretch. Otherwise `NO`.

**Sample input**

```input
abcabcabx
5
0 8 3
0 9 3
2 7 3
0 1 1
0 9 9
```

**Sample output**

```output
YES
NO
YES
YES
YES
```

The stretch from 0 to 8 reads `abcabcab`, which repeats every 3. Adding the `x` at index 8 breaks it.

<details class="spoiler">
<summary>A hint for task 03</summary>

A period is one equality between two shorter pieces of the stretch.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
aaaa
2
0 4 1
1 3 2
```

```output
YES
YES
```

```input
ab
2
0 2 1
0 2 2
```

```output
NO
YES
```

```input
xyxyzxyxy
3
0 4 2
0 9 5
0 9 2
```

```output
YES
YES
NO
```

</details>

Return to [[STR-02.05]] for periods of a piece.

</details>

<details class="spoiler">
<summary>Task 04 · Catalogue order</summary>

A catalogue lists pieces cut from one long text. You must order pairs of them without copying them out.

**Input.** A string s, then q, then q lines `a la b lb`. Piece one starts at index a and has la letters. Piece two starts at b and has lb letters. Lengths may be 0. Both |s| and q are at most 200,000.

**Output.** `<`, `>` or `=` for each line, comparing piece one with piece two in dictionary order. A beginning comes before the longer word.

**Sample input**

```input
banana
4
1 3 3 3
0 6 1 5
1 2 1 4
5 1 0 1
```

**Sample output**

```output
=
>
<
<
```

The first line compares `ana` at index 1 with `ana` at index 3, so they are equal.

<details class="spoiler">
<summary>A hint for task 04</summary>

Find the common beginning first, and decide lengths before reading a letter.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
a
2
0 1 0 1
0 0 0 1
```

```output
=
<
```

```input
abab
2
0 2 2 2
0 3 2 2
```

```output
=
>
```

```input
aaab
3
0 3 1 3
0 2 2 2
0 4 1 3
```

```output
<
<
<
```

```input
zaab
1
0 1 3 1
```

```output
>
```

</details>

Return to [[STR-02.02]] for the search.

</details>

<details class="spoiler">
<summary>Task 05 · Live ticker</summary>

A screen shows what is typed. The key `<` erases the last letter.

**Input.** A pattern p, then one string of keys made of lowercase letters and `<`. Each has length 1 to 200,000. Erasing an empty screen does nothing.

**Output.** After every key, the number of times p occurs on the screen, overlaps included, all on one line.

**Sample input**

```input
aa
aaab<<<aa
```

**Sample output**

```output
0 1 2 2 2 1 0 1 2
```

After `aaab` the pattern `aa` occurs twice. Erasing `b` and two letters `a` leaves one letter, with no occurrence.

<details class="spoiler">
<summary>A hint for task 05</summary>

Keep, for every letter still on screen, what you would need to know if it became the last one again.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
ab
<<ab<<ab
```

```output
0 0 0 1 0 0 0 1
```

```input
abab
ababab<<<<ab
```

```output
0 0 0 1 1 2 1 1 0 0 0 1
```

```input
a
a<<a
```

```output
1 0 0 1
```

```input
aba
abaaba<ba
```

```output
0 0 1 1 1 2 1 1 1
```

</details>

Return to [[STR-02.06]] for states and undo.

</details>
