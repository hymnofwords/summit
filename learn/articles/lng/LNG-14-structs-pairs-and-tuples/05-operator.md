---
id: LNG-14.05
title: "operator<"
level: L1
hard: false
prereqs: [LNG-14.04]
cues: ["operator<", "overload less than", "sort structs", "no match for operator<", "comparison operator", "cross multiplication", "compare fractions", "const member operator", "scoreboard order"]
---

### The compiler shrugs

You have a vector of players and call `sort(p.begin(), p.end())`. The compiler answers with a hundred lines of text. Somewhere in them is the sentence that matters. A two-line program shows it without the noise:

{{code: LNG-14/no-less.cpp}}

{{code: LNG-14/no-less.diag.md}}

"No match for `operator<`" means: you asked whether one `Point` is smaller than another, and nobody has ever said what that means. For numbers it is built in. For pairs the library defines it. For your own struct, only you can know. Is a point smaller if it is further left? Nearer to the origin? Lower down?

You answer by writing a function with a special name, `operator<`. After that, `a < b` works for your type, and so does everything that relies on it: `sort`, `min`, `max`, `set`, `map` and `priority_queue`.

> [!picture]
> **Everyday picture: telling a new assistant who is served first.** A new assistant starts at a busy desk. You cannot prepare them for every queue in the world. You give one rule for **two** people: "When two customers stand in front of you, the one with an appointment goes first. If both have one, the earlier appointment." With that rule for two, the assistant can arrange a queue of any length.
>
> | At the desk | In C++ |
> |---|---|
> | The rule for two customers | `operator<` |
> | "Does Ann go before Ben?" | `ann < ben` |
> | Answer yes or no | It returns `bool` |
> | Both are equal in every respect | The answer is no, in both directions |
> | Arranging the whole queue with that rule | `sort` |
> | Who goes first? | `min` |
> | The rule never changes while they are sorting | `const` function, no changing data |

![A chain of questions: solved different, penalty different, otherwise the name, each with its own answer](img/operator-less.svg)

### The idea in plain words

Read `a < b` as "**a comes before b**". Do not think "smaller". In a ranking, the player with *more* points comes first. So for players, `a < b` may well mean that `a` has more points. That is fine. The operator describes the order in which you want to see the elements.

### The precise version

The operator is a member function with the name `operator<`. It receives the right-hand side as its parameter. The left-hand side is the object itself.

{{code: LNG-14/snippets.cpp region=operator-less}}

In `a < b`, the plain names `solved`, `penalty` and `name` belong to `a`. The names with `other.` belong to `b`.

The first line needs two things to be right:

- `const Player& other`: the parameter is a constant reference, so nothing is copied.
- `const` after the brackets: comparing does not change the left object. Without this word, `sort` may still work, while `set` and `map` refuse to compile.

### The pattern: "if different, decide"

Look at the body again. Each rule has the same form:

1. If the two differ in this field, return the answer for this field.
2. Otherwise go on to the next rule.

After the line for `solved`, you know that both have solved the same number. So the next line does not have to mention it. The last rule needs no `if`. It returns `name < other.name`, and for two equal names that is false, as it should be.

The direction of each field is visible on its own line: `solved > other.solved` for "more first", `penalty < other.penalty` for "less first". This is easier to check than one long condition with `&&` and `||`.

### Example 1: a small scoreboard

Four players: Mia `3` solved with penalty `50`, Ben `4` and `90`, Ada `3` and `50`, Zoe `3` and `40`. After `sort` with the operator above, the order is worked out like this:

| Comparison | Field that decides | Result |
|---|---|---|
| Ben against all others | solved: `4 > 3` | Ben is first |
| Zoe against Mia and Ada | penalty: `40 < 50` | Zoe is second |
| Ada against Mia | name: `"Ada" < "Mia"` | Ada is third, Mia last |

Nobody told `sort` about penalties or names. It only asks "does this one come before that one?", about `n log n` times.

### A shorter form with tie

The library can do the walk from field to field. List the fields with `tie` on both sides, and for a field that should be in decreasing order, **swap the sides**:

{{code: LNG-14/snippets.cpp region=operator-tie}}

On the left stands `o.laps` and on the right `laps`. So more laps come first. The other two fields are in their natural places. This works for every type, including strings, where a minus sign is not possible. The price is that the swap is easy to overlook, so leave a comment.

Both versions give the same order. In the tests, each was compared on a thousand random tables with a program that counts for every player how many others are ahead.

### Example 2: comparing fractions without dividing

Which is larger, `999999998/999999999` or `999999999/1000000000`? Dividing as `double` gives two numbers that look the same:

{{code: LNG-14/as-double.cpp}}

{{code: LNG-14/as-double.run.md}}

The true difference is about `10^−18`. A `double` near `1` cannot show differences smaller than about `10^−16`. So the comparison by division says "not smaller", and it is wrong.

Use whole numbers. For positive denominators, `a/b < c/d` holds exactly when `a·d < c·b`:

{{code: LNG-14/snippets.cpp region=fraction}}

The constructor moves a minus sign from the denominator to the numerator. That is necessary. Multiplying both sides by a negative number would turn the comparison round.

With numerators and denominators up to `10^9`, the products reach `10^18`, and they fit into a `long long`. For larger values, multiply as `__int128`.

> [!why]
> **Why cross-multiplication is allowed.** Let `b > 0` and `d > 0`. Start from `a/b < c/d`. Multiply both sides by `b·d`, which is positive, so the direction of `<` does not change. On the left, `(a/b) · b·d = a·d`. On the right, `(c/d) · b·d = c·b`. So the statement becomes `a·d < c·b`. Every step can be undone by dividing by the positive number `b·d`, so the two statements are true for exactly the same inputs. Check it on `1/3 < 1/2`: the products are `1·2 = 2` and `1·3 = 3`, and `2 < 3` holds. For equal values such as `1/2` and `2/4`, both products are `4`, so neither is smaller.

### Testing an operator

An operator with three rules has few interesting cases, so test them by hand. Take two objects that differ only in the first field, two that differ only in the second, and so on. Then take two objects whose fields disagree: better in the first and worse in the second. Last, compare an object with itself. The answer must be false. These five small checks find nearly every mistake described below.

### What the operator must guarantee

`sort` trusts your rule. It must satisfy a few conditions, or the result is undefined behaviour:

- **Nothing comes before itself.** `a < a` must be false. So never use `<=` inside the last rule.
- **Not both ways.** If `a < b` is true, `b < a` must be false.
- **Chains hold.** If `a` comes before `b` and `b` before `c`, then `a` comes before `c`.

Field-by-field rules with `<` and `>` satisfy all of them automatically, as the last section showed. Trouble begins with clever formulas, with `<=`, and with "almost equal" for floating-point numbers. [[LNG-15.04]] shows how such a rule crashes a program.

### Equal in the order is not the same as equal

Suppose the operator compares only the points. Then two different players with the same points are "equivalent": neither comes before the other.

For `sort` that is harmless. They end up next to each other, in an unspecified order. For `set` and `map` it has serious consequences. A `set` treats equivalent elements as the same element and **keeps only the first**. A set of players compared by points alone loses everyone who ties.

So for a `set`, the operator must look at enough fields to tell any two elements apart. Adding a unique number as the last field is the usual solution.

### Example problem: the next patient

A clinic treats patients by urgency, with the highest number first. Among equal urgency, the patient who came first is next. Patients arrive and are called at any time.

A `priority_queue` always hands out the **largest** element, by `<`. So here the meaning turns round: the patient to be treated next must be the largest one. In the operator, `a < b` must mean "a is treated *after* b":

```text
bool operator<(const Patient& o) const {
    if (urgency != o.urgency) return urgency < o.urgency;
    return arrival > o.arrival;
}
```

Less urgent means smaller. Among equals, a later arrival means smaller. Many people get this reversed at first. The check is quick: put two patients in, and look at which one `top()` returns. The structure itself is explained in [[DS-04]].

### What it costs

One call of the operator costs a few comparisons. `sort` calls it about `n log₂ n` times. For `n = 10^6`, that is about `2 · 10^7` calls. So the operator must be cheap. No loops over long data, no copies of strings, no square roots. If a key is expensive to compute, compute it once per element, store it as a member, and compare the stored values.

### Where the picture breaks

An assistant can ask back when a rule makes no sense. `sort` cannot. It follows a contradictory rule and may run past the end of the array.

A desk may also use different rules on different days. A type has only one `operator<`. If you need the players once by points and once by name, the second order does not fit into the operator. Then you pass the rule to `sort` as a separate function, a comparator ([[LNG-15.03]]).

### Common mistakes

> [!watch]
> **Missing** `const` **after the brackets.** Symptom: "passing `const Player` as `this` argument discards qualifiers", often deep inside library code. Cause: the library compares constant objects. Fix: `bool operator<(const Player& o) const`.

> [!watch]
> **Using** `<=` **in the last rule.** Symptom: rare crashes inside `sort`, usually with many equal elements. Cause: `a < a` is true. Fix: `<`.

