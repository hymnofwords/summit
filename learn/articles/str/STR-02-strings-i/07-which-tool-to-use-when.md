---
id: STR-02.07
title: "Which tool to use when"
level: L4
hard: false
prereqs: [STR-02.06]
cues: ["which string algorithm", "hashing versus KMP", "choose a string tool", "substring search"]
---

> [!story]
> You know five ways to compare strings. A problem says: "find all places where the word occurs." A second says: "for 200,000 questions, are these two pieces equal?" A third says: "the text arrives one letter at a time." Picking the wrong tool can cost an hour, even when each tool is correct.

The choice is rarely about speed alone. It is about what the question keeps fixed and what it changes.

### The picture

> [!picture] A mechanic's toolbox with labelled tags
> Every tool has a tag saying what it needs and what it does. You read the job, then read the tags. You do not pick the newest or favourite tool.
>
> | In the toolbox | In string work |
> |---|---|
> | the job sheet | the statement and its limits |
> | the tag "needs" | what must be known in advance |
> | the tag "does" | the question the method answers |
> | a tool that almost fits | a method that needs one extra idea, or is too slow |

### One question, three tools

How often does `aba` occur in `ababa`? Let us see all three at work.

- **Prefix function.** Read the text and keep the number of matched letters: 1, 2, 3, 2, 3. The 3 appears twice, so there are 2 hits. They end at places 2 and 4.
- **Z-function.** On `aba#ababa`, the values over the text are 3, 0, 3, 0, 1. Again two 3s. They mark the **starts**, places 0 and 2.
- **Hashing.** Three windows of length 3: `aba`, `bab`, `aba`. Two of them have the hash of the pattern.

All three need time proportional to the length. The difference lies in what you hold in your hands afterwards. The prefix function knows, at every moment, how far you are, so it works for a text that arrives letter by letter. The Z-function knows how far **each** place agrees, even where the full pattern does not fit. That helps with "how many letters are right here?". Hashing can compare any two pieces, also those nobody has thought of before.

### Four more requests

**"The text arrives over a line, and there is no memory for it."** Prefix function. It needs only the pattern and one number. The Z-function needs the whole text at once.

**"A hundred thousand patterns, together a million letters."** Running KMP for each reads the text a hundred thousand times. Put all patterns into one automaton ([[STR-06]]) and read it once.

**"Which of two pieces comes first in the alphabet?" with 10⁵ questions.** Equality alone does not say. Find the length of the common beginning by binary search over hashes, and compare the next letter. About 17 comparisons per question.

**"Others may see my program and design tests against it."** Hashing with a fixed base and a small modulus is out. Choose the base at random when the program starts, or use an exact method.

Notice how each decision hung on **one** phrase of the statement: "arrives", "a hundred thousand patterns", "which comes first", "may see". So underline such phrases while you read. The table at the top is then quickly searched.

And when two tools fit equally well, take the one you can write without looking it up.

### Where the picture breaks

Real tools rarely combine. String tools often do, for instance hashing inside a binary search, or the automaton inside a DP.

### The idea in plain words

Ask what is fixed. A fixed pattern suggests preparing the pattern: KMP, Z or the automaton. Many different pieces of one fixed text suggest preparing the text with prefix hashes. Ask also whether a wrong answer with tiny probability is acceptable.

### The comparison table

| Method | Prepare | Per query or scan | Best for | Can it be wrong? |
|---|---|---|---|---|
| direct comparison | none | O(length) | short strings, checks | no |
| KMP | O(m) | O(n) | one pattern, streamed text | no |
| Z-function | O(n + m) | included | match at every position | no |
| automaton | O(mσ) | O(1) per letter | DP or many revisits | no |
| prefix hashes | O(n) | O(1) per piece | arbitrary pieces | very rarely |
| binary search with hashes | O(n) | O(log n) | order, longest common prefix | very rarely |

Here n is the text length, m the pattern length and σ the alphabet size.

![A ladder of five questions, each pointing to a tool.](img/07.svg)

### A tiny example: what "slow" really means

The simple method looks fine on normal text and fails badly on repetitive text. These counts come from a program that runs both on a text of `a` repeated n times, with a pattern of `a` repeated m − 1 times then `b`.

