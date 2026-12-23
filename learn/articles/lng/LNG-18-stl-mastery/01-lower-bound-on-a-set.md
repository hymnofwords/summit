---
id: LNG-18.01
title: "Lower_bound on a set"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["lower_bound on a set", "upper_bound on a set", "smallest element not smaller than x", "largest element at most x", "floor and ceiling in a set", "predecessor and successor", "next free slot", "nearest value in a set", "set::lower_bound versus std::lower_bound", "dereferencing end", "which booking covers this time", "find the neighbours of x", "ordered set queries", "iterator to the first element at least x", "why is my set lower_bound slow"]
---

> [!story] The ferry and the 200,000 questions
> Noor lives on an island. A ferry timetable lists 200,000 departure times for the coming year, in order. A phone app lets people ask: "I will reach the pier at minute x. When does the next ferry leave?" On a busy day the app gets 200,000 questions.
>
> Noor's first version walks down the timetable from the top for each question until it finds a departure that is not earlier than x. For one question that is at most 200,000 steps. For all questions it is up to 200,000 × 200,000 = 4·10^10 steps, which is about 400 seconds at the usual speed of 10^8 steps a second. The phone times out long before the answer comes.
>
> The timetable is **already in order**. When you look for a name in a printed phone book, you do not start on page one. You open the book in the middle, see whether the name is before or after, and halve the search. The set in C++ does exactly this for you. One call, `lower_bound`, finds the first departure that is not earlier than x in about 18 steps. 200,000 questions take 3.5 million steps.

A `set` is more than a bag of distinct numbers. It is a **sorted** collection that can answer questions about order: what comes right before, what comes right after, what is the closest. This section teaches the one call that does most of that work, `lower_bound`, and its sibling `upper_bound`. They are small functions with one famous trap (`end()`), and they are used in a large share of contest problems with a set in them.

### The picture: a ferry timetable

> [!picture] A ferry timetable
> A ferry timetable lists departures in order: 10, 20, 30, 40. A passenger arrives at the pier at some minute x and asks one of four questions. "When is the first ferry I can catch, counting one that leaves exactly now?" "When is the first ferry that leaves strictly after I arrive?" "When did the last ferry that I could still have caught leave?" "What is the nearest ferry in either direction?" Each answer is a position in the same list. If the passenger arrives after the last departure, the answer to the first question is "none": the timetable has run out.
>
> | At the pier | In the set |
> |---|---|
> | the timetable, in order | a `set<int>`, sorted by `<` |
> | arrive at minute x | the query value x |
> | the first ferry I can catch, now included | `s.lower_bound(x)` |
> | the first ferry strictly after now | `s.upper_bound(x)` |
> | the last ferry that already left, or leaves now | the element before `upper_bound(x)` |
> | "no more ferries today" | the iterator `s.end()` |
> | the sign that says "nothing before the first ferry" | `s.begin()` |

![A row of departures 10, 20, 30 and 40. A query at 25 sits between 20 and 30. Lower bound and upper bound both give 30, and the floor is 20.](img/ferry.svg)

### The idea in plain words

A `set<int>` keeps its numbers in increasing order, each number at most once. Because it is ordered, it can do a **binary search** on its own. Two member functions give you the answer without any loop:

- `s.lower_bound(x)` returns an iterator to the **first element that is not smaller than x**, in other words the smallest element that is at least x.
- `s.upper_bound(x)` returns an iterator to the **first element that is larger than x**.

Both return `s.end()` when no such element exists. Both take O(log n) time.

The two differ only when x itself is in the set. With the timetable 10, 20, 30, 40 and x = 20, `lower_bound(20)` points at 20 (not smaller than 20) and `upper_bound(20)` points at 30 (strictly larger). When x is not in the set, they agree.

From these two calls you can build the four neighbour queries that contest problems ask for. Call them **ceil** (the smallest element at least x), **above** (the smallest element strictly larger than x), **floor** (the largest element at most x) and **below** (the largest element strictly smaller than x). `lower_bound` is the ceil. `upper_bound` is "above". Floor and below need one step back, and that step is where the checks come in.

### A tiny example by hand

The set is {10, 20, 30, 40}. This table was printed by a program that calls the functions, so every cell is a real answer. "end" means the iterator `s.end()`.

{{trace: LNG-18/bounds.trace.md}}

Look at the rows for 10, 20 and 40, where x is in the set: `lower_bound` stays on x, `upper_bound` moves one step on. Look at the rows for 5 and 45, where x is outside the set: for 5 there is nothing below, so the floor is "none"; for 45 there is nothing above, so `lower_bound` is `end` and the ceil is "none". Every answer in the table is a position in the same sorted list.