> [!watch]
> **Dropping the equality test.** Symptom: the order is right for most inputs and wrong when fields pull in different directions. Cause: `if (solved > o.solved) return true;` followed directly by the next rule. Fix: test for `!=` first, then return in both cases.

> [!watch] A `set` that swallows elements
> You insert (1, 5) and (1, 7), and the set has one element. Your operator compares only `x`, so both count as equal, and the second one is dropped. Add the remaining fields to the comparison, or a number that is different for each element.

> [!watch]
> **Comparing fractions as** `double`. Symptom: one wrong answer in a hundred tests. Cause: nearby values round to the same number. Fix: cross-multiply in `long long` or `__int128`.

> [!watch]
> **Expecting** `==` **or** `>` **to appear by themselves.** Symptom: `a > b` does not compile. Cause: you defined only `<`. Fix: write `b < a`, or use the operator of the next section.

> [!watch] **A rule that runs in a circle.** Symptom: `sort` gives a different order each time you change the input order. Cause: "A before B if A wins two of three rounds" may give A before B, B before C and C before A. Then no order exists. Fix: a rule must be transitive. Compute **one** key for each element, and compare the keys.


### Check yourself

1. **Q1:** In `x < y`, which object do the plain member names inside the operator belong to?

<details class="answer">
<summary>Show answer</summary>

For the member operator shown here, `x < y` calls `x.operator<(y)`. A plain member name refers to a member of `*this`, which is `x`. The parameter supplies the right-hand object `y`.

</details>

2. **Q2:** Write the last line of an operator that orders by length in decreasing order and then by text in increasing order.

<details class="answer">
<summary>Show answer</summary>

First `if (text.size() != o.text.size()) return text.size() > o.text.size();`, then `return text < o.text;`.

</details>

3. **Q3:** A point has `x` and `y`. The operator returns `x < o.x`. How many elements has a `set` after inserting `(1, 1)`, `(1, 2)` and `(2, 1)`?

<details class="answer">
<summary>Show answer</summary>

Two. The comparator checks only the first coordinate. Neither `(1, 1)` nor `(1, 2)` compares before the other, so the set keeps the first insertion. The point `(2, 1)` has a different first coordinate and is inserted.

</details>

4. **Q4:** Compare `−3/4` and `−2/3` by cross-multiplication.

<details class="answer">
<summary>Show answer</summary>

Both denominators are positive, so multiplying by `4 · 3` preserves the inequality. Compare `−3 · 3 = −9` with `−2 · 4 = −8`. Since `−9 < −8`, the smaller fraction is `−3/4`.

</details>

5. **Q5:** Why is `return tie(laps, time) < tie(o.laps, o.time);` wrong for "more laps first, then less time"?

<details class="answer">
<summary>Show answer</summary>

It puts fewer laps first. Swap the sides of the first field: `tie(o.laps, time) < tie(laps, o.time)`.

</details>

6. **Q6:** An operator returns `x < o.x || y < o.y`. Show with two points that this is not a valid "smaller".

<details class="answer">
<summary>Answer</summary>

Take `(1, 5)` and `(2, 3)`. The first is "smaller", since `1 < 2`. The second is "smaller" too, since `3 < 5`. Both cannot be true at once, so `sort` and `set` may do anything.

</details>

### Variants and extensions

- **Outside the struct.** You can write it as a free function with two parameters: `bool operator<(const Player& a, const Player& b)`. This is useful for a type that you cannot change.
- **Other operators.** `operator+` for vectors and points, `operator==` for equality, and `operator<<` for printing follow the same pattern. Define only those whose meaning every reader would guess.
- **Negative keys.** For a one-time sort, a tuple of keys is shorter than an operator: `(−solved, penalty, name)`.
- **Order by angle.** In geometry, points are sorted around a centre by a cross product. It is an operator of the same kind, without any division ([[GEO-01]]).

### What to practise next

- **Drill 1:** write an operator for books: newest year first, then by title. Test it on three books from the same year.
- **Drill 2:** solve practice problem 02, "Final table", where equal players share a place.
- **Drill 3:** solve practice problem 03, "Fractions in a row".

### Quick recap

- `operator<` tells the library which of two objects comes first. Then `sort`, `min`, `set` and others work.
- Write `bool operator<(const T& o) const`, with both uses of `const`.
- For each field: if different, return the answer. Otherwise go on.
- Equal objects must give false. Use `<`, never `<=`.
- Compare fractions by cross-multiplying with positive denominators.
- A `set` drops elements that are equivalent, so add a unique last field.
