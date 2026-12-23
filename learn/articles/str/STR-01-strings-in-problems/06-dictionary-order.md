---
id: STR-01.06
title: "Dictionary order"
level: L2
hard: false
prereqs: [STR-01.05]
cues: ["dictionary order", "lexicographic order", "lexicographically smallest", "compare strings", "first difference", "prefix is smaller", "string comparison", "sort strings", "numbers as strings", "concatenation order", "x + y < y + x", "smallest rotation", "ASCII order", "capital before lowercase", "operator< on strings"]
---

### How a dictionary puts words in order

Open a dictionary and look for `apple` and `apply`. Which comes first? You read both words from the left. The first four letters, `appl`, are the same. At the fifth letter, `e` comes before `y`, so `apple` comes first. You did not need the rest of the word.

This is **dictionary order**, also called **lexicographic order**, and every string comparison in C++ uses it: `a < b` for two `std::string` values means "`a` comes before `b` in the dictionary" ([[LNG-11.07]]). It is the order used by `sort` on a vector of strings, by `map<string, ...>`, and by statements that say "print the lexicographically smallest answer".

The rule has two parts, and each one catches beginners:

1. Find the **first position where the two strings differ**. The one with the smaller letter there is the smaller string.
2. If one string ends before any difference appears, the **shorter** string is the smaller. A word comes before its own extensions: `ab` comes before `abc`.

This section builds the comparison by hand so that you see exactly what it does, then uses it for three standard tasks: sorting numbers written as text, finding the smallest rotation of a string, and joining strings into the smallest possible result.

> [!picture]
> **Everyday picture: running a finger down two words at once.** Put two words one above the other and slide a finger from the left, comparing the letters in each column. While the letters match, keep going. At the first column where they differ, stop: the word with the earlier letter in the alphabet is first. If one word runs out of letters while all columns so far have matched, that word is the shorter one, and it comes first, as `ab` comes before `abc`.
>
> | With the two words | In the program |
> |---|---|
> | the column your finger is on | the index `i` |
> | matching letters, keep going | `a[i] == b[i]`, `++i` |
> | the first column that differs | the decisive position |
> | the smaller letter wins | `a[i] < b[i]` makes `a` smaller |
> | one word runs out | `i` reaches the shorter length |
> | the shorter word wins a tie | a prefix is smaller |

![Two comparisons. In the first, apple above apply: the first four letters are marked equal, and the fifth letters e and y are highlighted with the note e is less than y, apple first. In the second, ab above abc: both letters of ab match, and a note says ab ends here, so ab comes before abc.](img/order.svg)

### The idea in plain words

The comparison asks one question at each position, and stops at the first answer that is not "equal". Everything after that position is ignored. That is why `b` is larger than `abc`: the first letters are `b` and `a`, and `b > a`, so the length does not matter.

Letters are compared by their **character codes**. In ASCII, `'A'` to `'Z'` are 65 to 90 and `'a'` to `'z'` are 97 to 122. Two consequences follow. Among lowercase letters, the order is the alphabet. And **every capital letter comes before every lowercase letter**: `Zebra < apple`. Digits come before both, with `'0'` to `'9'` at 48 to 57 ([[LNG-11.03]]).

Because comparison looks at one position at a time, comparing **numbers written as text** gives surprising results. `10` is smaller than `9` as text, because `1 < 9` at the first position. To compare numbers, convert them with `stoi` ([[LNG-11.09]]) or compare by length first and then by text.

For building the smallest string from pieces, comparing the pieces by themselves is not enough. A piece such as `b` is smaller than `ba` in dictionary order, because it is a prefix. Yet joining `ba` before `b` gives the smaller result, `bab` against `bba`. The fix is to compare **how the pieces behave when joined**: put `x` before `y` when `x + y < y + x`.

### The precise version

The comparison by hand:

{{code: STR-01/order.cpp region=compare-strings}}

