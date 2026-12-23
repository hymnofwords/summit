---
id: LNG-14.01
title: "struct"
level: L1
hard: false
prereqs: [LNG-04.01, LNG-09.02, LNG-10.02]
cues: ["struct", "members", "fields", "record", "constructor", "member function", "default member values", "designated initialiser", "parallel arrays", "dot operator"]
---

### Three arrays that fall out of step

A depot has a list of parcels. Each one has a number, a weight and a city. You already know arrays, so you might keep three of them: `id[i]`, `weight[i]` and `city[i]`. Position `i` in each array belongs to the same parcel.

That works until you sort by weight. Sorting moves the weights and nothing else. Now `weight[0]` belongs to one parcel and `city[0]` to another. Every row of data has been torn apart, and no error message tells you.

The three values belong together, so they should travel together. A **struct** lets you build one type that holds all of them. After that you have one list of parcels, not three lists of parts.

> [!picture]
> **Everyday picture: a filled-in parcel label.** Every parcel carries a label with the same printed lines: number, weight, city. The printed form is one thing. Each filled-in label is another. Wherever the parcel goes, its label goes with it, with all lines on it.
>
> | At the depot | In C++ |
> |---|---|
> | The blank form, as designed | The struct definition, `struct Parcel { … };` |
> | One filled-in label | An object: `Parcel p;` |
> | A printed line, such as "city" | A member: `string city;` |
> | Reading the city from one label | `p.city` |
> | A stack of labels | `vector<Parcel>` |
> | Photocopying a label | `Parcel q = p;`, a copy of all members |
> | Lines with a pre-printed default | `int weight = 0;` inside the struct |

![Left: ids, weights and cities in three arrays that must move together. Right: a vector of parcels, each holding its own three values](img/struct.svg)

### The idea in plain words

A struct definition describes a new type. It creates no object, in the same way that a blank form is not a label. It says: "a `Parcel` consists of these parts, with these names and types".

After the definition, `Parcel` can be used like `int`. You can declare variables, put them in a vector, pass them to functions and return them. The dot picks out one part.

### The precise version

{{code: LNG-14/snippets.cpp region=parcel}}

The parts are called **members**. Each has its own type. Three details matter:

- The closing brace needs a semicolon after it. It is the only block you have met so far that does.
- The `= 0` after a member is its default. A new `Parcel` starts with it unless you say something else. Without a default, an `int` member of a local object holds rubbish. A `string` member is always empty at first, because `string` takes care of itself.
- Define the struct above the code that uses it, normally near the top of the file, outside all functions.

A struct can be filled in several ways. This program shows them:

{{code: LNG-14/init.cpp}}

{{code: LNG-14/init.run.md}}

With `{7, 250, "Leeds"}`, values go to the members in the order of their declaration. With `{.id = 8, .city = "York"}`, you name the members, and the others keep their defaults. The names must appear in the order of the definition. Parcel `c` has weight `0`, because no weight was given.

### Copies are complete and independent

Look at `d` in the output. It started as a copy of `b`, and then its weight became `999`. Parcel `b` still weighs `250`. Assigning one struct to another copies every member, including whole strings and vectors.

That is convenient, and it has a price. A struct with a large vector inside is expensive to copy. So pass structs to functions by `const` reference, as you do with strings ([[LNG-09.02]]):

{{code: LNG-14/snippets.cpp region=parcel-use}}

The loop uses `const Parcel& p` for the same reason. Plain `Parcel p` would copy each parcel, with its string, at every step.

### Example 1: the heaviest parcel

Find the heaviest parcel and report all of its data. With three arrays you would have to remember a position. With a struct you can keep the parcel itself.

{{code: LNG-14/snippets.cpp region=heaviest}}

The line `best = p;` copies number, weight and city together. Nothing can be forgotten. Here are four parcels:

{{trace: LNG-14/heaviest.trace.md}}

Two parcels weigh `900`. The comparison uses `>`, so the first of them stays. With `>=` the last one would win. When a statement says something about ties, this one character decides.

### Functions inside a struct

A struct may also contain functions. They are called with the dot, and inside them the members are used by name.

{{code: LNG-14/snippets.cpp region=member-functions}}

`r.area()` means "the area of this rectangle". Inside `area`, the names `width` and `height` refer to the members of `r`.

