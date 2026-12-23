---
id: LNG-14.03
title: "tuple"
level: L1
hard: false
prereqs: [LNG-14.02]
cues: ["tuple", "get<0>", "tie", "make_tuple", "three values", "events", "unpack", "return several values", "std::ignore", "swap with tie"]
---

### Two halves are not enough

You are planning the staff for a museum. Each visitor has a time of arrival and a time of departure. You want to know the largest number of people inside at once. A neat way is to write down **events**: "at time 5, one more" and "at time 9, one less". Sort the events by time and walk through them.

An event has a time and a change, so a pair would do. But soon you want to know *who* arrived, and perhaps through which door. Now there are three or four values per event, and they should be sorted together.

You could write a struct, with a comparison for it. For a list that you build, sort and throw away within ten lines, that is a lot of ceremony. A **tuple** is a pair with as many places as you like. It compares itself, and it needs no definition.

> [!picture]
> **Everyday picture: a lunch box with numbered compartments.** A lunch box has a fixed number of compartments, numbered from 0. Each has its own kind of content: rice in 0, sauce in 1, fruit in 2. There are no name plates, only the positions. To see everything, you empty the box onto a plate, one compartment after the other.
>
> | The lunch box | In C++ |
> |---|---|
> | A box with three compartments | `tuple<int, int, string>` |
> | Filling all compartments | `{3, 25, "fruit"}` |
> | Opening compartment 1 | `get<1>(t)` |
> | Emptying the box onto labelled plates | `auto [a, b, c] = t;` |
> | Emptying it onto plates already on the table | `tie(a, b, c) = t;` |
> | Number of compartments fixed by the manufacturer | Size and types are fixed while compiling |
> | No name plates | Positions only, so you must remember the meaning |

![A tuple with the values 1, 2, 5 read by get 0, get 1 and get 2, or unpacked into h, m and s](img/tuple.svg)

### The idea in plain words

A tuple is a row of values whose types you choose. It is a struct in which the members have numbers instead of names. You will use two operations nearly all the time: build one with braces, and take it apart with `auto [...]`.

Tuples are compared from left to right, like pairs. The first place decides. If the first places are equal, the second decides, and so on.

### The precise version

The header is `<tuple>`.

| You write | Meaning |
|---|---|
| `tuple<int, int, string> t{4, 2, "east"};` | build one |
| `v.push_back({4, 2, "east"});` | add one to a vector of such tuples |
| `get<0>(t)` | the first place, for reading or writing |
| `auto [time, door, side] = t;` | copies with names of your choice |
| `auto& [time, door, side] = t;` | names for the places themselves |
| `tie(a, b, c) = t;` | store into variables that already exist |
| `make_tuple(x, y, z)` | build one, with the types worked out |

The number in `get<0>` must be known to the compiler. `get<i>(t)` with a loop variable `i` is not possible. The reason is that each place may have a different type. If you want to loop over the places, and all have the same type, use `array<int, 3>`. It compares in the same way.

### Example 1: a clock

Turn a number of seconds into hours, minutes and seconds. One function, three results:

{{code: LNG-14/snippets.cpp region=tuple-basics}}

The braces build the tuple from three expressions. For `3725` the parts are `3725 / 3600 = 1`, `3725 / 60 % 60 = 62 % 60 = 2`, and `3725 % 60 = 5`. At the call, `auto [h, m, s] = toClock(3725);` gives them names again.

The reverse direction shows `tie`:

{{code: LNG-14/snippets.cpp region=tuple-tie}}

`tie(h, m, s)` builds a tuple of **references** to the three variables. Assigning to it writes into them. Here `auto [h, m, s]` would be shorter. `tie` is needed when the variables already exist, for example because they are declared outside a loop.

If you do not need one of the values, put `ignore` in its place: `tie(h, ignore, s) = clock;`.

### Example 2: several assignments at once

`tie` on the left and a tuple on the right give you a simultaneous assignment. Each Fibonacci number is the sum of the two before it:

{{code: LNG-14/snippets.cpp region=tie-swap}}

The right side is computed completely before anything is stored. So `a + b` uses the old `a`, although `a` is about to change. Without that you would need a helper variable.

A small warning: the right side must be a `make_tuple`, which holds copies. With `tie(a, b) = tie(b, a)` the right side holds references. The first assignment changes `a`, and the second then reads the changed value. To swap, use `swap(a, b)`.

### Example 3: the museum

Each visit becomes two events. A visitor who leaves at time `t` is no longer inside at time `t`. So at equal times, the departures must be handled before the arrivals.