{{trace: STR-02/07.trace.md}}

The first column grows with the square of n, while the second grows with n. At n = 100,000 the simple method does about 16,000 times as much work.

> [!pause] Why is the pattern `aaaa…b` so bad for the simple method, but not `baaaa…`?
> <details class="answer">
> <summary>Answer</summary>
>
> `b` first fails at once at every start, one comparison each. `aaaa…b` matches almost the whole pattern before failing, at every start.
>
> </details>

### Four questions to ask

1. **How big is the input?** If n · m is under about 10⁷, direct comparison is exact, short and safe. Do not reach for a clever method.
2. **Is one string fixed?** A fixed pattern searched in one or many texts: prefix function once, then scan each text.
3. **Are the pieces arbitrary?** Questions such as "does the piece at i equal the piece at j?" need hashes. KMP cannot answer them without rebuilding for each pattern.
4. **Is there a second process?** DP over the matched part, deletions, or a letter at a time point to the automaton, or to KMP states on a stack.

### Why this works

Each method is a different way of paying once for work you would repeat. The pattern-based methods pay for the pattern's self-overlaps. The hash methods pay for every prefix of the text. So the right choice is the one whose preparation matches what is repeated in your question.

This is also why they fail where they do. KMP knows nothing about other pieces of the text. Hashes know nothing about order, so they need binary search for it.

### Code, side by side

The hashing tools in this topic are one short structure.

{{code: STR-02/hash.hpp region=compare}}

The pattern tools are a prefix function and two searches.

{{code: STR-02/strings.hpp region=kmp}}

### A bigger example

#### Example problem E1 · Three requests from one archive

An archive holds one text of 10⁶ letters. Three colleagues ask for help.

**Request A.** "Find every place where this 30-letter phrase occurs." One pattern, one text. KMP takes about 10⁶ steps and is exact. A plain search by the library may be fine, but has no guarantee on repetitive text.

**Request B.** "I have 10⁵ pairs of positions, each with a length. Are the two pieces equal?" Arbitrary pieces, fixed text. Prefix hashes answer each in O(1). The alternative of comparing letters could cost 10⁵ · 10⁶ steps.

**Request C.** "Count how many 100-letter strings over the letters a to z avoid the phrase." The text is not involved at all. It is a DP over automaton states, with 100 steps, 31 states and 26 letters.

**Check the risks.** Request B uses hashes. There are only 10⁵ comparisons, so even a bound of q · L / M with q = 10⁵ and L = 10⁶ on 2⁶¹ − 1 is below one in a million.

**Would one tool do all three?** A hash can find a phrase, by comparing every window. It cannot count strings it never sees. Choose per question.

#### Example problem E2 · Reading the clues

Practise choosing from the wording alone. Cover the right column and predict.

| The statement says | What is really asked | Tool |
|---|---|---|
| "rotate the key until it matches" | is one string inside another written twice? | KMP or Z on the doubled string |
| "the message was built by repeating a code" | smallest whole block | prefix function |
| "compare these two sections of the book" | equality or order of pieces | hashes, with binary search for order |
| "no password may contain the word" | strings avoiding a pattern | DP on the automaton |
| "glue the two tapes with the most overlap" | longest end that is a beginning | prefix function of the glued string |

The first row deserves a second look. Every rotation of a word w appears inside w followed by w. So asking whether v is a rotation of w means: equal lengths, and v occurs in ww. A test of lengths is part of the answer, or a shorter word would pass.

### When tools combine

**Hashes inside binary search.** The order of pieces, the longest repeated block and palindrome radii all follow this shape. The hash is the test and the binary search drives it.

**Prefix function inside a DP.** The automaton supplies the next state and the DP supplies the best value or the count.

**Z-function with reversal.** Matching lengths from the left and from the right together tell you where a pattern fits with one wrong letter.

**Exact check after a hash.** Use the hash to find candidates, then verify the few that agree. You keep the speed and lose the risk.

### Check the choice before submitting

Write the slow, direct version too. Run both on thousands of short random strings over two letters, and compare. Small alphabets force overlaps and repeats, which is where string code breaks. The test program for this topic does this with 4,000 random inputs.

