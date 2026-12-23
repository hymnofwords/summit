---
id: LNG-14.04
title: "How they compare"
level: L1
hard: false
prereqs: [LNG-14.02, LNG-14.03]
cues: ["how they compare", "lexicographic order", "first difference decides", "tie-breaking", "negate to reverse", "max of pairs", "compare dates", "compare vectors", "version numbers"]
---

### Which date comes first?

Is 9 March 2026 before or after 1 April 2026? You answer at once, and you do not compare the days, although `9 > 1`. You looked at the years, found them equal, looked at the months, found a difference, and stopped.

Pairs and tuples do the same. It is one short rule, and it is worth knowing exactly. Once you trust it, many conditions with three nested `if`s shrink to one line. Ties in sorting problems become a matter of choosing what to store.

> [!picture]
> **Everyday picture: putting dates in order.** You have a pile of letters and sort them by date. You compare two letters like this: first the year. Only if the years agree, the month. Only if the months agree too, the day. The first field that differs gives the answer, and everything after it is ignored.
>
> | Sorting letters | In C++ |
> |---|---|
> | A date (year, month, day) | A tuple `(y, m, d)` |
> | The years differ, done | The first places differ, done |
> | Same year, look at the month | Equal first places, go to the second |
> | All three agree | The tuples are equal, and `<` is false |
> | The day is ignored if the months differ | Later places are not read |
> | Writing dates as day, month, year | Wrong order of places, wrong result |

![Dates 2026-3-9 and 2026-4-1: the years are equal, the months decide, and the days are never read](img/compare.svg)

### The idea in plain words

Go from left to right. Skip places that are equal. The first place that differs decides. If no place differs, the two are equal.

This is called **lexicographic order**, after the Greek word for a dictionary. Words in a dictionary are ordered in this way, letter by letter.

### The precise version

For two pairs, `(a, b) < (c, d)` is true in exactly two cases:

1. `a < c`, or
2. `a == c` and `b < d`.

Written as a function, with the same result as the built-in operator:

{{code: LNG-14/snippets.cpp region=less-by-hand}}

For tuples the rule continues in the same way. The other operators follow from this one: `p > q` means `q < p`, and `p <= q` means "not `q < p`". `p == q` needs all places to be equal.

Here are four comparisons of tuples, step by step:

{{trace: LNG-14/compare.trace.md}}

In the third line, the first place decides at once. It does not help the right side that `5` is larger than `1` in the second place. In the last line all places are equal. Then `a < b` is false, and so is `b < a`.

### A frequent wrong version

Many people write this first attempt for "smaller by x, then by y":

`a.x < b.x || a.y < b.y`

It looks reasonable and it is wrong. Take `a = (5, 1)` and `b = (3, 2)`. The first part is false, but the second part is true, because `1 < 2`. So the condition claims `a < b`, although `5 > 3`. With the roles exchanged, `3 < 5` is true as well. So both `a < b` and `b < a` are true. No order can satisfy that, and a sort with such a rule may do anything.

The second comparison is only allowed when the first places are **equal**: `a.x < b.x || (a.x == b.x && a.y < b.y)`. Or let the library do it.

### Example 1: borrowing the rule for a struct

Your own structs have no `<`. The tool `tie` gives it to them in one line. It puts references to the members into a tuple, in the order of their importance.

{{code: LNG-14/snippets.cpp region=date}}

The struct stores the day first, as in the input. The comparison lists the year first. These two orders are independent of each other. `tie` copies nothing, so it is as fast as the hand-written version.

31 December 2025 is before 1 January 2026, because the years decide. The program in the test suite compares a thousand random pairs of dates with the numbers `year · 10000 + month · 100 + day`, which give the same order.

### Example 2: the first of several largest values

Find the position of the largest value. If it occurs several times, return the first position.

With pairs `(value, position)` and `max`, the value works as wished. The tie does not: among equal values, `max` prefers the **larger** position. So store the position with a minus sign:

{{code: LNG-14/snippets.cpp region=best-earliest}}

{{trace: LNG-14/best.trace.md}}

In the last step, `(9, −3)` meets `(9, −1)`. The values are equal, and `−1` is larger than `−3`. The earlier position stays.

The rule behind it: **a minus sign reverses the order of one place, and leaves the others alone.** That works for numbers. It does not work for strings, and not for the smallest possible `int`, which has no positive partner.

### Example 3: sorting by hand with the rule

Sort the pairs `(2, 8)`, `(1, 9)`, `(2, 1)`, `(1, 4)`. Do it in two passes on paper.

