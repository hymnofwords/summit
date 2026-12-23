---
id: STR-01.05
title: "Two indexes through a string"
level: L2
hard: false
prereqs: [STR-01.04]
cues: ["two indexes", "two pointers", "left and right", "sliding window", "window on a string", "reverse in place", "split words", "parse by hand", "grow and shrink the window", "at most k", "monotone window", "each index moves forward once", "linear scan", "start and end of a word", "invariant"]
---

### One index is often not enough

Many string tasks cannot be done with a single loop variable. To split a sentence into words, one index must find where a word begins, and another must find where it ends. To check a palindrome, one index starts at the front and another at the back. To find the longest piece of a text that satisfies a rule, one index marks the left edge of the piece and another marks the right edge.

The pattern is called **two indexes** (or two pointers). It is not a new data structure. It is a way of walking through a string that keeps the total work at about `n` steps, even when the problem sounds like it needs to look at every pair of positions, which would be `n²`.

There are two common shapes:

- **Opposite ends.** The indexes start at the two ends and move towards each other. Palindrome checks and reversal work like this ([[STR-01.03]]).
- **Same direction.** Both indexes move left to right, with one chasing the other. Splitting into words and sliding windows work like this.

This section covers the second shape in detail, because it is where the technique saves the most time.

> [!picture]
> **Everyday picture: a magnifying glass sliding along a line of text.** You hold a magnifying glass over a line of print. The glass has a left edge and a right edge. You may push the right edge forward to take in more letters, and you may push the left edge forward to drop letters from the view. You never pull either edge backwards. At every moment, the letters inside the glass are the **window**. If the window holds more than you are allowed, you push the left edge forward until it is fine again.
>
> | With the magnifying glass | In the program |
> |---|---|
> | the left edge of the glass | the index `left` |
> | the right edge of the glass | the index `right` |
> | the letters inside the glass | the window `s[left..right]` |
> | pushing the right edge forward | `++right`, the window grows |
> | pushing the left edge forward | `++left`, the window shrinks |
> | a rule about what may be inside | the **condition** on the window |
> | never pulling an edge back | both indexes only move forward |

![The string education with the letters ducat highlighted as the window. Markers below show the left index under d and the right index under t. The vowels e, u, a, i and o are labelled. A note says at most 2 vowels are allowed, and this window has u and a, so it is allowed.](img/window.svg)

### The idea in plain words

The key fact is that **each index only moves forward**. If `left` can move from 0 to `n` at most once, and `right` can move from 0 to `n` at most once, the total number of moves is at most `2n`, however clever the loop looks. A nested loop would do `n²` steps; two indexes that never back up do `2n`.

For a sliding window to work, the condition must be **monotone**: if a window is allowed, every smaller window inside it is allowed too. "At most `k` vowels" is monotone: removing letters can only lower the number of vowels. Then the plan is:

1. Move `right` forward by one, adding the new letter to the window.
2. While the window breaks the rule, move `left` forward by one, removing letters, until it is allowed again.
3. Now `s[left..right]` is the **longest allowed window that ends at** `right`. Record it.

Why is that the longest one ending at `right`? When `left` stops, the window is allowed, and the last step of `left` was made because the window before that step was not allowed. Since the condition is monotone, no window starting earlier can be allowed.

For **splitting into words**, the idea is the same without a condition: `i` marks where a word starts and `j` runs on to where it ends. After the word is taken, `i` jumps to `j`.

### The precise version

First, reversing each word of a sentence in place. The outer loop finds each word, and `std::reverse` flips it.

{{code: STR-01/twoidx.cpp region=reverse-words}}

At the top of the loop `i` stands on a character. If it is a space, step over it. Otherwise it is the start of a word. The inner loop moves `j` right until it reaches a space or the end, so `s[i..j)` (from `i` up to but not including `j`) is exactly one word. After reversing it, `i` jumps to `j`. Each character is visited a constant number of times.

Splitting into words by hand has the same skeleton:

{{code: STR-01/twoidx.cpp region=split-words}}

The first inner loop skips any number of spaces. The second finds the end of the word. The check `j > i` guards against a string that ends in spaces, where no word is left. Several spaces in a row, or spaces at the start and end, are all handled.

Now the window. The longest substring with at most `k` vowels:

{{code: STR-01/twoidx.cpp region=window-vowels}}

For each `right`, the new letter is added: if it is a vowel, the vowel count goes up. If the count now exceeds `k`, the inner `while` moves `left` forward and subtracts any vowel it passes over, until the count is at most `k`. The window length is `right - left + 1`. The variable `best` keeps the maximum.

The trace follows the window through `education` with `k = 2`:

{{trace: STR-01/twoidx.trace.md}}

Each row shows the right index, the window after shrinking, the number of vowels inside it, and the best length so far. The window grows over `e`, `ed`, `edu` (two vowels, `e` and `u`) and `educ`. At `right = 4` the letter `a` makes three vowels, so `left` moves past `e` and the window becomes `duca`. At `right = 5` the window is `ducat` with vowels `u` and `a`: length 5, the best. The later rows shrink back to two vowels each time and never beat 5. The line below the table says the window scan matched checking every substring on 500 random strings. The last table compares the cost: for `n = 100000`, about `1.7 · 10¹⁴` steps for checking every substring against `200000` for the window scan.

