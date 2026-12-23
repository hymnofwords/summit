---
id: LNG-15.03
title: "Comparator lambdas"
level: L1
hard: false
prereqs: [LNG-15.02, LNG-14.05]
cues: ["comparator", "lambda", "[](const T& a, const T& b)", "capture", "[&]", "sort by key", "sort indices", "projection", "ranges::sort", "custom order", "bool return"]
---

### The same data, three different orders

A film club keeps a list of films with title, year and length. On Monday the secretary wants the list by length. On Tuesday the organiser wants it by year, newest first. On Wednesday somebody needs it alphabetical. The data is the same each day. Only the *question* changes.

Writing `operator<` for the struct fixes one order for good. It cannot serve three days. What you need is a way to hand `sort` a rule **for this one call**. C++ has a tool for it: a small unnamed function, written on the spot, called a **lambda**. When it is used to tell `sort` which of two elements goes first, it is called a **comparator**.

> [!picture]
> **Everyday picture: the rulebook for a race results table.** After a race, the table must be put in order. The organisers write a rulebook: "More laps first. For equal laps, the shorter time. For equal times, the lower start number." The rulebook is written for **two** runners at a time: "Given runner A and runner B, does A stand above B?" A clerk then arranges the table by asking this question about pairs, as often as needed. A different race can have a different rulebook. The runners are the same people.
>
> | At the race | In C++ |
> |---|---|
> | The rulebook | the comparator lambda |
> | "Does A stand above B?" | the lambda returns `true` or `false` |
> | The two runners handed to the clerk | the two parameters `a` and `b` |
> | Rules in order of importance | `if (a.x != b.x) return …;` lines, top to bottom |
> | Different rulebook for a different race | a different lambda in another `sort` call |
> | Information outside the table, such as the weather | a **captured** variable |
> | The clerk who asks the question again and again | `sort` itself |

![Positions 0 to 3 with values 10, 3, 7, 5 sorted by their distance to 6](img/nearest.svg)

### The idea in plain words

A comparator is a function with two parameters that answers one question: **should** `a` **come before** `b`**?** It returns `true` if yes. It returns `false` if no, and also when the two are equal.

`sort` does not know your data. It only knows how to ask this question, and how to move elements. It asks it many times, about different pairs, and arranges the elements until all the answers fit together.

### The precise version

A lambda has three parts: square brackets, a parameter list, and a body.

```text
[captures](parameters) { body }
```

For a comparator with no captures, it looks like this:

{{code: LNG-15/snippets.cpp region=lambda-basic}}

Read it from the start.

- `[]` is the capture list. It is empty, so the lambda uses nothing from the surrounding function.
- `(const Film& a, const Film& b)` are the two films to compare. `const` says that the comparator will not change them. The `&` means they are passed by reference, not copied. Copying a film copies its title string, and `sort` calls the comparator millions of times, so the `&` matters.
- The body is the same "if different, decide" pattern as in `operator<` ([[LNG-14.05]]). The first rule is the length: shorter first. If the lengths are equal, the second rule is the title.
- There is no declared return type. The compiler sees that `return` gives a `bool`.

The whole lambda sits where the third argument of `sort` goes. After the call, the vector is in the new order.

The rule for writing the body is always the same:

1. List the keys in order of importance.
2. For each key but the last: `if (a.key != b.key) return a.key < b.key;` for "smaller first", or `>` for "larger first".
3. For the last key: `return a.key < b.key;`, with no `if`.

For an order in which every key is compared in the same direction, a tuple does the job without a lambda. The lambda earns its place when the directions differ or the key has to be worked out.

### Captures: using data from outside

A comparator sometimes needs information that is not part of the elements. For example, the numbers are stored in an array, and you want to sort their **positions**. The comparator receives only positions `i` and `j`. To judge them, it must look into the array, and that array lives outside the lambda.

The capture list brings it inside. `[&]` means "take everything the lambda uses from the surrounding function **by reference**". `[=]` would take copies, which is slow for a big vector. `[&a, target]` lists the names explicitly: `a` by reference, and `target` as a copy.

{{code: LNG-15/snippets.cpp region=lambda-capture}}

The vector `order` starts as `0, 1, 2, …`. The call `iota(order.begin(), order.end(), 0)` fills it that way. Then `sort` arranges these positions with a rule that looks up the values in `a`. The numbers themselves are never moved.

Check the work by hand. Take `a = {10, 3, 7, 5}` and `target = 6`:

{{trace: LNG-15/nearest.trace.md}}

Position `2` holds `7`, at distance `1`. Position `3` holds `5`, also at distance `1`. The distances are equal, so the last rule decides: the smaller position goes first. That is why position `2` precedes position `3`.

Notice the `long long` in the distance. If the values are up to `2·10^9` in size, the difference of two of them reaches `4·10^9`. A plain `int` cannot hold it.

### Example 1: why sort positions?

There are two ways to sort data that has several fields.

1. Sort the **records** themselves: `sort(films.begin(), films.end(), rule)`. Each swap moves a whole record.
2. Sort an **index array** and leave the records where they are, as in the example above.

The second way is useful in three situations. The records are large, and moving them costs more than moving an `int`. Or you need the sorted order *and* the original order, for instance to print the answers in input order later. Or the data lives in several parallel arrays, and you do not want to rearrange all of them.

A small habit saves trouble: whenever the statement mentions both an order of reading and an order of sorting, sort indices.

### Example 2: sorting by one member, the short way

For the common case "sort by one field", C++20 gives a shorter form. You name the container, the order, and the member to look at:

{{code: LNG-15/snippets.cpp region=projection}}

`&Film::year` means "the member `year` of a `Film`". The call `ranges::sort(films, {}, &Film::year)` says: compare the films by their year, with the default order, which is `<`. The second version passes `greater<>()` for the order. The member to look at is called the **projection**.

This form handles one key. For two or more keys with different directions, go back to the lambda. A projection can also be a lambda: `ranges::sort(v, {}, [](const auto& x) { return abs(x); })` sorts numbers by their absolute value.

> [!why]
> **Why the comparator says "strictly before" and nothing else.** From one yes-or-no rule, `sort` can work out all it needs. If `comp(a, b)` is true, `a` goes first. If `comp(b, a)` is true, `b` goes first. If both are false, neither beats the other, so the two are *equivalent*, and either order is acceptable. A second rule for "equal" would be redundant, and it could contradict the first. So one rule is both enough and safe. It is also why returning `true` for equal elements is a mistake: it claims that `a` beats `b` and, with the roles swapped, that `b` beats `a`.

### A comparator is a promise

Everything above rests on one fact that is easy to forget: **the comparator must be consistent**. If it says `a` goes before `b`, then it must never say that `b` goes before `a`. If it says `a` goes before `b` and `b` before `c`, then it must say `a` goes before `c`. If you break these rules, `sort` can give a wrong order, run for a very long time, or crash. [[LNG-15.04]] shows exactly how.

For rules built as "if different, decide" with `<` or `>`, the promise holds automatically. Trouble starts when you write a clever one-line formula.

### What to do when the key is expensive

A comparator is called about `n log₂ n` times. For `n = 10^5`, that is about `1.7 · 10^6` calls. If each call computes something costly, such as counting the digits of a number, the cost multiplies.

The remedy is to compute the key **once** per element and store it. Make a vector of pairs `(key, element)` or `(key, index)`, and sort that. The comparison then costs one step, whatever the key was. In short: compare cheap stored values, never recompute.

### What it costs

The lambda itself is free. The compiler knows its body at the place where `sort` is called, so it can build the comparison into the sort. A lambda is usually as fast as the plain `<`.

What costs is what you do inside. Comparing two `string` members costs the length of their common beginning. Copying a `string` parameter, by leaving out the `&`, costs the length of the string, and you pay it for every call.

### Where the picture breaks

The clerk with the rulebook can read a rule such as "the runner who looks fitter goes first" and make sense of it. `sort` can only follow the rule that the code gives. A rule that is only sometimes true, or that depends on the order of the questions, leads to trouble.

A clerk also keeps asking for new information. A lambda that captures data must be fed the data in a form it can use. If the captured array changes while the sort runs, the rule changes under its feet. Do not modify captured data inside a comparator or during the sort.

### Common mistakes

> [!watch]
> **A comparator that returns** `int` **or a number.** Symptom: it compiles, but the order is wrong or random. Cause: `return a.x - b.x;` returns a number that is "true" for every nonzero difference. Fix: return a `bool`, `a.x < b.x`.

> [!watch]
> **Parameters by value.** Symptom: the program is far slower than expected. Cause: `[](Film a, Film b)` copies the title strings at every comparison. Fix: `const Film&`.

