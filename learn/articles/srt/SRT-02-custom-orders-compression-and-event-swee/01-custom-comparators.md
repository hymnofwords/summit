---
id: SRT-02.01
title: "Custom comparators"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["custom comparator", "sort with a lambda", "operator<", "strict weak ordering", "comparator returns true for equal", "sort by two keys", "sort descending", "std::tie comparator", "sort structs", "comparator crashes sort", "tie-break", "sort pairs by second", "greater<>", "comparator by const reference", "irreflexive"]
---

> [!story] The judge's rule card
> A village fair runs a pie contest. Each pie gets two scores from the judges, one for taste and one for the crust, and carries an entry number. The prize list is simple to say: the pie with the best taste wins. But three pies score 9 for taste. What now? The head judge writes a rule card. **First, higher taste. If that is equal, higher crust. If that is still equal, the lower entry number.** With the card, any two different pies have exactly one winner, and the whole table can be ordered by comparing two pies at a time.
>
> A computer that sorts needs the same card. `sort` on plain numbers has the card "smaller first" built in. For anything else (pies, teams, intervals, strings by length) you write the card yourself. That card is a **comparator**. Most wrong answers in sorting problems come from a card that is almost right.

[[SRT-01]] showed how sorting works and what it costs. This section is about the other half: telling `sort` what "before" means. You will write the three common forms (an `operator<`, a lambda, a tuple), learn the one rule every comparator must obey, and see what happens when it does not.

### The picture: the pie contest rule card

> [!picture] A rule card that ranks the pies
> The judge takes two pies and answers one question: "does this pie come strictly before that one?" The card is read from the top. The first rule on which the pies differ decides. If no rule separates them, the answer is "no" in both directions, and the pies count as equal. The card must give the same answer every time, and it must never say that a pie beats itself.
>
> | At the fair | In C++ |
> |---|---|
> | the rule card | the comparator `comp(a, b)` |
> | "does pie A come strictly before pie B?" | `comp(a, b)` returns `true` |
> | rules read from the top, first difference decides | the `if (x != y) return x < y;` chain |
> | "taste, higher first" | a `>` on that field |
> | two pies the card cannot separate | equal elements: `comp(a, b)` and `comp(b, a)` are both `false` |
> | a pie never beats itself | `comp(a, a)` must be `false` |
> | the table, after judging | the sorted array |

![Four pies arrive in the order 4, 9, 7, 3 with taste and crust scores. After sorting with the rule card the order is 7, 3, 9, 4. Pies 3 and 9 have equal scores, so the lower entry number comes first.](img/rulecard.svg)

### The idea in plain words

`sort(first, last, comp)` calls `comp(a, b)` many times. The call means: **"must** `a` **be placed before** `b`**?"** The answer `true` means "yes, strictly before". The answer `false` means "no, not before". It does not mean "after". When `comp(a, b)` and `comp(b, a)` are both false, the two elements are **equivalent** for the purpose of this sort: they may end up in either order.

For `sort` to work, the card must follow four rules. Together they are called a **strict weak ordering**.

1. **Irreflexive.** `comp(a, a)` is `false`. No element comes before itself.
2. **Asymmetric.** If `comp(a, b)` is `true`, then `comp(b, a)` is `false`. Two elements cannot each come before the other.
3. **Transitive.** If `comp(a, b)` and `comp(b, c)` are `true`, then `comp(a, c)` is `true`. "Before" chains.
4. **Transitive equivalence.** If `a` and `b` are equivalent, and `b` and `c` are equivalent, then `a` and `c` are equivalent. "Cannot be told apart" chains too.

You do not have to prove these for every comparator. A comparator built as "compare the first key; if they differ, answer with it; otherwise move to the next key; at the end return `false`" satisfies all four automatically, as long as each single key is compared with a plain `<` or `>`. The danger comes from shortcuts.

There are three common ways to hand the card to the library.

- `operator<` **inside the struct.** The type then has a natural order, and `sort`, `set`, `map`, `priority_queue` and `min`/`max` use it without further help. [[book:GCP:64|(GCP §4.1)]] shows this form for a point with `x` and `y`.
- **A lambda (or function) passed to one call.** Good for a one-off order. It can capture arrays, so you can sort indices by a key stored elsewhere ([[LNG-19.04]]).
- `std::tie` **or a tuple.** A tuple compares its fields in order, which is exactly "first difference decides". To reverse one key, swap the sides of that key between the two tuples.

For a descending sort of simple values, `greater<int>()` is shorter than a lambda. In containers, the comparator is part of the type: `set<int, greater<int>>`. A `priority_queue` is the odd one out: its comparator says which element is *lower* priority, so with `less` (the default) the **largest** element is on top ([[LNG-18.05]]).

### A tiny example by hand