{{code: LNG-14/snippets.cpp region=tuple-events}}

The order "departures first" needs no extra code. The change is in the second place, and `−1 < +1`. Equal times are sorted by the change. For the visits `1–5`, `5–9` and `4–6`:

{{trace: LNG-14/events.trace.md}}

At time `5` one visitor leaves and one arrives. The count goes down to `1` and back up to `2`. If arrivals came first, it would reach `3`, and the answer would be wrong.

If a statement says that the place is still occupied at time `t`, arrivals must come first. Then store `0` for an arrival and `1` for a departure, and choose the change from that number. Work out what should happen at equal times, then give that event the smaller number.

To find out *who* was there, add the visitor's number as a third place: `tuple<int, int, int>` with time, change and number. The order of time and change stays the same.

> [!why]
> **Why the events give the right maximum.** Let `c(t)` be the number of visitors inside at time `t`: those with `enter ≤ t < leave`. After processing all events with time at most `t`, the running count equals the number of arrivals up to `t` minus the number of departures up to `t`. A visitor with `enter ≤ t` and `leave ≤ t` adds one and subtracts one, so contributes `0`. A visitor with `enter ≤ t < leave` contributes `1`. So the running count after the last event of time `t` is `c(t)`. Within one time, the departures come first. The count then falls before it rises, so it never goes above the larger of `c` before and `c(t)`. So the largest running count is the largest `c(t)`.

### Example 4: the fields of a search state

You search a building for an exit. There is one key, and some doors need it. To avoid walking in circles, you remember where you have been. But the position alone is not enough. Standing in front of a door with the key is a different situation from standing there without it.

So one situation has three parts: row, column, and whether you hold the key. As a tuple `(r, c, hasKey)` it can go straight into a set: `set<tuple<int, int, bool>> seen;`. The test `seen.count({r, c, hasKey})` asks whether this exact situation occurred before. Forget the third part, and the search would refuse to return to a door after finding the key.

Deciding which values make two situations different is the real work. The tuple only writes the decision down. When the numbers are small, an array with one index per place, such as `seen[r][c][k]`, is faster and says the same.

### Tuple, pair or struct?

| | pair | tuple | struct |
|---|---|---|---|
| Number of values | 2 | any, usually 3 or 4 | any |
| Names | `first`, `second` | positions | your own |
| Needs a definition | no | no | yes |
| Has `<` and `==` | yes | yes | only if you add them |
| Good for | value with index, coordinates | events, sort keys | everything that lives longer |

A tuple is at its best when it is built in one place and unpacked a few lines later. If the program contains `get<2>(x)` in many places, nobody can tell what it means after a week. That is the moment for a struct.

### Example problem: roads by price

You are given `m` roads as `u v w`: two towns and a price. You need them from the cheapest to the most expensive, because a method for choosing roads wants them in that order.

Store each road as `{w, u, v}`. The price goes into the front place, although the input names it last. Then a plain `sort` is enough:

```text
vector<tuple<int, int, int>> roads;
for each line u v w: roads.push_back({w, u, v});
sort(roads.begin(), roads.end());
for (auto [w, u, v] : roads) ...
```

You choose the order of the places, and the sort follows. If you keep the input order `{u, v, w}`, you would have to write your own comparison. This pattern appears in the method for cheapest road networks, [[GR-05]].

A detail: the names in the binding must match the order in the tuple. `auto [u, v, w] : roads` would compile as well, and it would call the price `u`. All three are `int`, so the compiler cannot help you.

### What it costs

A tuple takes the same space as a struct with the same members, up to padding. Access by `get` is worked out while compiling, so it costs nothing at run time. Comparing looks at places from the left until one differs. In the worst case it looks at all of them.

With a `string` in the tuple, copying is more expensive. Use `const auto& [time, name]` in loops, and put the string in the last place, so that it is compared only when everything else is equal.

### Where the picture breaks

In a lunch box, no compartment is more important than another. In a comparison, compartment 0 decides nearly everything, and the last one almost never matters.

You can also carry a lunch box with an empty compartment. A tuple has no empty places. `tuple<int, int> t;` holds two zeros, which look like real data. If "not there" is possible, you need a special value such as `−1`.

### Common mistakes

> [!watch]
> **The wrong value in front.** Symptom: the list is sorted by town and not by price. Cause: the tuple copies the order of the input. Fix: put the deciding value in the first place.

> [!watch]
> **Unpacking in the wrong order.** Symptom: wrong answers without any warning. Cause: `auto [u, v, w]` for a tuple built as `{w, u, v}`. Fix: write a comment with the order at the declaration, and compare with it.