The loop goes up to the length of the **shorter** string. The first position that differs decides. If the loop ends without a difference, one string is a prefix of the other, and the shorter is smaller. The function returns `-1`, `0` or `1`, like the C function `strcmp`. The library does the same and the program checks that both give the same sign on six pairs.

Joining **nonempty** pieces into the smallest string. Discard empty pieces before calling this helper. They add no characters and would compare as tied with every other piece.

{{code: STR-01/order.cpp region=smallest-join}}

The comparator puts `x` first when `x + y < y + x`. For example, `ba` should precede `b` because `bab < bba`. Concatenation lets us compare the two possible orders directly. The swap argument below shows why this local choice minimises the whole string.

The smallest rotation of a string, by trying all of them:

{{code: STR-01/order.cpp region=smallest-rotation}}

A rotation moves some letters from the front to the back. There are `n` rotations. Each is built with `substr` and compared to the best so far with `min`, using dictionary order.

Here are six comparisons, the join of four pieces, and numbers sorted as text:

{{trace: STR-01/order.trace.md}}

The first table lists six pairs. `apple` before `apply`; `ab` before `abc` (a prefix); `b` after `abc`; `Zebra` before `apple` (capitals first); `10` before `9` (text order, not number order); and `same` equal to `same`. The hand-written function and `std::string` agree on all of them. The second table joins `b`, `ba`, `a`, `ab`: plain sorting gives `aabbba`, the pairwise rule gives `aabbab`, and a search over all orders also gives `aabbab`. The text after it shows `10 100 7 85 9` as the order of the numbers `9, 10, 100, 85, 7` sorted as text. The last line says the join rule matched a search over every order on 600 random cases.

### Example 1 · Reading a comparison

Compare `apple` and `apply`. Positions 0 to 3 match: `a, p, p, l`. At position 4, `e` is less than `y`, so `apple < apply`.

Compare `ab` and `abc`. Both letters of `ab` match the start of `abc`. The loop runs to length 2 and finds no difference. The sizes differ, and `ab` is shorter, so `ab < abc`.

Compare `b` and `abc`. At position 0, `b` is larger than `a`. The comparison stops at once: `b > abc`, even though `abc` is longer.

Compare `Zebra` and `apple`. At position 0, `Z` has code 90 and `a` has code 97, so `Z < a`. `Zebra < apple`. If the statement wants an ordering that ignores case, convert both strings to lowercase first. If it uses plain comparison, the capitals come first.

The library call is the same: `a < b`, `a == b`, or `a.compare(b)`, which returns a negative number, zero or a positive number. Comparison costs up to the length of the shorter string, so sorting `w` strings of length `k` costs `w log w · k` in the worst case.

### Example 2 · Numbers written as text

Sort the numbers `9, 10, 100, 85, 7` as strings. The comparison looks at the first digits: `1` (for 10 and 100) comes before `7`, `8`, `9`. So `10` and `100` come first, and `10 < 100` because it is a prefix. Then `7`, `85`, `9`. The text order is `10 100 7 85 9`. The number order is `7 9 10 85 100`.

This matters in two ways. First, never sort numbers as strings when the order must be numeric. Second, sometimes the text order is exactly what a statement wants, for example "print the numbers in lexicographic order".

To compare two non-negative numbers written as text without converting, compare the **lengths** first (a longer number without leading zeros is larger), and if equal, compare as text. To avoid the problem altogether, read numbers into `int` or `long long`.

When a number is too large for `long long`, text comparison by length and then letters is the standard way to compare big numbers.

### Example 3 · The smallest string from pieces

The pieces are `b`, `ba`, `a`, `ab`. What is the smallest string made by joining all four in some order?

Plain sorting gives `a, ab, b, ba`, joined `aabbba`. Is there a better order? Try `a, ab, ba, b`: `aabbab`. That is smaller, because at position 4, `a` beats `b`.

The pairwise rule says `x` goes before `y` when `x + y < y + x`. For `b` and `ba`: `b + ba = bba` and `ba + b = bab`. Since `bab < bba`, `ba` goes before `b`. The sort with this rule gives `a, ab, ba, b`, and the result `aabbab`, which a search over all 24 orders confirms as the best.

