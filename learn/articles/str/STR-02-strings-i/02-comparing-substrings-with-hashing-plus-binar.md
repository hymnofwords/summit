---
id: STR-02.02
title: "Comparing substrings with hashing plus binary search"
level: L4
hard: false
prereqs: [STR-02.01]
cues: ["longest common prefix of two substrings", "which substring is smaller", "longest repeated block", "binary search on length"]
---

> [!story]
> A program must sort thousands of stretches of one long text. To sort, it has to say which of two stretches comes first. The usual way walks both stretches letter by letter until they differ. In a text of 100,000 copies of `a`, one comparison can walk the whole text. Sorting needs more than a million comparisons.

The walk is slow only because it looks at matching letters one at a time. With piece hashes from [[STR-02.01]], you can ask about a whole block at once.

### The picture

> [!picture] Running a finger down two words, in leaps
> Picture two long words written one above the other. You want the first column where they differ. Instead of sliding your finger one column at a time, you hold up a card that answers "are the first k columns identical?" You try half the length, then halve the doubt again.
>
> | With the two words | In the method |
> |---|---|
> | the two words | the two substrings |
> | the card test for k columns | comparing the hashes of two pieces of length k |
> | the columns still in doubt | the range from low to high |
> | the first differing column | the position that decides the order |

### Where the picture breaks

A real card would be certain. The hash test can, with a tiny probability, say "identical" when a column differs. The search then returns a length that is too long. Everything else in the picture is exact.

### The idea in plain words

The **longest common prefix** of two strings, often written LCP, is the number of equal characters at their starts. If the first 5 characters agree, then the first 4, 3, 2 and 1 agree too. So the answers to "do the first k agree?" read yes, yes, yes, then no for ever. A question that flips only once is exactly what [[SRC-03|binary search]] handles. Find the last yes. Then one look at the next character decides which string comes first.

![The words banana and bandana from their first letters, with lengths one to three marked as matching.](img/02.svg)

### A tiny example by hand

Take the text `banana_bandana`. Compare the stretch that starts at index 0 with the stretch that starts at index 7. The second one has only 7 characters left, so the common prefix is at most 7.

We keep `low`, a length known to match, and `high`, the largest length still possible. We test `mid`, halfway between them and rounded up.

{{trace: STR-02/02.trace.md}}

The first test asks about length 4 and fails, so no length of 4 or more can work. Length 2 succeeds, then length 3 succeeds. The two bounds meet at 3. The next characters are `a` and `d`, so the stretch from index 0 comes first in dictionary order.

> [!pause] The first test failed. Why may we throw away lengths 5, 6 and 7 without testing them?
> <details class="answer">
> <summary>Answer</summary>
>
> A common prefix of length 5 contains a common prefix of length 4. Since length 4 does not match, length 5 and longer cannot match either.
>
> </details>

### The precise version

Given start i in one string and start j in another, with n and m characters in total:

1. Set `low = 0` and `high = min(n − i, m − j)`.
2. While `low < high`, set `mid = low + (high − low + 1) / 2`.
3. If the pieces of length mid have equal hashes, set `low = mid`. Otherwise set `high = mid − 1`.
4. Return `low`.

To compare two substrings with lengths la and lb, find the common length c, capped by both. If c equals one of the lengths, the shorter substring is a prefix of the longer, so the shorter comes first. Equal lengths mean the substrings are equal. Otherwise the characters at offset c decide.

The rounding up in step 2 is not a detail. With `low = 3` and `high = 4`, rounding down gives `mid = 3`. A success then sets `low = 3` again, and the loop never ends.

### Why it works

**Claim.** The loop returns the true common length, assuming the hash tests are correct.

**Idea.** The true answer is always inside [low, high], and the range shrinks on every round.

1. **Start.** Length 0 always matches, and nothing beyond the shorter remainder exists. So the answer is in the range.
2. **Success at mid.** The first mid characters agree, so the answer is at least mid. Setting `low = mid` keeps it inside.
3. **Failure at mid.** Some character among the first mid differs. The answer is smaller than mid, so `high = mid − 1` keeps it inside.
4. **End.** Because mid is rounded up, it is strictly above low. So both moves make the range smaller. When the two bounds meet, the single remaining value is the answer.

On the trace, the range went from [0, 7] to [0, 3], then [2, 3], then [3, 3].

### What it costs

Building the hashes is O(n). One comparison runs about log₂ n rounds, each O(1). For n = 200,000 that is at most 18 rounds. A direct walk may need 200,000 steps, so the gain is large on repetitive input. On random text the direct walk usually stops after a few letters, and it is faster.

Sorting k substrings costs O(k log k · log n). For k = n = 200,000 that is about 6 · 10⁷ hash tests, which is close to a tight time limit.

### C++20 code

The teaching program prints each round of the search. It runs on a second example, `stationstable`, comparing the stretch at 0 with the stretch at 7.

{{code: STR-02/teach02.cpp}}

`first` and `second` are the two starts. The loop is the four steps above. It reports the common prefix `sta`, and then the next letters `t` and `b`. Since `b` comes first, the second stretch is the smaller one.

The reusable version uses the `PrefixHash` structure from the last lesson. It can also compare pieces of two different strings, because every `PrefixHash` shares one base.

{{code: STR-02/hash.hpp region=compare}}

`lcp` is the search. `compare_parts` handles the prefix case first, and only then reads a character. Reading `s[a + common]` before that check could run past the end of the text.

### A bigger example

