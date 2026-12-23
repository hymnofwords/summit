---
id: LNG-14.06
title: "The <=> operator"
level: L3
hard: false
prereqs: [LNG-14.05]
cues: ["<=>", "spaceship operator", "three-way comparison", "operator<=> default", "strong_ordering", "weak_ordering", "partial_ordering", "defaulted comparison", "operator== default"]
---

### Six operators for one idea

You gave your struct an `operator<`. Then a colleague writes `a > b`, and it does not compile. So you add `>`. Then `a <= b`, then `a == b`. In the end there are six small functions. They all express the same order, and each of them can contain its own typing mistake.

There is a second annoyance. Sometimes you need to know which of *three* cases holds: before, equal or after. With `<` alone, you ask twice: `a < b`, and if not, `b < a`. For long strings that means walking through them twice.

C++20 solves both with one operator, written `<=>`. It compares two values once and gives an answer with three possible outcomes. Because of its shape, people call it the **spaceship operator**. From it, the compiler derives `<`, `<=`, `>` and `>=` by itself.

You can solve every contest problem without it. It does save typing, though, and you will meet it in modern code.

> [!picture]
> **Everyday picture: a balance scale.** Put one object on each pan. One weighing tells you one of three things: the left pan is lighter, both are equal, or the left pan is heavier. A yes-or-no question such as "is the left one lighter?" gets an answer from the same weighing, and so do "is it at most as heavy?" and "are they equal?".
>
> | The scale | In C++ |
> |---|---|
> | One weighing | `a <=> b` |
> | Left pan lighter | a result less than `0` |
> | Both pans level | a result equal to `0` |
> | Left pan heavier | a result greater than `0` |
> | "Is the left one lighter?" | `a < b`, derived from the result |
> | "At most as heavy?" | `a <= b`, derived from the result |
> | Weighing suitcases by their contents, item by item | `= default`: member by member |

![One three-way comparison gives less than zero, zero or greater than zero, and all other operators follow from it](img/three-way.svg)

### The idea in plain words

`a <=> b` is a comparison whose result is not `bool`. The result is a small value that can be compared with `0`. You read it as you would read the sign of `a − b`: negative, zero or positive. But nothing is subtracted, so nothing can overflow, and it works for strings too.

For your own structs, one line is often enough. You ask the compiler to compare all members in the order of their declaration.

### The precise version

Include `<compare>`. For most structs, write:

{{code: LNG-14/snippets.cpp region=spaceship-default}}

`= default` means "compiler, write this for me". The generated function goes through the members from top to bottom. The first difference decides, as with tuples. The line gives you six operators: `<`, `<=`, `>`, `>=` from the three-way comparison, and also `==` and `!=`.

This small program shows the results:

{{code: LNG-14/three-way.cpp}}

{{code: LNG-14/three-way.run.md}}

The order of the **declarations** is now part of the meaning. `row` stands before `number`, so rows are compared first. If somebody later swaps the two lines because it looks tidier, the order of all seats changes. With a default comparison, leave a comment.

### The three kinds of answer

The type of the result says how strong the statement is.

| Type | Meaning | Example |
|---|---|---|
| `strong_ordering` | "equal" means that the two cannot be told apart | `int`, `string` |
| `weak_ordering` | "equivalent" things may still differ | fractions `1/2` and `2/4` |
| `partial_ordering` | some pairs cannot be compared at all | `double`, because of NaN |

With `auto` as the return type and `= default`, the compiler takes the weakest kind among the members. A struct with a `double` member gets a `partial_ordering`.

A NaN is unordered even with itself. If `x` is NaN, `x < x`, `x == x` and `x > x` are all false, while `x != x` is true. This explains the fourth result of a floating-point three-way comparison. Before sorting records by a `double` field, handle NaNs separately or define where they belong.

### Example 1: your own order

A league table: more points first, then more goals, then the name in alphabetical order. The default does not fit, because two fields run in the other direction.

{{code: LNG-14/snippets.cpp region=spaceship-custom}}

Read one line in detail. `auto c = o.points <=> points` compares with swapped sides, so that more points come first. The part after the semicolon is the condition: if the result is not `0`, return it. Otherwise the next line runs. It is the pattern "if different, decide" from [[LNG-14.05]], and each field is compared only once.