1. Group by the first place: the ones are `(1, 9)` and `(1, 4)`, the twos are `(2, 8)` and `(2, 1)`.
2. Inside each group, order by the second place: `(1, 4)`, `(1, 9)`, then `(2, 1)`, `(2, 8)`.

Put the groups one after the other: `(1, 4)`, `(1, 9)`, `(2, 1)`, `(2, 8)`. This is a useful way to picture any sorted list of pairs. It consists of blocks with equal first places, and the blocks are sorted inside. Many programs use exactly this structure. They sort the pairs, then walk over the list block by block, and handle one first value at a time.

### Turning wishes into tuples

Statements describe orders in words. Translate them place by place:

| The statement says | Increasing order of |
|---|---|
| smallest price, then smallest number | `(price, number)` |
| most points, then least time | `(−points, time)` |
| most points, then alphabetical name | `(−points, name)` |
| longest word, ties in alphabetical order | `(−length, word)` |
| latest start, then earliest end | `(−start, end)` |
| nearest to `K`, then the smaller value | `(abs(x − K), x)` |

Each row needs a plain `sort`, `min` or `set`. No comparison function is required. If two strings must be in *reverse* alphabetical order, the minus trick ends, and you need a comparator ([[LNG-15.03]]).

> [!why]
> **Why lexicographic order is a proper order.** Three facts are needed. *Nothing is before itself:* comparing `t` with `t` finds no different place, so `t < t` is false. *Not both ways:* if `s < t`, then at the first different place `i` we have `s_i < t_i`. Comparing `t` with `s` finds the same place `i`, where `t_i < s_i` is false. *Chains work:* let `s < t`, decided at place `i`, and `t < u`, decided at place `j`. Let `k` be the smaller of `i` and `j`. Before place `k`, all three agree. At place `k`, we have `s_k ≤ t_k ≤ u_k`, and at least one of the two is strict. So `s_k < u_k`, and `s < u`. Check with `(1, 5, 3) < (2, 1, 3) < (2, 1, 4)`: here `i = 1`, `j = 3`, `k = 1`, and indeed `1 < 2` decides the first against the last.

### Vectors and strings follow the same rule

A `vector` and a `string` can also be compared with `<`. One case is new, because lengths may differ. If one of them ends while everything so far was equal, the shorter one is smaller. So `"car" < "cart"`, and `[1, 2] < [1, 2, 0]`.

That is the right rule for version numbers, if you compare them as lists of numbers:

{{code: LNG-14/snippets.cpp region=vector-compare}}

Version `1.2.9` is older than `1.10`, because `2 < 10` in the second place. As strings the result is the other way round: `"1.2.9"` and `"1.10"` differ at the third character, where `'2' > '1'`. Digits in strings are compared as characters. This is the reason why `"10" < "9"` is true for strings.

A vector of `int` and a string of digits look alike on paper, and they have different orders. When in doubt, ask what one place holds: a number, or a character.

### Comparing for equality

`p == q` compares all places. For sorted lists of pairs this gives a quick test for repetitions: equal pairs stand next to each other, so one pass over the neighbours finds them all. `unique` does that pass for you, and it needs only `==`.

Mixed types are possible but risky. A `pair<int, int>` can be compared with a `pair<long long, int>`, because each place can. Comparing signed with unsigned numbers is where surprises begin, since `−1` turns into a huge value. Keep the types of corresponding places equal.

### Example problem: the best offer

You see `n` offers with a price, a delivery time in days and a shop number. You want the cheapest one. Among equally cheap offers, the fastest. Among those, the smallest shop number.

Three criteria, three places: `(price, days, shop)`. Reading the offers one by one and keeping the minimum takes `O(n)` time and no list:

```text
tuple<long long, int, int> best{LLONG_MAX, 0, 0};
for each offer: best = min(best, {price, days, shop});
```

Here `min` needs both arguments to have the same type. With a brace list, it takes the type from `best`. If you write `min(best, make_tuple(price, days, shop))` and `price` is an `int`, the types differ and it does not compile.

Now change the last criterion: among equal offers, the *largest* shop number. Store `−shop`, and turn the sign back when you print.

### What it costs

Comparing two pairs of numbers costs two or three steps. For tuples, at most one or two per place. For strings and vectors, the cost is the length of the common beginning. Sorting `n` strings that share a long beginning of length `L` can cost `O(n log n · L)`, and that can matter for long strings.

### Where the picture breaks

With dates, the fields are limited: there are only 12 months. So a date can also be packed into one number. With general tuples, a place may hold any value, and packing them can overflow or mix up fields. `x * 1000 + y` is only a correct key if `0 ≤ y < 1000`.

And people forgive a date that is written the other way round. A tuple does not. Whatever stands first decides, even if you never meant it to.