#### Example problem E1 · The shared stretch

Two radio stations each publish their evening playlist as a list of song numbers. Find the longest run of songs that both played in the same order without a break. Each list has up to 100,000 songs.

Station A played `4 9 2 7 7 1` and station B played `8 2 7 7 4`.

**First attempt.** For every start in A and every start in B, walk forward while songs agree. That is up to 10¹⁰ pairs of starts.

**Observation.** If both stations share a run of length L, they also share a run of length L − 1. So "is there a shared run of length L?" reads yes up to some value and no after it. Binary search on L.

**The test for one L.** Hash every window of length L in A and put the hashes in a set. Hash every window of length L in B and look each one up. That is linear work, apart from the set.

**On the example.** Length 2 succeeds, because `2 7` is in both. Length 3 succeeds with `2 7 7`. Length 4 has no match. The answer is 3.

**Cost.** About 17 rounds, each handling 200,000 windows. With a sorted vector instead of a set, the total is near 6 · 10⁷ simple steps.

**Collisions.** Every B window is checked against the whole A set, so there are about 10¹⁰ possible false pairs per round. A modulus near 10⁹ is hopeless here. Use 2⁶¹ − 1.

Notice the two binary-search styles. In the lesson above we searched for the length of one common prefix. Here we search for a length over all pairs of starts. The shape is the same, and only the test changes.

### More things hashing can compare

**Smallest rotation.** Write the string twice. Every rotation is now a substring of length n. Walk through the n starts and keep the smallest, using the comparison above. It costs O(n log n).

**Distinct pieces of one length.** Hash every window of length k, sort the hashes, and count the different values. Here the birthday estimate applies, so use a large modulus.

**Palindromes.** Build a second hash of the reversed string. The piece from l of length len in s appears in the reversed string at start n − l − len, written backwards. The piece reads the same both ways exactly when those two hashes agree. You can then binary search the radius around each centre.

**Two dimensions.** For a grid, hash each row first. Then treat the row hashes of a block as letters and hash down the column, with a second base. This finds a small picture inside a large one.

**A few mistakes allowed.** To test whether a pattern fits at one position with at most k wrong letters, jump with the LCP search. Skip the matching run, pass over one mismatch, and search again. That takes at most k + 1 searches per position, instead of reading every letter.

### Mistakes and misconceptions

> [!watch] Rounding the middle down
> With `mid = (low + high) / 2` and `low = mid`, the pair low = 3, high = 4 loops for ever. Round up.

> [!watch] High goes past the end
> The limit is the shorter remainder, not the string length. Starting at index 7 of a 14-letter text leaves 7 letters.

> [!watch] Reading a character that is not there
> You compare `ab` with `abc`. The common part has length 2, and `s[a + 2]` lies behind the end of the first piece. It belongs to other text, so the comparison may say anything. First ask whether one piece is used up. The shorter one is then the smaller.

> [!watch] Binary searching a property that flips twice
> "Is there a palindrome of length L?" is not monotone: a palindrome of length 5 need not contain one of length 4. Search odd and even lengths separately.

> [!watch] Comparing hashes of different lengths
> If `a` counts as 0, then `a` and `aa` both have the hash 0, and the program says "equal". A hash does not contain the length. In the binary search, both pieces must have the length `mid`. In a set of strings of different lengths, store the length next to the hash.

> [!watch] Mixing two bases
> `ba` has the hash `2·31 + 1 = 63` with base 31, but `2·37 + 1 = 75` with base 37. If each string object draws its own random base, equal words look different, and every match is missed. Draw the base **once** for the program, and use it for all strings.

> [!watch] Ignoring collisions in all-pairs tests
> One comparison with a modulus near `10^9` goes wrong once in a billion times. But a set of `10^5` hashes against another one makes `10^10` pairs, and about ten false matches are expected. The number of **pairs** counts, not the number of strings. Use a modulus of 61 bits, or two moduli.

### Check yourself

**1. Compute the common prefix length of** `aaaa` **and** `aaab`**, and say which comes first.**

<details class="answer">
<summary>Answer</summary>

The length is 3. The next characters are `a` and `b`, so `aaaa` comes first.

</details>

**2. How many rounds can the search need when the upper bound is 100,000?**

<details class="answer">
<summary>Answer</summary>

At most 17, because 2¹⁷ = 131,072 is the first power of two above 100,001.

</details>

**3. Which comes first,** `ab` **or** `abc`**, and at what point does the method decide?**

<details class="answer">
<summary>Answer</summary>

`ab`. The common length equals the length of `ab`, so the shorter one wins without reading a further character.

</details>

**4. Explain why "do the first k characters agree?" can be binary searched.**

<details class="answer">
<summary>Answer</summary>

Agreement of length k includes agreement of every shorter length. So the answers change from yes to no at most once.

</details>

**5. You binary search on the shared playlist length. What breaks if you hash with base 1?**

<details class="answer">
<summary>Answer</summary>

The hash becomes the sum of the songs, so any reordering matches. The method would report runs that are not in the same order.

</details>

**6. Why is a direct walk sometimes the better choice?**

<details class="answer">
<summary>Answer</summary>

On random text the first mismatch arrives after a few letters. The walk then costs less than 17 rounds of hashing, and it is exact.

</details>

### Change one thing

Compare the stretches at index 1 and index 8 of `banana_bandana` instead. Predict the common length first. The stretches are `anana_bandana` and `andana`, so the answer is 2, and `a` against `d` decides again.