### Beyond this topic

**Many patterns at once.** If all patterns share one length, put their hashes in a set and roll one window over the text. For many lengths, the Aho–Corasick automaton (STR-04) reads the text once.

**Many queries on one large text.** A suffix array or suffix automaton prepares the text so that any pattern can be searched fast. That is STR-04 and later.

**Skipping ahead.** The Boyer–Moore method compares from the end of the pattern and can jump past text it never reads. It is common in text tools and rare in contests.

**Palindromes.** Manacher's method finds all palindromic radii in linear time without hashes, in STR-03.

**The library.** `std::string::find` is convenient and often fast, but it may take O(nm) time. Do not rely on it for hostile input.

### Mistakes and misconceptions

> [!watch] Using hashes where an exact method is free
> To find **one** pattern in a text, KMP and Z take `n + m` steps and are never wrong. A hash takes the same time, and may fail against a prepared test. Keep hashes for questions such as "are these two pieces equal?" with many different pieces.

> [!watch] Rebuilding the prefix function for each query
> There is one text of `10^5` letters, and `10^5` short patterns. KMP walks through the whole text for each pattern: `10^10` steps. KMP is good for **one** pattern. Prepare the text once instead, with a suffix array, or put all patterns into one Aho–Corasick machine.

> [!watch] Asking KMP whether two pieces are equal
> The prefix function compares everything with the **beginning** of one string. "Is `s[5..9]` equal to `s[20..24]`?" has nothing to do with the beginning. For 10^5 such questions, prepare prefix hashes or a suffix array.

> [!watch] Ignoring the alphabet in the table method
> 10⁵ states times 26 letters is 2.6 million cells. With Unicode input it would not fit.

> [!watch] Choosing by habit
> "I always use `find`" works on normal text. On `aaaa…a` with the pattern `aaa…ab` it may need close to `n · m` steps, about 2·10^9 for `n = 10^5` and `m = 25,000`. Ask what the worst input is, before you choose.

> [!watch] Using a big tool for a small limit
> With `n = 2,000`, comparing all positions costs at most a few million steps. Still, some people write 60 lines of suffix automaton and look for the error for an hour. Calculate the simple method first. If it fits, take it.

> [!watch] Assuming the pieces stay fixed
> Letter 3 changes, and afterwards you compare two pieces with the old prefix hashes. Every prefix from 3 on is wrong now, and up to `n` values would have to be computed again. A changed letter adds `(new − old) · power` to the sums. Keep these sums in a Fenwick tree or a segment tree.

### Check yourself

**1. "Is the piece at positions 5 to 25 a palindrome?" with 10⁵ such questions. Which tool?**

<details class="answer">
<summary>Answer</summary>

Forward and reverse prefix hashes, or Manacher's method from STR-03. Both prepare the text once and answer each question fast.

</details>

**2. "Keys are pressed and deleted; report if the last letters spell the password."**

<details class="answer">
<summary>Answer</summary>

A stack of KMP states. Each key pushes a new state, and deleting pops one, so the old state is back at once.

</details>

**3. "Find the pattern of length 3 in a text of length 100."**

<details class="answer">
<summary>Answer</summary>

Direct comparison. That is at most 300 steps, and no preparation is needed.

</details>

**4. "Order 1000 substrings of a text of length 10⁵."**

<details class="answer">
<summary>Answer</summary>

Hashes with binary search for the common prefix, or a suffix array if you will sort many more.

</details>

**5. "Find, for each position, how much of the pattern starts there."**

<details class="answer">
<summary>Answer</summary>

The Z-function on `p + '#' + t`. Its value at a text position is exactly this length.

</details>

**6. Explain why hashes cannot tell which of two pieces is smaller.**

<details class="answer">
<summary>Answer</summary>

The hash is a remainder. Its size has no relation to dictionary order, so you search for the first difference and compare the letters.

</details>

### Change one thing

In request B, let letters change between questions. Prefix arrays must then be rebuilt after every edit, at O(n) each. A Fenwick tree over `value · B^position` supports both an edit and a piece hash in O(log n). The comparison formula stays the same, with both pieces scaled to the same height.