The word `const` after the brackets is a promise: this function does not change the object. You need it if the rectangle is `const`, for example because it came in through a `const Rect&`. `scale` does change the object, so it has no `const`.

In contests, member functions are useful for short questions about one object, such as an area, a length or a distance. For everything else, ordinary functions do as well.

### Constructors

Sometimes a new object should be checked or tidied up as it is made. A **constructor** does that. It has the name of the struct and no return type.

{{code: LNG-14/snippets.cpp region=constructor}}

The part after the colon is the **member initialiser list**. It fills the members before the body runs. Whatever order the two ends are given in, every `Segment` has `from <= to`. Later code can rely on it.

One consequence catches many beginners. As soon as you write a constructor, the automatic empty one disappears. `Segment s;` no longer compiles, and neither does `vector<Segment> v(10);`. If you need them, write defaults for the parameters: `Segment(int a = 0, int b = 0)`.

> [!why]
> **Why sorting a vector of structs cannot tear rows apart.** Sorting only ever moves or swaps whole elements. An element of a `vector<Parcel>` is a complete parcel, with all its members inside it. A swap of two elements exchanges all members at once. Suppose that before the swap every element contains the three values of one real parcel. After the swap the same is true, because each triple has only changed its place. So the property "each element is one real parcel" holds at the start, survives every step, and holds at the end. With three separate arrays, a swap in one array breaks the matching property at once, and two more swaps are needed to repair it.

### Example 2: reading a list of structs

Reading input follows one pattern. Create the vector with `n` elements, then fill each one through a reference:

```text
vector<Parcel> parcels(n);
for (Parcel& p : parcels) cin >> p.id >> p.weight >> p.city;
```

The `&` is needed. Without it, each `p` is a copy, the input goes into the copy, and the vector stays full of zeros. The order of the `cin` parts follows the **input format**, which need not be the order of the members.

### Structs inside structs

Members can be of any type, including other structs and containers. A `Delivery` might hold a `Parcel`, a driver's name and a `vector<int>` of stops. You reach inner parts with several dots: `d.parcel.city`. Read such an expression from left to right, one step per dot.

A struct cannot contain an object of its own type, because it would have to be infinitely large. Tree nodes contain *indices* of other nodes ([[LNG-13.07]]).

### Choosing the members

Two questions help when you design a struct. What does one line of the input describe? That is usually one object. And which facts do you need to *change together*? Those belong in the same object too. Leave out what can be computed from the rest, such as the area of a rectangle with known sides. A stored copy of such a value can go out of date.

### Example problem: the returning customers

You are given `n` orders. Each has a customer number and an amount. For each customer, report the number of orders and the total, and then name the customer with the highest total.

Two facts per customer belong together, so make a struct: `struct Account { int orders = 0; long long total = 0; };`. Customer numbers go up to `n`, so a `vector<Account> acc(n + 1);` gives every customer an account with zeros. For each order with customer `c` and amount `x`:

```text
Account& a = acc[c];
++a.orders;
a.total += x;
```

The reference saves typing `acc[c]` twice. It is safe here, because the vector does not grow during the loop. The final search is the "heaviest parcel" loop again. Notice that `total` is a `long long`, since many orders add up. Choosing the type of each member is part of designing the struct.

### What it costs

A struct takes the space of its members, plus some padding ([[LNG-13.05]]). Reaching `p.weight` is as fast as reading a plain variable. The compiler knows the distance from the start of the object to every member.

Copying costs as much as copying each member. For a struct of a few numbers that is nothing. For one with strings or vectors, it is proportional to their lengths.

### Where the picture breaks

A local record can have members that are still uninitialised. For `struct Point { int x, y; };`, assigning `p.x` after `Point p;` leaves `p.y` uninitialised. Reading that coordinate is unsafe. Use `Point p{};` to start both at zero, or supply both coordinates when constructing the point.

Also, a paper form can be extended with a note in the margin. A struct cannot get new members while the program runs. All objects of one type have exactly the same parts.

### Common mistakes

> [!watch]
> **Missing semicolon after the closing brace.** Symptom: a strange error on the line *below* the struct. Cause: the compiler reads on, looking for the end of the declaration. Fix: `};`. If an error makes no sense, look at the line above.