### Example 1 · Reversing the words

Take `the quick  fox` (with two spaces between `quick` and `fox`). The result should be `eht kciuq  xof`: each word reversed, all spaces unchanged.

The loop starts with `i = 0`. The letter `t` is not a space, so a word starts. `j` runs to 3 (the space), the word is `the`, which is reversed to `eht`, and `i` jumps to 3. The space at 3 is stepped over. Then `quick` runs from 4 to 9, reversed to `kciuq`. The two spaces are stepped over one at a time. Then `fox` is reversed.

If you instead reverse the whole string and then reverse each word, you get the words in reverse **order** as well. These are two different tasks, so check the statement for which is asked. Reversing a whole string is `reverse(s.begin(), s.end())` ([[LNG-11.08]]).

### Example 2 · Splitting by hand

Why split by hand when `cin >> word` does it for free? Because the input may arrive as one long line, and because other separators are not spaces: commas, dashes, slashes. You can swap the single test `s[i] == ' '` for any rule that says whether a character belongs to a word.

Take `  a  bc d ` (two spaces, `a`, two spaces, `bc`, a space, `d`, a space). The loop skips the leading spaces, finds `a` from 2 to 3, skips two spaces, finds `bc` from 5 to 7, skips a space, finds `d` from 8 to 9, and stops at the trailing space. The words are `a`, `bc`, `d`.

For a line that holds only spaces, the first inner loop runs `i` to the end, `j` equals `i`, nothing is added, and the result is empty. The condition `j > i` is what prevents an empty "word" from being pushed.

Reading with `getline` and then splitting is the usual pattern when a line has an unknown number of words ([[LNG-11.02]]). A `stringstream` does the same split in one line, and it is worth knowing too; the hand-written loop is the version that generalises to other separators.

### Example 3 · The longest window with few vowels

Find the longest substring of `education` that has at most 2 vowels. The string is `e d u c a t i o n`, with vowels at positions 0, 2, 4, 6 and 7.

- `right = 0`: window `e`, 1 vowel. Best 1.
- `right = 1`: window `ed`, 1 vowel. Best 2.
- `right = 2`: window `edu`, 2 vowels. Best 3.
- `right = 3`: window `educ`, 2 vowels. Best 4.
- `right = 4`: add `a`, 3 vowels. Too many. Move `left` past `e` (vowels drop to 2). Window `duca`, length 4.
- `right = 5`: add `t`. Window `ducat`, 2 vowels, length 5. Best 5.
- `right = 6`: add `i`, 3 vowels. Move `left` past `d`, then `u` (vowels drop to 2). Window `cati`, length 4.
- `right = 7`: add `o`, 3 vowels. Move `left` past `c`, `a` (vowels drop to 2). Window `tio`, length 3.
- `right = 8`: add `n`. Window `tion`, 2 vowels, length 4.

The answer is 5, from `ducat`.

Notice that `left` never moved back: it went from 0 to 1 (past `e`), then to 3 (past `d` and `u`), then to 5 (past `c` and `a`)... The total moves of `left` are at most `n`, and the same for `right`. That is the argument for linear time.

> [!why]
> **Why the window needs a monotone condition.** The shrink step moves `left` forward and never looks back. That is only safe if no window that starts earlier than the new `left` could have been better. If the rule is monotone (allowed windows stay allowed when shrunk), a window that was too big at `left` is also too big for any earlier start with the same end, so skipping those starts loses nothing. A rule like "exactly `k` vowels" is *not* monotone, and a plain window fails. The usual fix is to count "at most `k`" and "at most `k − 1`" and subtract.

### What it costs

| Task | Time | Memory |
|---|---|---|
| reverse each word | `n` | in place |
| split into words by hand | `n` | the words |
| longest window under a monotone rule | `n` | a few counters |
| the same by trying every substring | `n²` to `n³` | none |

Each index moves at most `n` steps, so a window scan is at most `2n` steps in the loop, plus the cost of testing the condition. Keep that test cheap: maintain a counter and update it as letters enter and leave, rather than recomputing it from scratch. Recomputing would make every step cost the window length and bring the `n²` back.

For `n = 10⁶` the window scan is a few milliseconds.

### Where the picture breaks

- **A magnifying glass can move back.** In the algorithm, an index that went forward does not return. If a problem needs that, the two-index method does not apply.
- **The glass sees everything inside.** The program sees only the counter. A rule that depends on the *contents* in a complicated way (for example "the window is a palindrome") is not monotone, and a plain window does not work.
- **The picture suggests windows are always contiguous.** They are. A rule about subsequences needs other tools ([[STR-01.04]]).
- **Both edges are free to move.** In some problems one edge is tied to the other by a fixed width, which is the **fixed window** case of [[STR-01.02]]: the window slides by one with a constant length.
- **A glass has no state.** The loop keeps counters about what is inside. Forgetting to update them when a letter leaves is the usual bug.

