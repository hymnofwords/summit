---
id: LNG-17.02
title: "string"
level: L1
hard: false
prereqs: [LNG-17.01, LNG-11]
cues: ["string", "string as container", "sort a string", "count characters", "anagram key", "erase remove on string", "palindrome check", "string as map key", "comparison cost", "npos", "substr cost", "find cost"]
---

### Words that use the same letters

A word game asks you to group words that are made of the same letters: `listen` and `silent`, `tea` and `eat`, `evil` and `vile`. A first attempt compares every pair of words letter by letter and counts how often each letter appears. It works, but it is long, and it repeats work for every pair.

There is a neat way to see it. If you put the letters of each word in alphabetical order, `listen` becomes `eilnst`, and so does `silent`. Two words are made of the same letters exactly when their sorted forms are equal. One `sort` call per word gives you a **key**, and equal keys mean equal groups.

This trick is possible because a `string` is more than a piece of text. It is a **container of characters**, a close cousin of `vector<char>`, and every tool of the standard library that works on a range of elements works on it as well. In [[LNG-11]] you learned the string operations that belong to the type: `substr`, `find`, `+=`, and the conversions. This section shows the other half: the string as an object in the toolbox. You can sort it, count in it, filter it, compare it with itself, and use it as a **key** in the containers of the next sections, where its cost matters.

> [!picture]
> **Everyday picture: a rack of letter tiles.** In a word game, a player holds tiles in a row on a rack. The player may sort the tiles in alphabetical order, count how many tiles show a given letter, remove all the tiles of one letter, or read the rack from the right. The tiles themselves do not change. Two racks hold anagrams exactly when their sorted tiles read the same.
>
> | On the rack | In C++ |
> |---|---|
> | A row of tiles | the characters of a `string`, as one block of memory |
> | Putting the tiles in alphabetical order | `sort(s.begin(), s.end())` |
> | Counting the tiles that show `e` | `count(s.begin(), s.end(), 'e')` |
> | Taking away all the spaces | `s.erase(remove(s.begin(), s.end(), ' '), s.end())` |
> | Reading the rack from the right | `s.rbegin()`, `s.rend()`, or `reverse` |
> | The sorted rack as a label | a **key** for `map` and `set` |
> | Comparing two racks | `a == b` and `a < b`, which read tile by tile |

![listen and silent both turn into the key eilnst when their letters are sorted](img/letters.svg)

### The idea in plain words

A `string` stores its characters in one block, exactly as a `vector<char>` does. It has `begin()` and `end()`, and it has `size()`, `push_back`, `pop_back` and `back()`. So the whole family of algorithms from the library takes strings without any change. The algorithms are the subject of [[LNG-17.08]]. The only difference to learn is that a string has its own extra members: `find`, `substr`, `+`, `+=`, and a few more.

When the same job can be done by a member and by a general algorithm, prefer the **member** for searching in a string. `s.find('e')` and `find(s.begin(), s.end(), 'e')` give the same result, but they return different things: the member gives an index (or `npos`), the algorithm gives an iterator.

### The precise version

Here are four small tools that show the string as a container.

{{code: LNG-17/snippets.cpp region=string-as-container}}

- `sortedKey` takes the string by value, so it sorts a copy, and returns it. `sortedKey("listen")` is `"eilnst"`, and so is `sortedKey("silent")`. A call on an already sorted string does not change it.
- `countVowels` counts with a condition. `count_if` walks over the characters and counts those for which the lambda returns `true`. The test `string("aeiou").find(c) != string::npos` asks "is `c` one of the five letters?".
- `withoutSpaces` is the erase–remove idiom of [[LNG-17.01]], applied to characters.
- `isPalindrome` compares the first half of the string with the second half read backwards. `s.rbegin()` starts at the last character and walks to the left. The call `equal(first1, last1, first2)` checks the first half, `s.begin()` up to `s.begin() + s.size() / 2`, against the reversed string. For an odd length, the middle character is skipped, which is right, because it is its own mirror image.

Check `isPalindrome("level")` by hand. The size is `5`, so the first half is `5 / 2 = 2` characters: `l`, `e`. The reversed string reads `l`, `e`, `v`, … So the pairs are `(l, l)` and `(e, e)`. Both match, and the answer is `true`. For `"abca"` the pairs are `(a, a)` and `(b, c)`; the second fails.

### Example 1: groups of anagrams

Now the word game. Read a list of words, and group the positions of words that are made of the same letters:

{{code: LNG-17/snippets.cpp region=map-group}}

The map `g` has the sorted word as its key. The value is a vector with all positions of words that have this key. For the words `eat tea tan ate nat`, the keys are `aet` for positions `0, 1, 3` and `ant` for positions `2, 4`. The map keeps the keys in alphabetical order, so the groups are printed in the order `aet`, then `ant`.

The map is the subject of [[LNG-17.05]]. For now, read `g[key].push_back(i)` as: "find the group with this key, creating an empty one if needed, and add `i` to it". The work for one word of length `L` is `O(L log L)` for the sort and a number of comparisons in the map. We come back to the second part below.