Six teams, ordered by the rule card: higher score, then lower penalty, then name. Each row shows the rule that put the team in its place.

{{trace: SRT-02/cmp-tiebreak.trace.md}}

Walk down it.

- `kim` and `zed` both have score 5 and penalty 200. The first two rules do not separate them, so the name decides, and `kim` comes first. They share rank 1.
- `bo`, `ana` and `mia` all have score 4. The penalty separates `bo` (90) from the others (120).
- `ana` and `mia` tie again on both numbers, and the name puts `ana` first.
- The rank column counts the teams that are **strictly better** on score and penalty, plus one. `ana` and `mia` share rank 4 because three teams are better. The next team gets rank 6, not 5.

### The precise version

**Operator inside the struct.** The `const` after the parameter list matters: the library calls the operator on `const` objects.

{{code: SRT-02/snippets.cpp region=cmp-operator}}

The comparison reads: if the `x` values differ, the smaller `x` is first. Otherwise the smaller `y` is first. For two equal points both branches say `false`.

**A comparator for one call.** Take the parameters by `const&`. If they are `string` and you take them by value, every comparison copies two strings. On my PC, sorting 500,000 random strings of 20 to 30 letters took about 1.07 seconds with a by-value comparator and about 0.18 seconds with `const&`.

{{code: SRT-02/snippets.cpp region=cmp-lambda}}

The lambda sorts by length first, and alphabetically when the lengths are equal. For `pear`, `fig`, `apple`, `kiwi` and `date` the result is `fig date kiwi pear apple`.

**Tuples with** `std::tie`. The shortest way to write several keys.

{{code: SRT-02/snippets.cpp region=cmp-tie}}

The left tuple holds `b`'s score and `a`'s penalty and name. The right tuple holds `a`'s score and `b`'s penalty and name. So the first comparison is `b.score < a.score`, which says that `a` has the higher score and must come first. The other two keys are the normal way round and give "smaller first". This trick works for any mix of ascending and descending keys. It is also the safest form, because the library's tuple comparison is already a correct strict weak order.

**The comparator that looks right and is wrong.**

{{code: SRT-02/snippets.cpp region=cmp-bad-shape}}

With `<=`, two equal numbers each "come before" the other. `std::sort` is allowed to assume that never happens. Its inner loops stop when they meet an element that does not satisfy the test. With `<=` an element equal to the pivot satisfies the test on both sides, so the loops can run past the end of the array. The checking build of the library notices at once.

{{code: SRT-02/cmp-bad.run.md}}

The first line shows that the program was sorting fifty equal numbers. The second block is the library stopping it: "comparison doesn't meet irreflexive requirements". In a normal build there is no message. The program may crash, loop, or work by luck on small inputs and fail on a large judge test. That luck is why the bug survives samples.

### Why it works

**Why the rules are needed.** Sorting algorithms rely on a few facts. A partition step picks a pivot and moves every element that comes before it to the left and every other element to the right. The step is only meaningful when "before the pivot" is one consistent set of elements. If `comp(a, b)` can be true for both orders, an element may belong to both sides. If the relation is not transitive, there may be no sorted order at all: with `a < b`, `b < c` and `c < a` (rock, paper, scissors) every arrangement breaks some pair.

**Why a chain of keys is always valid.** Take the card "compare `x`; if different, answer; else compare `y`; else `false`". Two elements are equivalent exactly when both keys are equal, and equality of a pair of numbers is transitive. The first key's `<` is a strict weak order, and the second key refines it only inside the groups that the first key leaves tied. A refinement of a strict weak order in this way is again one. That is why a tuple of keys is safe.

**Where the transitivity breaks.** The common examples are all "nearly equal" rules.

- *Comparing doubles with a tolerance.* If `comp` says "a is before b when `a < b - 1e-9`", then 0 and 0.6e-9 are equivalent, 0.6e-9 and 1.2e-9 are equivalent, and 0 and 1.2e-9 are not. The rule "equivalent" is no longer transitive.
- *A `NaN`.* With ordinary floating-point comparisons, both `x < NaN` and `NaN < x` are false. A sort using `<` therefore treats 1 and NaN as tied, and NaN and 2 as tied, even though `1 < 2`. This breaks transitivity of ties. The expression `NaN != NaN` is true.
- *A random or changing key.* If the comparator calls `rand()` or reads data that changes during the sort, the answers are not consistent.

**Check on the tiny example.** The six teams use the three-key card. The two pairs that tie on the first two keys (`kim` and `zed`, `ana` and `mia`) are separated by the last key, so no pair of different teams is left equivalent, and the order is fully determined. If the third key were missing, `kim` and `zed` could come out in either order, and the output would depend on the library.

### What it costs