### Common mistakes

> [!watch]
> **Forgetting to update the counter when** `left` **moves.** Symptom: the window never becomes allowed again, or the answer is too small. Cause: the shrink loop moves `left` but does not subtract the letter that leaves. Fix: subtract inside the same statement that advances `left`.

> [!watch]
> **Using** `if` **instead of** `while` **for the shrink.** Symptom: wrong answers when one new letter forces several left steps. Cause: only one step of shrinking. Fix: `while (condition is broken)`.

> [!watch]
> **Computing the window length as** `right - left`. Symptom: every answer is one too small. Cause: both ends are included. Fix: `right - left + 1`.

> [!watch]
> **Not stopping a word at the end of the string.** Symptom: a crash or garbage at the last word. Cause: the inner loop reads `s[j]` with `j == n`. Fix: test `j < s.size()` before reading.

> [!watch] Storing an empty word
> For `"hi "` with a space at the end the last start stands behind the text, and the word has the length 0. The count of words is one too large. Store a word only if its end lies behind its start: `if (j > i)`.

> [!watch]
> **Applying a window to a rule that is not monotone.** Symptom: correct on small tests, wrong on others. Cause: shrinking assumes smaller windows stay allowed. Fix: prove the rule is monotone, or use another method.

> [!watch] **Moving both ends at once.** Symptom: the longest window is missed. Cause: after a bad letter, `left = right = right + 1` jumps over everything, although a shorter part of the old window was still good. For `abcb`, `cb` belongs to a good window. Fix: move only `left`, step by step, until the rule holds again.


### Check yourself

1. **Q1:** Why is the total work of a window scan at most about `2n`?

<details class="answer">
<summary>Show answer</summary>

Each of `left` and `right` only moves forward and cannot pass `n`, so each makes at most `n` moves. The two together make at most `2n` moves.

</details>

2. **Q2:** For `abcde` with at most 1 vowel allowed, what is the longest window?

<details class="answer">
<summary>Show answer</summary>

The vowels are `a` (position 0) and `e` (position 4). The window `bcd` has none, and `abcd` has one (`a`), so it is allowed with length 4. Likewise `bcde` has one vowel. The longest is length 4.

</details>

3. **Q3:** What does `splitWords("a  b")` return, and what would go wrong without the `j > i` test at the end?

<details class="answer">
<summary>Show answer</summary>

The result contains `"a"` and `"b"`. The space-skipping loop consumes both spaces between them. To expose the missing guard, try `"a  "` instead. After the final spaces, both indices equal the string length. The test `j > i` prevents adding a word of length zero.

</details>

4. **Q4:** Why is "exactly 2 vowels" not a monotone rule for a window?

<details class="answer">
<summary>Show answer</summary>

Shrinking a window with exactly 2 vowels can give a window with 1 or 0 vowels, which is not allowed. So a smaller window inside an allowed one need not be allowed.

</details>

5. **Q5:** In the shrink loop, what must happen to the counter each time `left` moves?

<details class="answer">
<summary>Show answer</summary>

The letter at the old `left` leaves the window, so if it was a vowel, the vowel count must go down by one. Then `left` advances.

</details>

6. **Q6:** What is the longest stretch of `abcbad` without a repeated letter? Give its start and end.

<details class="answer">
<summary>Answer</summary>

`cbad`, positions 2 to 5, length 4. When the second `b` arrives, `left` moves to 2. After that, `a` and `d` are new.

</details>

### Variants and extensions

- **Longest window with at most** `k` **different letters.** The counter tracks how many letters have a nonzero count in a 26-cell table; the shrink loop removes letters until it is at most `k`.
- **Shortest window that contains certain letters.** The condition is "has everything needed", which becomes true when the window grows, so the loop shrinks while it is still true.
- **Number of windows under a rule.** For each `right`, every start from `left` to `right` is allowed, so add `right - left + 1`.
- **Exactly** `k`. Count windows with at most `k` and subtract those with at most `k − 1`.
- **Opposite-end pointers on sorted data.** The same idea finds pairs with a given sum in a sorted array ([[SRC-02]]).
- **Merging two sorted strings.** One index in each string, always advancing the one with the smaller letter.

### What to practise next

- **Drill 1:** by hand, run the window with `k = 1` on `banana`, and write the table of `right`, the window and the best length.
- **Drill 2:** write `longestWithFewVowels` and test it against the brute force that checks every substring, for 1,000 random strings ([[CON-03.07]]).
- **Drill 3:** write `splitWords` for the separator `,` instead of a space, and test it on `a,,b,` and on an empty string. State the expected result before running.

### Quick recap

- Two indexes that never move backwards give a linear scan, because each moves at most `n` times.
- Opposite-end pointers suit palindromes and reversal. Same-direction pointers suit word splitting and windows.
- A sliding window grows on the right and shrinks on the left while a **monotone** rule is broken.
- Keep a counter of what is inside the window and update it on every move of either index.
- The window length is `right - left + 1`. Use `while`, not `if`, for the shrink.
- If the rule is not monotone, the plain window fails, so check before you use it.