One rule catches nearly everybody. When you write the body of `<=>` yourself, you do **not** get `==` from it. You must ask for it separately, as in the last line of the struct. The reason is speed. Two strings of different lengths cannot be equal, and that can be seen at once. A three-way comparison would first have to look for the first different letter.

| You write | You get |
|---|---|
| `auto operator<=>(const T&) const = default;` | `<`, `<=`, `>`, `>=`, `==`, `!=` |
| `<=>` with your own body | `<`, `<=`, `>`, `>=` only |
| `bool operator==(const T&) const = default;` | `==`, `!=` |

### Example 2: values that are equal and look different

The fractions `1/2` and `2/4` have the same value and different members. A default comparison would call them different, and it would even order them by numerator. So write both operators by hand:

{{code: LNG-14/snippets.cpp region=spaceship-ratio}}

The return type is `weak_ordering`, because "equivalent" fractions can still be told apart by looking at their numerators. The `==` uses the same rule as `<=>`. That is important. If `a <=> b` gives `0` and `a == b` gives false, code that uses both will behave strangely.

If all fractions are reduced and have positive denominators, two fractions are equal exactly when their members are. Then a default `==` is correct. This is one more reason to keep data in a standard form.

> [!why]
> **Why four operators can be derived from one result.** Let `c` be the result of `a <=> b`. The compiler replaces `a < b` by `c < 0`, `a <= b` by `c <= 0`, `a > b` by `c > 0` and `a >= b` by `c >= 0`. Exactly one of the cases "less", "equal" and "greater" holds for two values in a strong or weak order. In the case "less", the answers are yes, yes, no, no, as they should be. In the case "equal" they are no, yes, no, yes. In the case "greater" they are no, no, yes, yes. These are all cases. Since all four come from one result, they can never contradict each other. With six hand-written functions, that is something you would have to check.

### Vectors, strings, pairs and tuples

All of them support `<=>`. For two strings, `s <=> t` gives the same three cases as the older `s.compare(t)`, whose result is a negative number, zero or a positive number. For vectors it compares element by element and then by length, as in [[LNG-14.04]].

One use is the comparison of version numbers. Split both into vectors of numbers, and one expression gives the answer to "older, same or newer?":

{{code: LNG-14/versions.contest.cpp}}

A version with `<` needs two comparisons for the same three answers. Both were tested against a slow program that reads the numbers one by one.

### When the second comparison is free

Why not call `<` twice? For numbers you can, and nobody will notice. The picture changes with long data. Two strings of 100,000 letters may differ only in the last one. Then `s < t` reads everything, and `t < s` reads everything again. `s <=> t` reads it once and reports all that there is to know.

The same holds for your own structs, when the first fields are often equal. A hand-written `<=>` also removes a source of mistakes. In a pattern with `!=` followed by `<`, each field is named four times, and it is easy to change three of them and forget the fourth. With `<=>`, each field appears twice on a single line.

### Example 3: three-way branches

Binary search is another natural place. At each step, the middle element is too small, right or too large. With `auto c = a[mid] <=> x;` you compare once and then branch: `if (c < 0)` go right, `else if (c > 0)` go left, otherwise you have found it. For numbers the gain is nothing but clarity. For long strings, it saves half of the work.

A trap: the result is not an `int`. `switch (a <=> b)` does not compile, and neither does `int c = a <=> b;`. You may only compare it with a literal `0`.

### Example problem E1: comparing two guest lists

Two sorted lists of names are given. Print the names that are in both, the names only in the first, and the names only in the second.

Walk through both lists with two positions `i` and `j`. At each step, compare the current names once:

- less: the name at `i` is only in the first list, so move `i`;
- greater: the name at `j` is only in the second list, so move `j`;
- equal: it is in both, so move both.

When one list ends, the rest of the other belongs to it alone.

{{code: LNG-14/snippets.cpp region=merge-lists}}

Follow it for `ada, ben, zoe` and `ben, cy`:

| `a[i]` | `b[j]` | result | action |
|---|---|---|---|
| `ada` | `ben` | less | `ada` is only in A |
| `ben` | `ben` | equal | `ben` is in both |
| `zoe` | `cy` | greater | `cy` is only in B |
| `zoe` | — | B is finished | `zoe` is only in A |

Each step moves at least one position, so there are at most `n + m` steps. The structure of the program is the structure of the three-way result, one branch per case.

Why is it right to put `ada` into "only in A" at once? The list B is sorted, and its current name `ben` is larger than `ada`. All later names in B are larger still. So `ada` cannot appear in B any more. The argument for the case "greater" is the same, with the lists exchanged. It depends on both lists being sorted by the **same** order that `<=>` uses. If one list was sorted without regard to capital letters, the result would be wrong.

With `<` alone you would write `if (a[i] < b[j]) … else if (b[j] < a[i]) …`. For names with long common beginnings, that reads the common part twice. The technique with two positions gets its own article, [[SRC-02]].

### What the compiler writes for you

It helps to see the default version spelled out once. For `struct Date { int year, month, day; };`, the defaulted operator behaves like this:

```text
if (auto c = year  <=> o.year;  c != 0) return c;
if (auto c = month <=> o.month; c != 0) return c;
return day <=> o.day;
```

And the defaulted `==` behaves like `year == o.year && month == o.month && day == o.day`. Arrays and containers inside the struct are included: a member of type `vector<int>` is compared by its own rules. If one member has no `<=>` and no `<` with `==`, the default is not possible, and the compiler says that the operator is "implicitly deleted". Give the missing type a default as well, and the error disappears.

There is also a form with the result type written out: `strong_ordering operator<=>(const Date&) const = default;`. It documents your intention. If a member allows only a weaker order, you get an error at this line, not a surprise later.

### A check for hand-written versions

For a comparison that you write yourself, three quick tests are worth the time. They can be run over all pairs and triples of a small list of sample objects.

1. `(a <=> a) == 0` for every object.
2. `a <=> b` and `b <=> a` have opposite signs, or both are `0`.
3. If `a <= b` and `b <= c`, then `a <= c`.

Add a fourth one if you also wrote `==`: `(a <=> b) == 0` must agree with `a == b`. Ten sample objects give a thousand triples, which takes no noticeable time. Put objects with equal fields in the list, because ties are where mistakes hide.

### Should you use it in a contest?

| Situation | Advice |
|---|---|
| Sorting once by some keys | a tuple of keys, or a lambda |
| A struct as a key in `set` or `map`, any order will do | `auto operator<=>(const T&) const = default;` |
| A struct with a special order | `operator<`, or `<=>` if you also need `>` and `<=` |
| The judge offers only C++17 | `operator<` |
| A comparison of long strings with three cases | `<=>` or `compare` |

The second row is the most useful. One line turns any struct of simple members into a key. Before C++20, that took an operator with a `tie` for every member, and forgetting one member was easy.

Check the compiler option as well. `<=>` needs `-std=c++20` or later. On a judge, choose a compiler entry with C++20 in its name.

### What it costs

The comparison costs as much as a hand-written one: members are read until one differs. `a < b` through `<=>` compiles to about the same machine code for numbers.

There is one small difference for types with a `string` in front. `a == b` with the default version compares lengths first, so it is fast. `(a <=> b) == 0` has to find the first different letter. Use `==` for a question about equality.

### Where the picture breaks

A scale can always weigh two objects. `partial_ordering` has a fourth answer, "unordered". For NaN, the result is neither less nor equal nor greater, and all three comparisons with `0` are false. Code of the form "not less, not greater, so equal" is wrong for such values.

A scale also has a natural meaning for "heavier". For your struct, the meaning of "less" is your decision. The default takes the order of the members, whether it makes sense or not.

### Common mistakes

> [!watch]
> **Expecting** `==` **from a hand-written** `<=>`. Symptom: "no match for `operator==`". Cause: only a defaulted `<=>` brings `==` with it. Fix: add `bool operator==(const T&) const = default;`.

> [!watch]
> **Reordering the members.** Symptom: the sort order changes after some tidying up. Cause: the default compares in the order of declaration. Fix: put the most important member first and mark it with a comment.