Why does the rule work? Suppose some order has `x` immediately before `y` while `y + x < x + y`. Swap them: the string changes only in those two places, and it becomes smaller. So in a smallest string, every neighbouring pair satisfies `x + y ≤ y + x`. And the rule is a consistent order (if `x` goes before `y` and `y` before `z`, then `x` goes before `z`), so sorting by it reaches such an order. This is the swap argument of [[GRD-01.06]] applied to strings.

A final example uses numbers as pieces: `3, 30, 34, 5, 9`. Plain text sorting gives the order `3 30 34 5 9`, which joins as `3303459`. The rule puts `30` before `3`, because `3 + 30 = 330` and `30 + 3 = 303`, and `303 < 330`. The order `30 3 34 5 9` joins as `3033459`, the smallest.

> [!why]
> **What happens when different pieces tie?** Dictionary order separates `a` from `aa`, but either join gives `aaa`. The join rule only needs a strict weak order. To see why it has one, encode each character by its rank in a base `B` larger than the alphabet. Let `V(x)` be the value of the digits of `x`. The two joins have equal length, so compare `V(x) · B^|y| + V(y)` with `V(y) · B^|x| + V(x)`. Rearranging shows that `x` goes first exactly when `V(x)/(B^|x| − 1) < V(y)/(B^|y| − 1)`. These keys explain why ties are transitive for nonempty pieces. The code compares the joins directly to avoid huge numbers. See [[LNG-15.04]] for the decimal version.

### What it costs

| Task | Time | Memory |
|---|---|---|
| compare two strings | up to the shorter length | none |
| sort `w` strings of length `k` | `w log w · k` | the strings |
| smallest rotation by trying all | `n²` | one string at a time |
| smallest join of `w` pieces | `w log w · (total length)` worst case | the joined string |

The pairwise comparison `x + y < y + x` builds two temporary strings each time, so it is slower than a plain comparison. For a few thousand pieces this is fine. For `2 · 10⁵` pieces of length up to 10, it is still fast. For the smallest rotation, `n²` steps is fine up to a few thousand letters; larger inputs need a linear method that comes later in the course.

Long strings compared many times are the usual source of slowness. If a comparison is made inside a sort, remember that each comparison may read many letters.

### Where the picture breaks

- **A dictionary has only words.** In a program, strings can hold digits, capitals and symbols, and ASCII order decides where they go.
- **A finger moves one column at a time.** The program does the same, but a comparison of two long equal strings reads all of them, so it is not constant time.
- **A dictionary sorts words, not pieces to be joined.** For joining, the order of pieces on their own is not the order that gives the smallest result, as `b` and `ba` show.
- **The picture ignores case.** Real dictionaries mix `Apple` and `apple` together. ASCII order puts all capitals first.
- **Numbers are not words.** Dictionary order on numbers as text differs from numeric order.

### Common mistakes

> [!watch]
> **Sorting numbers as strings.** Symptom: `10` before `9`. Cause: text comparison. Fix: convert to integers, or compare by length first.

> [!watch]
> **Believing the longer string is larger.** Symptom: `abc` considered larger than `b`. Cause: comparing lengths. Fix: the first differing position decides; length matters only for a prefix.

> [!watch]
> **Forgetting that capitals come first.** Symptom: `Zebra` before `apple` in an output that should be alphabetical. Cause: ASCII codes. Fix: lowercase both strings for the comparison if the statement wants it.

> [!watch]
> **Joining pieces after a plain sort.** Symptom: a result that is correct on many tests but not the smallest. Cause: a piece that is a prefix of another (`b`, `ba`). Fix: sort with `x + y < y + x`.

> [!watch]
> **Using** `<=` **in a comparator.** Symptom: a crash or an infinite loop in `sort`. Cause: the comparator is not a strict weak order. Fix: use `<`.