> [!watch]
> **A missing capture.** Symptom: "`a` is not captured" in the error message. Cause: the lambda uses a variable from the outside, but `[]` is empty. Fix: `[&]`, or name the variable, `[&a]`.

> [!watch]
> **Capturing a loop variable that changes.** Symptom: the order depends on how far the loop has run. Cause: `[&]` captured a variable that the rest of the program modifies. Fix: capture a copy, `[=]` or `[x]`, or finish the changes before sorting.

> [!watch]
> **Sorting by the wrong direction on one key.** Symptom: the first key is right and the second is reversed. Cause: `<` was used where `>` was needed in one line. Fix: for each key, read aloud the line "if different, the **larger/smaller** goes first".

> [!watch]
> **The expensive key recomputed.** Symptom: time limit exceeded although `n log n` looks fine. Cause: the comparator counts digits or builds a string each time. Fix: compute the key once and store it next to the element.

> [!watch] **A tie that nobody decided.** Symptom: equal years come out in another order than expected, and it differs between machines. Cause: the rule compares only the year, so for equal years any order is allowed. Fix: add a last key that is always different, such as the title or the original position.


### Check yourself

1. **Q1:** What does a comparator return when `a` and `b` are equal in every key?

<details class="answer">
<summary>Show answer</summary>

`false`. A comparator answers "does `a` come strictly before `b`?". Equal elements do not come before each other.

</details>

2. **Q2:** Write the comparator for "longer strings first, and for equal lengths alphabetical".

<details class="answer">
<summary>Show answer</summary>

Use `[](const string& a, const string& b) { if (a.size() != b.size()) return a.size() > b.size(); return a < b; }`. The first comparison puts longer strings first. Equal lengths reach the second comparison, so `"ant"` precedes `"bee"`. Two identical strings compare false in both directions.

</details>

3. **Q3:** A lambda compares positions `i` and `j` by reading a local vector `a` declared outside the lambda. Why would `[]` fail? How could you avoid copying `a`?

<details class="answer">
<summary>Show answer</summary>

The positions are parameters, but the vector is outside the lambda. Capture the vector by reference with `[&a]`. The shorter `[&]` also works. Leave the vector unchanged while sorting the positions so each comparison uses the same values.

</details>

4. **Q4:** What does `ranges::sort(films, greater<>(), &Film::year)` do?

<details class="answer">
<summary>Show answer</summary>

It sorts the films by their `year`, the newest first. The `year` is the projection, and `greater<>()` is the order applied to it.

</details>

5. **Q5:** Why does it help to sort an index array when the records are large?

<details class="answer">
<summary>Show answer</summary>

Only small integers are moved during the sort, not whole records. The records stay where they are, and you also keep the original order.

</details>

6. **Q6:** A rule reads `return a.year > b.year;`. In which order do the films 1999, 2010, 1985 come out?

<details class="answer">
<summary>Answer</summary>

2010, 1999, 1985. The rule says "a comes before b if its year is larger", so the newest film is first.

</details>

### Variants and extensions

- **A named comparator.** If you use the same rule more than once, store the lambda: `auto byLength = [](const Film& a, const Film& b) { ... };` and write `sort(v.begin(), v.end(), byLength);`.
- **A function as comparator.** A normal function `bool cmp(const Film&, const Film&)` also works. Pass its name. It cannot capture outside data, which is why lambdas are more common.
- `auto` **parameters.** `[](const auto& a, const auto& b)` works for any type, the same way a template does.
- **Sorting a slice.** The comparator can be used on part of a range: `sort(v.begin() + l, v.begin() + r, rule)`.
- **Different rules for different needs.** `min_element`, `max_element` and `lower_bound` accept the same kind of comparator as `sort`.

### What to practise next

- **Drill 1:** read `n` films `(title, year, minutes)` and print the titles by year, with the longest film first for the same year.
- **Drill 2:** sort the numbers `1 … n` by the sum of their digits. Equal sums: the smaller number first.
- **Drill 3:** solve practice problem 01, "Nearest first", with a lambda and with a pair of `(distance, position)`.

### Quick recap

- A comparator takes two elements and returns `true` if the first must come strictly before the second.
- Write it as a lambda in the third argument of `sort`: `[](const T& a, const T& b) { … }`.
- For each key except the last, `if (a.key != b.key) return …;`. Use `<` for smaller first and `>` for larger first.
- `[&]` gives the lambda access to outside data, for example an array when sorting positions.
- Pass parameters as `const T&`, return `bool`, and compute expensive keys once.