| Choice | Cost |
|---|---|
| sorting with any valid comparator | `O(n log n)` comparisons, so `O(n log n · c)` where `c` is the cost of one comparison |
| comparing strings | `O(length)` per comparison, so sorting `n` strings of length `L` costs `O(n L log n)` in the worst case |
| comparator takes arguments by value | one copy per argument per comparison: about six times slower for strings of 20 to 30 letters (see below) |
| lambda or function object | usually inlined |
| function pointer | often not inlined; a little slower |
| sorting structs or sorting indices | structs move whole objects; indices move one `int` and cost an extra lookup per comparison |
| extra memory | `O(1)` for `sort`, `O(n)` for `stable_sort` (the usual implementation allocates a buffer) |

For small structs, sort the structs. For big records (long strings, many fields), sort an array of indices and let the comparator look the key up.

### Example problem E1: the league table

> **Problem.** There are `n` teams. Each has a name (lowercase letters), a score and a penalty. Print the teams from best to worst: a higher score is better, then a lower penalty is better, then the name in alphabetical order. Each line shows the **rank**, the name, the score and the penalty. The rank is 1 plus the number of teams that are strictly better on (score, penalty), so teams that tie on both share a rank.
>
> Limits: n up to 2·10^5, names up to 10 letters, score and penalty between 0 and 10^6.

**Plan.**
1. Store each team as a struct. Write `before(a, b)` with the three rules, in order of importance.
2. Sort with it.
3. Walk the sorted list. A team that ties with the previous one on score and penalty repeats its rank. Any other team gets its place number, `i + 1`.

{{code: SRT-02/ranking.teach.cpp region=solve}}

The function `before` returns `false` for two teams with the same name, score and penalty, as the rules require. In `ranksOf`, `tied` compares only the score and the penalty with the previous team. The name is a tie-break for the **order**, not for the **rank**.

The program was checked against a brute-force program that has no `sort` at all. It picks the best unused team `n` times, counting the teams that are strictly better for the rank. The random inputs have 1 to 9 teams with names of 1 to 3 letters, in three kinds: only two letters and scores 0 to 2 (many ties), six letters and scores 0 to 5, and scores and penalties up to 10^6. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover a single team, three teams with the same score and penalty, strictly increasing scores, a mix of ties and non-ties, the extreme values 0 and 10^6 swapped between two teams, and equal names with equal numbers.

**Cost.** `O(n log n)` comparisons, each `O(1)` for the numbers and `O(10)` for a name. Memory `O(n)`.

**Contest version.** One tuple with the score negated, sorted by default.

{{code: SRT-02/ranking.contest.cpp region=snippet}}

Storing `-score` in the tuple turns "higher first" into "smaller first", so the default `<` of `tuple` does all the work. The rank loop is the same. It passed the same tests. The negation is safe here because the score is at most 10^6. For values near the limits of `long long`, negating can overflow, so use `tie` with swapped sides instead.

### Where the picture breaks

- **A judge can say "it is a draw".** A comparator cannot: it can only say "before" or "not before". Equal elements come out in an order the sort does not promise. If their order matters, you must either add a final key (a unique id) or use a stable sort ([[SRT-02.02]]).
- **A judge applies the card once.** `sort` calls the comparator `n log n` times, on pairs that you never see. The card has to be right for **every** pair that can appear, including pairs of equal elements and pairs at the extremes.
- **The card can be changed between contests.** A comparator that depends on data that changes while sorting (a global array you modify, `rand()`) breaks the picture: the answers must be the same each time the same pair is compared.
- **A pie has one number for taste.** Real keys can be missing, huge, or negative, and one wrong sign gives a different order. Keep the keys numeric and test the edges.

### Mistakes and misconceptions

> [!watch] Writing <= or >= in a comparator
> It answers `true` for equal elements. `sort` may then read outside the array, loop for ever, or crash, often only on a large test. Use `<` or `>`.

> [!watch] A comparator that reads "equal" as "before"
> `return a.x <= b.x;` for "sort by `x`" looks natural and is wrong for the same reason. For ties, return `false`, or compare a second key.

> [!watch] Forgetting the tie-break
> If the card cannot separate two elements, their order in the output depends on the library. A judge that compares your output exactly may fail you on one machine and accept it on another. Add the last key (name, index) so that no two different items are equivalent.

> [!watch] Taking big arguments by value
> `bool comp(string a, string b)` copies both strings on every call. Write `const string& a`. For a `vector<int>` element, the cost is even higher.

> [!watch] Comparing doubles with a tolerance
> With a positive tolerance, the problem is the ties. Two successive gaps can each be within tolerance while their sum exceeds it. Sort finite values using `<`, then apply the tolerance to the sorted data. If NaNs are possible, handle them separately before sorting.