> [!watch]
> **A loop variable in** `get`. Symptom: "the value of `i` is not usable in a constant expression". Cause: the position must be known while compiling. Fix: use `array<int, 3>` if all types are equal.

> [!watch]
> **Wrong order at equal times.** Symptom: the count is too high by one when one visit ends as another begins. Cause: arrivals were processed first. Fix: decide what the statement wants, and give that event the smaller second value.

> [!watch]
> **Using** `tie` **on both sides.** Symptom: both variables have the same value after a "swap". Cause: the right side holds references, not copies. Fix: `make_tuple` on the right, or `swap`.

> [!watch]
> **Forgetting that** `auto [a, b, c]` **makes copies.** Symptom: changes do not reach the vector. Cause: there is no `&`. Fix: `auto& [a, b, c]`.

> [!watch] **Counting positions in** `get` **from one.** Symptom: "tuple index must be in range", or silently the wrong field. Cause: `get<1>(t)` is the **second** value; the first one is `get<0>(t)`. For three values of the same type the compiler cannot warn you. Fix: unpack with names, `auto [cost, from, to] = t;`, so that no numbers are needed.


### Check yourself

1. **Q1:** What is `get<1>(tuple{7, 8, 9})`?

<details class="answer">
<summary>Show answer</summary>

The result is `8`. Tuple indices start at zero, so `get<0>` selects 7, `get<1>` selects 8 and `get<2>` selects 9.

</details>

2. **Q2:** Sort the tuples `(2, 1, 4)`, `(1, 5, 3)` and `(2, 1, 3)`.

<details class="answer">
<summary>Show answer</summary>

`(1, 5, 3)`, `(2, 1, 3)`, `(2, 1, 4)`. The last two agree in two places, so the third decides.

</details>

3. **Q3:** Visits are closed intervals: a visitor is still inside at the moment of leaving. How do you change the events?

<details class="answer">
<summary>Show answer</summary>

At equal times arrivals must come first. Store `(time, 0)` for an arrival and `(time, 1)` for a departure, and add `+1` or `−1` depending on the second value. Another way is to store the departure at time `leave + 1`, if times are whole numbers.

</details>

4. **Q4:** After `int a = 1, b = 2; tie(a, b) = make_tuple(b, a + b);`, what are `a` and `b`?

<details class="answer">
<summary>Show answer</summary>

`a = 2` and `b = 3`. Both expressions on the right used the old values.

</details>

5. **Q5:** You must sort by points in decreasing order and then by name in alphabetical order. Which tuple do you build?

<details class="answer">
<summary>Show answer</summary>

`(−points, name)`, sorted in increasing order. The minus turns the order of the points round, and the names stay as they are. `greater` would turn round both.

</details>

6. **Q6:** You want only the first and the third value of `t = tuple{4, 5, 6}` in the variables `a` and `c`. How do you write that with `tie`?

<details class="answer">
<summary>Answer</summary>

`tie(a, ignore, c) = t;`. The name `std::ignore` stands for a place whose value you do not need. After that, `a` is `4` and `c` is `6`.

</details>

### Variants and extensions

- **The type** `array<int, 3>`. It compares like a tuple, allows `a[i]` with a variable `i`, and can be unpacked with `auto [x, y, z]`. Many contest programmers prefer it when all values are numbers.
- **Keys in** `set` **and** `map`. Tuples work there, as pairs do. A state such as (row, column, keys collected) is a typical key.
- **Comparing structs.** `tie(a.x, a.y) < tie(b.x, b.y)` borrows the order of tuples for your own struct. The next two sections use it.
- **Joining.** `tuple_cat(s, t)` joins two tuples into a longer one. You will rarely need it.

### What to practise next

- **Drill 1:** write `tuple<int, int, int> sorted3(int a, int b, int c)`, which returns the three numbers in increasing order.
- **Drill 2:** extend the museum program so that it prints the first time with the largest number of visitors. That is practice problem 04.
- **Drill 3:** read `n` lines with a date and a name, and print them in order of time with a vector of tuples.

### Quick recap

- A tuple holds a fixed number of values with numbered places.
- Build with braces, take apart with `auto [a, b, c]`, and write into existing variables with `tie`.
- Tuples compare from left to right, so put the deciding value in front.
- Events `(time, change)` sorted together solve many "how many at once" questions. Choose the numbers so that ties come out right.
- For data that lives longer than a few lines, names are worth a struct.