### The precise version

**Definitions.** Let S be a sorted set and x a value of the same type.

1. `lower_bound(x)` is the position of the first element e with `!(e < x)`.
2. `upper_bound(x)` is the position of the first element e with `x < e`.
3. If there is no such element, the answer is `end()`.

**The four neighbour queries.** All four are short, and the code below is the one tested in the stress run of this article.

{{code: LNG-18/snippets.cpp region=set-ceil-floor}}

`ceilOf` is `lower_bound` plus one check, and `floorOf` is `upper_bound`, a check for `begin()`, and `prev`. The check order is the important part. `upper_bound(x) == begin()` means every element is larger than x, so there is no floor. If you skip that check and write `*prev(s.upper_bound(x))` you read memory before the first element, which is undefined behaviour.

The strict versions use the same two calls in a different way.

{{code: LNG-18/snippets.cpp region=set-strict}}

For "above" there is no step back: `upper_bound` already gives the first element larger than x. For "below" the step back is from `lower_bound`, because `lower_bound(x)` is the first element that is **not smaller** than x, so the one before it is the last that **is** smaller.

**The nearest value.** A question that appears in many forms is "which element of the set is closest to x?" The answer is either the ceil or the floor, and you compare the two distances.

{{code: LNG-18/snippets.cpp region=set-nearest}}

The function uses only the ceil, `hi`, and the element before it. If there is no `hi`, the answer is the last element. If `hi` is the first element, there is no element before it and the answer is `hi`. Otherwise it compares `x - lo` with `hi - x`, and a tie goes to the smaller element.

**A trap that compiles.** There is also a free function `std::lower_bound(first, last, x)` that works on any sorted range. It accepts a set's iterators and returns the right answer, but it is slow.

{{code: LNG-18/snippets.cpp region=set-wrong-lower}}

A set's iterators are **bidirectional**: they can step one element at a time but cannot jump. The free function needs to move to the middle of the range, and with these iterators moving costs one step per element. The number of comparisons is still about log n, but the number of steps is about n. A `vector` has random-access iterators, so for a vector the free function is fast. The rule is short: **for a set, write** `s.lower_bound(x)`**, with the dot; for a vector, write** `lower_bound(v.begin(), v.end(), x)`. [[LNG-17.04]] and [[LNG-17.09]] show a measured run of this mistake.

### Why it works

Think of the set as a binary search tree. Each node holds a value; everything in the left part is smaller, everything in the right part is larger.

To find `lower_bound(x)`, start at the root with a note "best so far: end". At each node with value v:

- if v is not smaller than x, then v is a candidate. Write it down as the best so far, and go **left**, because there may be a smaller candidate there;
- if v is smaller than x, v is not a candidate. Go **right**, because everything on the left is smaller still.

When you run out of nodes, the note holds the answer. Each step goes one level down, and a balanced tree of n nodes has about log₂ n levels. That is the O(log n).

**Why the note is right.** Keep this promise at every step: the answer is either the note or something inside the part of the tree we have not left yet. At the start the promise holds, because we have not left anything. Now take one step.

- At a node v that is not smaller than x, we go left. The right part of v holds values larger than v, and v is already a candidate, so nothing there can beat v. The promise still holds.
- At a node v that is smaller than x, we go right. The left part of v holds values smaller than v, so they are all smaller than x too, and none of them qualifies. The promise still holds.

When we fall off the tree, there is no "part not left yet", so the promise says the answer is the note. The same proof works for `upper_bound`, with "larger than x" in place of "not smaller than x".

**Why floor is "one before upper_bound".** The elements in order are e₁ < e₂ < … < eₙ. `upper_bound(x)` points at the first eₖ with x < eₖ. Then e₁ … eₖ₋₁ are all at most x, and eₖ₋₁ is the largest of them. So floor = eₖ₋₁ = `prev(upper_bound(x))`, as long as k > 1. If k = 1, every element is larger than x and there is no floor.

**Check on the tiny example.** Take x = 15 in {10, 20, 30, 40}. `upper_bound(15)` is 20, which is position 2. The element before it is 10, and the trace shows floor 10 in the row for 15. For x = 35, `upper_bound` is 40 and the element before it is 30, which is the floor in that row. For x = 5, `upper_bound(5)` is `begin()`, so there is no element before it, and the trace shows `none`.

### What it costs

| Operation on a `set` of n elements | Time |
|---|---|
| `lower_bound`, `upper_bound`, `find`, `count` | O(log n) |
| `insert`, `erase` by value | O(log n) |
| `begin()`, `end()`, `prev`, `next` by one step | O(1) |
| `std::lower_bound(s.begin(), s.end(), x)` | O(n) steps, O(log n) comparisons |