> [!watch] Sorting with a function that reads changing data
> If the comparator looks at a global array that you change inside the loop, the order may change between calls. Freeze the keys first (copy them into the structs or into a separate vector).

> [!watch] Reversing with reverse() when a comparator would do
> `sort` followed by `reverse` is correct but sorts equal elements in the opposite order too. If equal elements must stay in input order, write the descending comparator instead.

### Check yourself

**1. Predict.**
With the lambda `[](int a, int b) { return a % 10 < b % 10; }`, in what order can `sort` place `{15, 3, 25, 13}`? Is the result unique?

<details class="answer">
<summary>Show answer</summary>

By the last digit: `3` and `13` (both end in 3) come first, then `15` and `25` (both end in 5). The result is **not** unique: 3 and 13 can come in either order, and so can 15 and 25. The card calls those pairs equivalent.

</details>

**2. Find the bug.**
`sort(v.begin(), v.end(), [](const P& a, const P& b) { return a.score >= b.score; });` is used to rank players. Sometimes the program crashes on a large input with many equal scores. Why, and what is the fix?

<details class="answer">
<summary>Show answer</summary>

The `>=` answers `true` for equal scores, which is not a strict weak order. Use `>`, and add a second key (such as the name or the index) if equal scores need a fixed order.

</details>

**3. Write it.**
Write a comparator for pairs `(a, b)` that sorts by `b` descending and, for equal `b`, by `a` ascending.

<details class="answer">
<summary>Show answer</summary>

`[](const pair<int,int>& x, const pair<int,int>& y) { if (x.second != y.second) return x.second > y.second; return x.first < y.first; }`. With `tie`: `tie(y.second, x.first) < tie(x.second, y.first)`.

</details>

**4. Which rule fails?**
A comparator for points says `a` is before `b` when `a.x + a.y < b.x + b.y`, and compares nothing else. Is it a valid strict weak order? What does it do with the points `(1, 2)` and `(2, 1)`?

<details class="answer">
<summary>Show answer</summary>

For integer coordinates whose sums fit, yes. Equal sums give transitive ties, so `(1, 2)` and `(2, 1)` may appear in either order. To preserve their input order use a stable sort. For arbitrary 32-bit coordinates, widen both sums before adding, as in `1LL * a.x + a.y < 1LL * b.x + b.y`.

</details>

**5. Rank.**
Scores in sorted order are `10, 10, 7, 7, 7, 3`. What are the ranks with the "1 + number strictly better" rule?

<details class="answer">
<summary>Show answer</summary>

`1, 1, 3, 3, 3, 6`. Two teams are better than the first 7, and five are better than the 3.

</details>

**6. Why const?**
What goes wrong if `operator<` in a struct is declared without `const`?

<details class="answer">
<summary>Show answer</summary>

`sort` and the containers call the operator on `const` objects, and a non-`const` member cannot be called on them. The compiler reports an error, often a long one inside the library. Adding `const` after the parameter list fixes it.

</details>

### Variants and extensions

- **Functors.** A struct with `operator()` can carry data, such as `struct ByKey { const vector<int>& key; bool operator()(int a, int b) const { ... } };`. It is the same as a capturing lambda.
- **Custom order in containers.** `set<T, Cmp>`, `map<K, V, Cmp>` and `priority_queue<T, vector<T>, Cmp>` take the comparator as a template argument. In a `set` two equivalent keys are the **same** key, so the tie-break decides which items can coexist ([[LNG-18.03]]).
- `ranges::sort` **with projections** (C++20) sorts by a member without writing a comparator: `ranges::sort(v, {}, &Team::score)`.
- `nth_element` **and** `partial_sort` take the same comparators and find the best `k` without a full sort ([[SRT-03]]).
- **Comparing without sorting.** `min_element`, `max_element` and `is_sorted` accept the same card.

### What to practise next

- **Drill 1:** write comparators for these orders and test each on 20 random arrays: by absolute value, by number of ones in binary, by last digit then value.
- **Drill 2:** sort 5·10^5 random strings with `bool comp(string, string)` and with `const string&`. Time both and write down the ratio.
- **Drill 3:** deliberately write `<=` in a comparator and run it under `-D_GLIBCXX_DEBUG` on an array of equal values. Read the message.

### Quick recap

- A comparator answers "does `a` come strictly before `b`?". It must be a strict weak order: `false` for equal elements, consistent, and transitive.
- Write several keys as "if they differ, decide, else the next key, finally `false`", or as a `tie` of tuples.
- `<=` and `>=` break the rules and can crash `sort` on equal elements.
- Take parameters by `const&`. Give `operator<` a `const`.
- Add a last unique key (name, index) so that the output does not depend on the library.
- A tolerance can break transitivity of ties. Ordinary `<` can have the same problem when the input includes NaNs.