> [!watch]
> **Reading into copies.** Symptom: all members are zero after the input loop. Cause: `for (Parcel p : parcels) cin >> p.id;` fills a copy. Fix: `for (Parcel& p : parcels)`.

> [!watch]
> **Members without starting values.** Symptom: totals begin at strange numbers. Cause: `int total;` in a local object is not set to zero. Fix: give every number a default, `int total = 0;`.

> [!watch]
> **Values in the wrong order.** Symptom: `Parcel{250, 7, "Leeds"}` compiles and gives a parcel with weight `7`. Cause: the order of the members decides, and both are `int`. Fix: name them, `{.id = 7, .weight = 250}`.

> [!watch]
> **Losing the empty constructor.** Symptom: "no matching function for call to `Segment::Segment()`". Cause: your own constructor replaced the automatic one. Fix: give its parameters defaults, or use a struct without a constructor.

> [!watch]
> **Printing or comparing a struct directly.** Symptom: "no match for `operator<<`" or "no match for `operator==`". Cause: the compiler does not know how your type should be printed or compared. Fix: print the members one by one. [[LNG-14.05]] and [[LNG-14.06]] deal with comparing.

> [!watch] **Passing a large struct by value.** Symptom: a function that only reads is slow. Cause: `void show(Parcel p)` copies the whole parcel, with its string, at each call. With `10⁵` calls that is `10⁵` strings. Fix: `const Parcel& p` hands over the original for reading only.


### Check yourself

1. **Q1:** `struct Box { int a = 2; int b; };` and `Box x{5};`. What are `x.a` and `x.b`?

<details class="answer">
<summary>Show answer</summary>

`x.a` is `5`. `x.b` is `0`: with braces, members that are not listed get their default, and without a default they are zeroed.

</details>

2. **Q2:** `Parcel q = p; q.city = "Hull";`. Does `p.city` change?

<details class="answer">
<summary>Show answer</summary>

No. `q` is an independent copy. With `Parcel& q = p;` it would change.

</details>

3. **Q3:** Why does `area` have the word `const` after its brackets?

<details class="answer">
<summary>Show answer</summary>

It promises not to change the rectangle. Only such functions may be called on a `const` object, for example one passed as `const Rect&`.

</details>

4. **Q4:** You have `vector<int> a, b;` of equal length and want to sort by `a`, keeping matching elements of `b` next to them. What do you do?

<details class="answer">
<summary>Show answer</summary>

Combine them into one vector of structs, or of pairs, then sort that vector. [[LNG-14.02]] shows the version with pairs.

</details>

5. **Q5:** In the search for the heaviest parcel, how do you get the *last* of several equal ones?

<details class="answer">
<summary>Show answer</summary>

Use `>=` in place of `>`. Then an equal parcel that comes later replaces the current best.

</details>

6. **Q6:** `struct P { int x = 0, y = 0; };`. What does the program print for `P a; P b = a; b.x = 5; cout << a.x << b.x;`?

<details class="answer">
<summary>Answer</summary>

`05`. `b` is a copy of `a`, so changing `b.x` leaves `a.x` at its starting value `0`.

</details>

### Variants and extensions

- **The word** `class`. In C++, `class` and `struct` are nearly the same. Members of a `class` are private unless you say otherwise, so outside code cannot use them. Contest code uses `struct`.
- **Several return values.** A function may return a struct. `return {lo, hi, count};` fills it in order.
- **Unpacking.** `auto [id, weight, city] = p;` gives names to copies of the members. With `auto&` the names refer to the members themselves.
- **Local structs.** A struct may be defined inside a function if only that function needs it.

### What to practise next

- **Drill 1:** write `struct Student { string name; int points = 0; };`, read `n` students and print the one with the most points.
- **Drill 2:** add a member function `double average() const` to a struct that holds a total and a count. Decide what it does when the count is zero.
- **Drill 3:** take an old program with parallel arrays and replace them by one vector of structs.

### Quick recap

- A struct bundles values that belong together into one type. The definition ends with `};`.
- Use the dot to reach a member, and give number members a default value.
- Assignment copies all members. Pass structs by `const&`.
- A `vector` of structs keeps each record complete, also when you sort it.
- Member functions answer questions about one object. Constructors prepare it.