A set uses about 40 bytes or more per element (a node with three pointers, a colour and the value), so one million numbers take about 40 MB. A sorted `vector<int>` takes 4 MB for the same numbers, and its `lower_bound` is fast too. The vector is the better tool if the data does **not change** after you build it. The set wins when you insert and erase between queries. Laaksonen measured that for counting distinct numbers, sorting a vector was more than ten times faster than inserting into a set, though both are O(n log n) [[book:GCP:81|(p. 67)]]. Use a set for what a set is good at: **changing** data with **order** questions.

### Example problem E1: the appointment desk

> **Problem.** A desk takes bookings for time ranges. A booking [l, r) is the time from l up to but not including r. Three operations arrive one by one. `B l r`: book [l, r) if it overlaps no existing booking, and print 1; otherwise print 0. `C l`: cancel the booking that starts at l, and print 1 if there was one, else 0. `W t`: print the `l r` of the booking that covers time t, or -1 if none does.
>
> Limits: up to 2·10^5 operations, times up to 10^9.

**Plan.**
1. Keep the bookings in a `map<int,int>` from start to end. Because the bookings never overlap, they are also in order by end, so the map is sorted both ways.
2. To book [l, r), only two existing bookings can be in the way: the first one starting at l or later (it may start before r), and the last one starting before l (it may end after l). Everything else is too far away to overlap.
3. `lower_bound(l)` gives the first booking starting at l or later. If it exists and starts before r, there is an overlap.
4. `prev` of that iterator is the last booking starting before l, if there is one. If it ends after l, there is an overlap.
5. To cover a time t, take `upper_bound(t)`, the first booking starting after t. The one before it is the only candidate; it covers t if it ends after t.

**Why only two neighbours?** Call the first booking that starts at l or later N, and the last booking that starts before l P. Suppose some other booking A overlaps [l, r). There are two cases.

- A starts at l or later. To overlap, A must start before r. But N starts at or before A's start, so N starts before r too, and N overlaps. The test on N would have caught it.
- A starts before l, and A is not P. Then P starts after A and before l. Bookings never overlap, so A ends at or before P's start, which is before l. So A cannot overlap [l, r). This case cannot happen.

So an overlap exists only if N or P overlaps, and two checks are enough.

{{code: LNG-18/booking.teach.cpp region=solve}}

Half-open ranges make adjacent bookings legal: [1, 3) and [3, 5) share no time. That is why the tests use `<` and `>` and never `<=`. The program was checked against a brute-force program that scans all bookings, on 1,000 random small diaries and 8 hand-made inputs. The hand-made inputs include an empty diary, touching bookings, a booking inside a larger gap, a cancel of a missing booking, and the same start time twice.

**Cost.** Each operation is O(log n), so 2·10^5 operations are about 3.5 million steps.

**Contest version.** It does the same in fewer lines, with the checks inlined.

{{code: LNG-18/booking.contest.cpp region=snippet}}

### Where the picture breaks

- **A timetable is fixed.** A set can change between queries. After an insert or an erase, an old iterator may be invalid. Erasing an element invalidates only the iterators that point at it; inserting invalidates none. But always ask again after a change.
- **A passenger can see "none".** In code, "none" is the iterator `end()`, and reading it is a bug. The picture tells you to look; it does not enforce it.
- **Ferries are numbers.** A set can hold anything that has a strict order: pairs, strings, structs with an operator. The picture covers only numbers, and [[LNG-18.03]] covers the rest.
- **A timetable has one copy of each time.** A `set` drops duplicates. If two ferries leave at 30, the set holds one. For copies, use a `multiset` ([[LNG-18.02]]).

### Mistakes and misconceptions

> [!watch] Dereferencing end()
> `*s.lower_bound(x)` with no check crashes or prints garbage when every element is smaller than x. In the example set, `*s.lower_bound(45)` reads past the last element. Always compare with `s.end()` before you read.

> [!watch] Confusing lower_bound and upper_bound
> They differ only when x is in the set. If a problem says "at least x", use `lower_bound`. If it says "more than x", use `upper_bound`. Test with x equal to an element: the smallest case that separates them is a set {5} and x = 5.

> [!watch] Using std::lower_bound on a set
> `std::lower_bound(s.begin(), s.end(), x)` compiles and is correct, but it takes O(n) steps. Write `s.lower_bound(x)`.

> [!watch] Calling prev on begin()
> `prev(s.begin())` is undefined behaviour. For the floor, check `upper_bound(x) == s.begin()` first. Smallest case: a set with one element and x smaller than it.