The same idea gives you tools well beyond the game. Any time two strings must be treated as equal under some rule, ask: what is a *canonical form* of a string, one that is the same for all strings I want to treat as equal? The sorted letters are one such form. Others are: all letters in lower case, the digits only, or the string with the first occurrence of each letter numbered.

### Example 2: filtering and counting

How many vowels does `education` contain? Which string results from `"a b  c"` after the spaces are removed? The two functions above answer both. For `education`, the vowels are `e`, `u`, `a`, `i`, `o`: five. `count_if` visits each of the nine letters once. For `"a b  c"`, `remove` keeps `a`, `b`, `c` at the front and returns the iterator after them; `erase` then cuts off the leftover tail. The result is `"abc"`.

A tally of all letters is better done with an array of 26 counters ([[LNG-11.03]]), which costs `O(n)` for any `n`. `count` in a loop over all 26 letters would cost `26 n`.

### Example 3: what a string costs as a key

Maps and sets compare keys all the time. Comparing two integers takes one step. Comparing two strings takes as many steps as they have equal characters at the start, plus one. The comparison stops at the first difference. For two strings that share a long prefix, it must read the whole prefix.

This program counts how many characters the comparisons of a `set<string>` look at. It inserts 1000 strings that all begin with a long run of `a`:

{{trace: LNG-17/key-cost.trace.md}}

Look at the last column. For strings of length `1000`, each comparison looks at about `1000` characters. The number of comparisons is the same for all four rows, because it depends on the number of strings, not on their length. The total work grows in proportion to the length of the strings: `O(L)` per comparison.

So a `set<string>` or `map<string, …>` with `n` entries of length `L` takes `O(L log n)` per operation. For a million short words, this is a good price. For a hundred strings of length `10^5` each, it is `10^5 · 7` characters per lookup, which is fine too, because the input itself already holds `10^7` characters. The cost matters when the strings are long *and* many *and* share long prefixes. In a contest, the total input length is usually bounded by `10^6`, so that the total cost stays below about `20 · 10^6` characters. The sum over all words of `L log n` can never exceed `(total length) · log n`.

> [!why]
> **Why equal prefixes make a comparison slow.** The rule for the order of two strings is: look at the first position where they differ, and let that character decide. The only way to know that no earlier position differs is to look at every earlier position. So the computer must read the shared prefix in full. If two strings are equal, it must read all of them to say so. Strings that differ at the first character are decided at once. This is why random words are cheap to compare, and why strings like `aaaa…ab` and `aaaa…ac` are the expensive case. The test makers know this and sometimes use it on purpose.

### What it costs

| Operation on a string of length `n` | Cost |
|---|---|
| `s[i]`, `s.size()`, `s.back()` | `O(1)` |
| `s += c`, `s.push_back(c)` | `O(1)` on average |
| `s += t` | `O(|t|)` on average |
| `s + t` | `O(|s| + |t|)`, a new string is built |
| `s.substr(i, len)` | `O(len)`, a copy is made |
| `s.find(t)` | `O(n · |t|)` in the worst case, often much less |
| `s == t`, `s < t` | `O(min(|s|, |t|))` |
| `s.insert(i, c)`, `s.erase(i)` | `O(n − i)` |
| `sort(s.begin(), s.end())` | `O(n log n)` |
| `reverse`, `count`, `find` on the range | `O(n)` |

Memory is one byte per character plus a little. A string of up to 15 characters is stored inside the string object itself, without a separate buffer, which is why many short strings are cheap.

A common speed trap is `s = s + c` in a loop. Each round builds a whole new string and copies the old one, so `n` rounds cost `n²/2` characters. The right form is `s += c`, as [[LNG-11.05]] measured. The fix for substrings is `string_view`, which looks at a part of a string without copying it ([[LNG-11.10]]).

### Where the picture breaks

A rack of tiles has no notion of position beyond the order you see. A string is **ordered data**: `ab` and `ba` are different strings, and the order of two strings (`<`) is lexicographic, like a dictionary. This order has traps that tiles do not have: `"Z" < "a"` because capital letters have smaller codes, and `"10" < "9"` because the character `1` is smaller than `9`.

Also, the tiles on a rack are a few. A string can hold millions of characters, and an operation that looks cheap, such as `substr` or `+`, copies them. The picture of "only rearranging tiles" suggests that nothing is copied. Often something is.

### Common mistakes

> [!watch]
> `sort(s)` **and** `reverse(s)`. Symptom: a compile error with a long message about `begin`. Cause: the algorithms take two iterators (the C++20 `ranges::sort(s)` is the exception). Fix: `sort(s.begin(), s.end());`.

> [!watch]
> **Comparing** `s.find(x)` **with a signed number.** Symptom: wrong results or a compiler warning about signedness. Cause: `find` returns an unsigned `size_t`, and `string::npos` is the largest such number. Fix: compare with `string::npos`, and do not store the result in an `int` that is later compared with `size()`.