> [!watch]
> **Storing the result in an** `int`. Symptom: "cannot convert `std::strong_ordering` to `int`". Cause: it is a type of its own. Fix: `auto c = a <=> b;`, then compare `c` with `0`.

> [!watch]
> **Using subtraction as a comparison.** Symptom: wrong order for large values. Cause: `a - b` overflows for `a = 2 · 10^9` and `b = −2 · 10^9`. Fix: `a <=> b`, or `<`.

> [!watch]
> **A default comparison for values in several forms.** Symptom: `1/2` and `2/4` count as different. Cause: the members are compared, not the meaning. Fix: bring the values into a standard form first, or write both operators.

> [!watch]
> **Forgetting the language version.** Symptom: "`operator<=>` only available with `-std=c++20`". Cause: an older setting on your machine or on the judge. Fix: choose C++20.

> [!watch] **Comparing addresses by a defaulted operator.** Symptom: two objects with the same content are different. Cause: the struct has a member `int* p`, and the default comparison compares the pointers, not the values they point to. Fix: store the values themselves (`int` or `vector<int>`), or write the comparison by hand with `*p`.


### Check yourself

1. **Q1:** What does `3 <=> 8` give, and what does `(3 <=> 8) < 0` give?

<details class="answer">
<summary>Show answer</summary>

The first gives a `strong_ordering` with the value "less". The second gives `true`.

</details>

2. **Q2:** `struct P { int y, x; auto operator<=>(const P&) const = default; };`. Is `P{1, 9} < P{2, 0}`?

<details class="answer">
<summary>Show answer</summary>

Yes. The member `y` is declared first, and `1 < 2` decides.

</details>

3. **Q3:** You write `<=>` by hand to sort by points only, and default the `==`. Which contradiction can appear?

<details class="answer">
<summary>Show answer</summary>

Two teams with the same points and different names: `<=>` says equivalent, so `a <= b` and `a >= b` are both true, but `a == b` is false. Compare all members in `<=>`, or use the same rule in both.

</details>

4. **Q4:** Why does a struct with a `double` member get a `partial_ordering`?

<details class="answer">
<summary>Show answer</summary>

A `double` may be NaN, which is neither less than, equal to nor greater than anything. The type of the result has to allow for "unordered".

</details>

5. **Q5:** How do you make one field decreasing in a hand-written `<=>`?

<details class="answer">
<summary>Show answer</summary>

Swap the sides for this field: `o.points <=> points`.

</details>

6. **Q6:** `struct Card { int suit, rank; auto operator<=>(const Card&) const = default; };`. You want to sort by rank first. What are your two options?

<details class="answer">
<summary>Answer</summary>

Put `rank` first in the struct, because the default compares members in the order in which they are declared. Or keep the order and pass a rule to `sort` that compares `rank` first and then `suit`.

</details>

### Variants and extensions

- **Comparing with another type.** `auto operator<=>(int x) const` lets you compare your object with a plain number. The reversed form `5 < obj` then works as well.
- **Derived order for a wrapper.** If a struct holds only one number, such as an id, the default gives it the order of that number.
- **Names for the result.** `is_lt(c)`, `is_eq(c)` and `is_gt(c)` say the same as `c < 0`, `c == 0` and `c > 0`.
- **Suffix sorting.** Some algorithms for strings compare pairs of ranks very often. There a pair or a packed number is faster than any struct with strings.

### What to practise next

- **Drill 1:** give `struct Time { int h, m, s; };` a default comparison, and test all six operators on two times.
- **Drill 2:** rewrite the `Player` from the last section with `<=>`. Check on random players that both orders agree.
- **Drill 3:** write the merging of two guest lists with one comparison per step.

### Quick recap

- `a <=> b` compares once and gives less, equal or greater, to be tested against `0`.
- `auto operator<=>(const T&) const = default;` creates all six operators, member by member in the order of declaration.
- A hand-written `<=>` does not create `==`. Add it separately, with a matching rule.
- For a decreasing field, swap the sides.
- `strong`, `weak` and `partial` describe what "equal" means, and whether all values can be compared.