> [!watch] Using <= for half-open ranges
> For [l, r) ranges, adjacent bookings are legal. Comparing with `<=` rejects [1, 3) followed by [3, 5). Say the boundaries out loud: "ends at 3" and "starts at 3" do not collide.

> [!watch] Expecting duplicates in a set
> `s.insert(30)` twice leaves one 30. If copies matter, you need a `multiset`, and `erase(x)` will behave differently ([[LNG-18.02]]).

> [!watch] Searching with count or find when you need the neighbour
> `find(x)` only answers "is x there?". When x is not there, you need `lower_bound` to learn where it would go.

### Check yourself

**1. Predict the output.**
`set<int> s = {10, 20, 30, 40};` What do `*s.lower_bound(20)` and `*s.upper_bound(20)` print?

<details class="answer">
<summary>Show answer</summary>

The outputs are 20 and 30. The lower bound allows equality and the upper bound requires a strictly larger key. For a missing key such as 25, both point to 30. For 40 the upper bound is `end()`, so check it before dereferencing.

</details>

**2. Find the bug.**
A student writes `cout << *prev(s.upper_bound(x));` to print the largest element at most x. For which x does the program break, and how do you fix it?

<details class="answer">
<summary>Show answer</summary>

It breaks when every element is larger than x, because `upper_bound(x)` is then `begin()`, and `prev(begin())` is undefined. Fix: `auto it = s.upper_bound(x); if (it == s.begin()) { /* no floor */ } else cout << *prev(it);`.

</details>

**3. Predict the result.**
With `s = {10, 20, 30, 40}`, what is `nearestTo(s, 25)`? What about `nearestTo(s, 26)`?

<details class="answer">
<summary>Show answer</summary>

`nearestTo(s, 25)` is 20, because 25 − 20 = 5 and 30 − 25 = 5 are equal and a tie goes to the smaller element. `nearestTo(s, 26)` is 30, because 30 − 26 = 4 is less than 26 − 20 = 6.

</details>

**4. Complexity.**
An application inserts 10^5 numbers into a set and then asks 10^5 questions "smallest element at least x". How many steps is that, roughly, and what changes if the questions use `std::lower_bound(s.begin(), s.end(), x)` instead?

<details class="answer">
<summary>Show answer</summary>

With `s.lower_bound(x)`: about 10^5 × 17 = 1.7 million steps for the questions, plus about the same for the inserts. With the free function: each question takes about 10^5 steps because the set's iterators move one element at a time, so 10^10 steps in all, which is far too slow.

</details>

**5. Spot the missing check.**
In the appointment desk, why does `tryBook` test `next != diary.begin()` before it calls `prev(next)`?

<details class="answer">
<summary>Show answer</summary>

If `next` is `begin()`, there is no booking before it, and `prev(begin())` is undefined behaviour. The check also expresses the rule: with no earlier booking, only the later one can collide.

</details>

**6. Design.**
You need to know whether any element of the set lies in the range [a, b] (both ends included). Write the test with one call.

<details class="answer">
<summary>Show answer</summary>

`auto it = s.lower_bound(a); bool any = it != s.end() && *it <= b;`. The first element not smaller than a is the best candidate: if even that one is larger than b, nothing lies in the range.

</details>

### Variants and extensions

- **Descending sets.** `set<int, greater<int>>` keeps the largest first. Then `lower_bound(x)` returns the first element that is not *greater* than x, so the meaning flips. Test with one small example before you trust it.
- **Maps.** `map` has the same member functions and works on keys ([[LNG-18.03]]).
- **Counting elements in a range.** With a set you can find the two iterators, but `distance` between them is O(n). Counting in a range quickly needs a different tool: a sorted vector, or the policy-based tree of [[LNG-18.08]].
- **Next free number.** A set of free numbers answers "give me the smallest free number at least x" with `lower_bound`, and erasing it takes it.

### What to practise next

- **Drill 1:** write `floorOf`, `ceilOf`, `aboveOf` and `belowOf` from memory and test each on a set with one element and x below, equal to and above it.
- **Drill 2:** take a sorted list of start times and answer 10 queries "next start at or after t" with a set.
- **Drill 3:** change the appointment desk so that bookings need a gap of at least 1 between them.

### Quick recap

- A set is sorted. `s.lower_bound(x)` is the first element not smaller than x, `s.upper_bound(x)` the first larger than x.
- Both return `end()` when nothing qualifies. Check before you read.
- Floor is the element before `upper_bound`, and below is the element before `lower_bound`. Check `begin()` before stepping back.
- For a set, write `s.lower_bound(x)`; the free function is correct but takes O(n) steps.
- Each query is O(log n). A sorted vector is faster if the data never changes.
- Only the two neighbours of the query position can matter in an overlap test, so a set of intervals needs two checks.