> [!watch]
> **Reading past the shorter string.** Symptom: a crash on `ab` against `abc`. Cause: a comparison loop that runs to the longer length. Fix: loop to `min(a.size(), b.size())`.

> [!watch] **Asking** `s < t` **with two text constants.** Symptom: `"b" < "a"` is sometimes true. Cause: two literals in quotes are plain pointers in C++, so their addresses are compared. Fix: make at least one of them a `string`: `string("b") < "a"`, or use string variables.


### Check yourself

1. **Q1:** Which is smaller, `car` or `cart`? Which is smaller, `cat` or `car`?

<details class="answer">
<summary>Show answer</summary>

`car` is smaller than `cart`, because it is a prefix. `car` is smaller than `cat`, because at position 2 `r` comes before `t`.

</details>

2. **Q2:** Sort `Dog`, `cat`, `Ant`, `bee` in ASCII dictionary order.

<details class="answer">
<summary>Show answer</summary>

Capitals come first: `Ant`, `Dog`. Then the lowercase words: `bee`, `cat`. The order is `Ant Dog bee cat`.

</details>

3. **Q3:** Which goes first when joining `x = 12` and `y = 121`?

<details class="answer">
<summary>Show answer</summary>

`x + y = 12121` and `y + x = 12112`. Since `12112 < 12121`, `y` (121) goes first.

</details>

4. **Q4:** What is the smallest rotation of `cabab`?

<details class="answer">
<summary>Show answer</summary>

The rotations are `cabab`, `ababc`, `babca`, `abcab`, `bcaba`. The smallest is `ababc`.

</details>

5. **Q5:** Why is sorting `b` and `ba` as plain strings and joining them not enough to get the smallest result?

<details class="answer">
<summary>Show answer</summary>

Plain order puts `b` before `ba` (a prefix is smaller), giving `bba`. The other order gives `bab`, which is smaller. The rule has to compare the two joined results.

</details>

6. **Q6:** What is the smallest string that is larger than `ab` and also of length 2? And what is the next string after `ab` if any length is allowed, with letters a to z only?

<details class="answer">
<summary>Answer</summary>

`ac`. If longer strings are allowed, `aba` comes directly after `ab`, since a string stands right before all of its extensions.

</details>

### Variants and extensions

- **Case-insensitive order.** Lowercase both strings before comparing, or compare each pair of letters after folding.
- **Smallest or largest string after deleting letters.** Greedy with a stack: drop a larger letter when a smaller one follows, up to the allowed number.
- **Largest join.** The same rule with the opposite direction: `x + y > y + x`.
- **Order for sorting with ties.** Combine dictionary order with other keys, as in [[GRD-01.05]]: compare lengths first for shortlex order, then letters.
- **Smallest rotation in linear time.** A classic algorithm that uses the prefix function or a two-pointer scheme; it comes in later string topics.
- **The next permutation of a string.** `next_permutation` generates the strings in dictionary order ([[SRC-01.05]]).

### What to practise next

- **Drill 1:** by hand, put these in dictionary order: `bad`, `ba`, `Bad`, `b`, `10`, `9`. Then check with a short program.
- **Drill 2:** write `smallestJoin` and test it against all orders for up to 6 pieces from the alphabet `{a, b}` ([[CON-03.07]]).
- **Drill 3:** for the pieces `5, 50, 56`, find by hand the order giving the smallest joined string, then the order for the largest. Check with a program.

### Quick recap

- Dictionary order compares at the first position where the strings differ. A prefix is smaller than its extensions.
- Letters compare by their codes, so all capitals come before all lowercase letters, and digits come before both.
- Text comparison stops at the first differing character. For example, `"19"` comes before `"2"`, but after `"12"`. For non-negative integers, strip leading zeros, compare lengths, then compare digits if the lengths tie.
- To get the smallest string from nonempty pieces, sort with `x + y < y + x`, which is a swap argument on neighbours.
- The smallest rotation can be found by trying all `n` rotations when `n` is small.
- A comparator uses `<`, never `<=`, and reads only up to the shorter length.