> [!watch]
> **Why did the size stay the same?** `remove` returns a new logical end. The prefix before it contains the non-space characters in order. The remaining elements are valid but their values are unspecified. Cut off that tail with `auto last = remove(s.begin(), s.end(), ' '); s.erase(last, s.end());`

> [!watch]
> **Adding two characters.** Symptom: an unexpected number instead of text. Cause: `'a' + 'b'` is an `int` (`195`), not the string `"ab"`. Fix: start with a string: `string(1, 'a') + 'b'`, or use `+=` on a string variable.

> [!watch]
> **Using** `substr` **with a start past the end.** Symptom: the program stops with `std::out_of_range`. Cause: `s.substr(pos)` throws if `pos > s.size()`. Fix: check `pos <= s.size()` first. A `pos` equal to the size returns an empty string and is allowed.

> [!watch]
> **Long strings as keys, without thinking.** Symptom: a solution with the right idea is too slow when the input has few but very long strings with the same prefix. Cause: each comparison costs the length of the shared prefix. Fix: replace the key with a short number if possible (a hash, a rank from sorting once), or reduce the number of operations.

> [!watch] `getline` **right after** `cin >> n`. Symptom: the first line read is empty, and all others are shifted by one. Cause: `>>` stops before the line break, and `getline` takes the rest of that line, which is nothing. Fix: call `cin.ignore()` once between them, or write `getline(cin >> ws, s)` if lines do not begin with spaces.


### Check yourself

1. **Q1:** What is `sortedKey("tea")`?

<details class="answer">
<summary>Show answer</summary>

`"aet"`. The letters `t`, `e`, `a` in alphabetical order are `a`, `e`, `t`.

</details>

2. **Q2:** How many characters does `isPalindrome` compare for `"abcba"`?

<details class="answer">
<summary>Show answer</summary>

Two: the first half has `5 / 2 = 2` characters, `a` and `b`. The middle `c` is not compared. The pairs `(a, a)` and `(b, b)` match.

</details>

3. **Q3:** Why does `s = s + c` in a loop of `n` rounds take about `n²/2` steps?

<details class="answer">
<summary>Show answer</summary>

Each `s + c` builds a new string by copying all characters of `s`, which has length `0, 1, 2, …, n − 1`. The sum is `n (n − 1) / 2`.

</details>

4. **Q4:** What does `s.find('z')` return if there is no `z` in `s`?

<details class="answer">
<summary>Show answer</summary>

`string::npos`, the largest value of `size_t`. It is not `-1` as a signed number, although it equals `-1` after conversion to an unsigned type.

</details>

5. **Q5:** A `set<string>` holds `n` strings of length `L`. What does one `insert` cost at most?

<details class="answer">
<summary>Show answer</summary>

About `L · log₂ n` character comparisons: `log₂ n` key comparisons, each reading up to `L` characters.

</details>

6. **Q6:** Which is smaller as a `string`: `"9"` or `"10"`? And how would you compare them as numbers?

<details class="answer">
<summary>Answer</summary>

`"10"`, because strings are compared from the first character on, and `'1'` comes before `'9'`. As numbers without leading zeros, compare the lengths first, and only for equal lengths the strings. Or convert them with `stoll`.

</details>

### Variants and extensions

- **Sorting strings.** `sort(v.begin(), v.end())` on a `vector<string>` uses `<`, so it takes `O(n L log n)` in the worst case. For words with `L ≤ 10`, it is very fast.
- `ranges` **and views.** In C++20, `ranges::sort(s)` takes the string directly, and `s | views::reverse` is a lazy reversed view.
- `char` **arithmetic.** `c - 'a'` turns a lower-case letter into an index from `0` to `25` ([[LNG-11.03]]). It is the base of all frequency tables for letters.
- `ostringstream` **and** `stringstream`. They build and split strings by formatting rules. They are slow compared with `+=`, but they are convenient for parsing a line into words ([[LNG-11.02]]).
- `to_string` **and** `stoi`. They convert between numbers and strings. The cost is the number of digits ([[LNG-11.09]]).
- **Hashing.** To compare many long strings fast, turn each into a number with a rolling hash. This is a topic of its own.

### What to practise next

- **Drill 1:** write a function that returns `true` if two strings are anagrams, in two ways: with `sortedKey`, and with an array of 26 counters. Compare the cost for `n = 10^6`.
- **Drill 2:** read `n` words and print how many *groups* of anagrams there are. Use a `set<string>` of keys.
- **Drill 3:** run the key-cost program with strings that differ in the first character, not the last, and compare the last column.

### Quick recap

- A `string` stores characters in order. Use `s.begin()` and `s.end()` with the same range tools you used on a vector of characters.
- `sort`, `count`, `count_if`, `reverse`, `erase(remove(…))` and `equal` with `rbegin` cover most string jobs.
- The sorted letters of a word are a key for anagrams. The same idea works for any canonical form.
- Comparing two strings costs the length of their shared prefix. A `set<string>` operation costs `O(L log n)`.
- `s = s + c` in a loop is `O(n²)`. Use `+=`.
- `find` returns `npos`, an unsigned number. Compare with `string::npos`.