### Common mistakes

> [!watch]
> **Joining two comparisons with "or".** Symptom: sorting gives a strange order, or the program crashes. Cause: `a.x < b.x || a.y < b.y` ignores that the x values must be equal. Fix: use `tie`, or add the equality.

> [!watch] The less important field first
> `tuple(day, month, year)` sorts 1 March 2020 before 2 January 2019, because the day decides first. The input has this order, but the comparison needs another one. Put the most important field in front: `tuple(year, month, day)`.

> [!watch]
> **Reversing the whole sort for one field.** Symptom: points are right, but names come out from Z to A. Cause: a reversed sort reverses every place. Fix: negate only the place that should be reversed.

> [!watch]
> **Numbers stored as strings.** Symptom: `10` comes before `9`. Cause: characters are compared, not values. Fix: convert with `stoi`, or compare the lengths first.

> [!watch]
> **Wrong tie with** `max`. Symptom: the last of several equal values is reported, where the first is wanted. Cause: the larger position wins. Fix: store `−i`.

> [!watch]
> **Comparing floating-point places for equality.** Symptom: the second place is hardly ever used. Cause: two `double` values that should be equal differ in the last digits. Fix: use whole numbers if you can, for example cents in place of euros.

> [!watch] **A shorter string counted as larger or equal.** Symptom: a list of names puts `"Ann"` after `"Anna"` in your own comparison loop. Cause: the loop compares up to the shorter length, finds no difference, and stops without a decision. Fix: if one is the beginning of the other, the shorter one comes first. The ready-made `<` for `string` and `vector` does exactly this.


### Check yourself

**When does the second field matter?** Two records hold (score, id) values (8, 9) and (8, 2). A third holds (7, 99). You want higher scores first and smaller ids first on ties. Would reversing ordinary pair order work?

<details class="answer">
<summary>Show the reasoning</summary>

It would put (8, 9) before (8, 2). Reversing the whole order reverses both fields. Compare scores in descending order when they differ, then ids in ascending order. The expected sequence is (8, 2), (8, 9), (7, 99). A test with distinct scores would hide the error.

</details>

1. **Q1:** Which is smaller, `(3, 100)` or `(4, 0)`?

<details class="answer">
<summary>Show answer</summary>

`(3, 100)`. The first places differ, and `3 < 4`. The `100` is never read.

</details>

2. **Q2:** Is `(2, 7) <= (2, 7)` true? Is `(2, 7) < (2, 7)`?

<details class="answer">
<summary>Show answer</summary>

`<=` is true and `<` is false. All places are equal.

</details>

3. **Q3:** Which tuple gives "largest area first, ties by smaller width, then smaller id"?

<details class="answer">
<summary>Show answer</summary>

`(−area, width, id)` in increasing order. Only the area shall be decreasing, so only the area gets a minus.

</details>

4. **Q4:** Sort the strings `"b"`, `"abc"`, `"ab"`, `"ba"`.

<details class="answer">
<summary>Show answer</summary>

`"ab"`, `"abc"`, `"b"`, `"ba"`. A word that is the beginning of another comes first.

</details>

5. **Q5:** Why can `a.x <= b.x && a.y < b.y` not be used as "smaller by x, then by y"?

<details class="answer">
<summary>Show answer</summary>

It requires both conditions. For `a = (1, 5)` and `b = (2, 3)` it says false, although `1 < 2` should decide alone. The test for `y` may only count when the x values are equal.

</details>

### Variants and extensions

- **Case-insensitive order.** Store the lower-case word first and the original second: `(lower, word)`.
- **Longest first, then alphabetical.** The key `(−length, word)` is called **shortlex** when the length is in increasing order. Many "smallest string" problems use it.
- **Binary search.** `lower_bound` on a sorted vector of pairs uses the same order. To find the first pair with `first ≥ x`, search for `{x, INT_MIN}`.
- **Equality only.** If you need `==` and no order, all places must agree, and the order of the fields does not matter.

### What to practise next

- **Drill 1:** write the comparison of two times `h:m:s` in three ways: with `if`s, with `tie`, and as one number of seconds. Compare them on all pairs of a few times.
- **Drill 2:** for each row of the table "turning wishes into tuples", invent three records with ties and sort them by hand.
- **Drill 3:** write a program that compares two version numbers such as `1.2.9` and `1.10`.

### Quick recap

- Pairs, tuples, vectors and strings compare from left to right, and the first difference decides.
- The most important value goes first.
- A minus sign reverses one numeric place without touching the others.
- `tie(a.x, a.y) < tie(b.x, b.y)` gives a struct the same order.
- Never join the fields with a plain "or". The next field counts only if the one before is equal.
