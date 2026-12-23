---
id: LNG-17.03
title: "Pair"
level: L1
hard: false
prereqs: [LNG-17.02, LNG-14.02]
cues: ["pair", "first and second", "make_pair", "structured binding", "tie", "pair comparison", "vector of pairs", "pair in priority_queue", "map element is a pair", "cost and node", "min-heap of pairs", "const key"]
---

### Carry the reason along with the value

You run a small delivery service. Each order has a cost to deliver, and an id so that you know which order it is. You want to handle the cheapest order first. A queue that keeps only the costs tells you the cost `3`, and then you have no idea which order that was. A queue that keeps only the ids cannot tell which is cheapest. You need to keep **both** together, and have the container sort by the cost.

The `pair` is the small card that does this. It holds two values, glued together, and the library knows how to compare two cards. You met `pair` as a type in [[LNG-14.02]], where it carried a value and its original position through a sort. This section shows what makes `pair` the most used type in the whole toolbox: it is the **unit that the containers pass around**. A map stores its entries as pairs. A priority queue is mostly used with pairs of `(priority, thing)`. A set of pairs is a set of points. Once you see that, half of the interface of the next four sections is explained.

> [!picture]
> **Everyday picture: an index card with two boxes.** Each card in a card box has two fields: the left one says what to sort by (a price, a date, a distance), and the right one says what the card is about (an order number, a name, a place). Cards go into different boxes: one box keeps them in the order they arrived, another keeps them sorted, and a third always hands you the card with the smallest left field. To compare two cards, look at the left field first. Only when the left fields are equal do you look at the right ones.
>
> | On the card | In C++ |
> |---|---|
> | The card | a `pair<A, B>` |
> | The left field | `p.first` |
> | The right field | `p.second` |
> | Writing a card | `{a, b}` or `make_pair(a, b)` |
> | Reading both fields into two names | `auto [a, b] = p;` or `tie(a, b) = p;` |
> | Comparing two cards | `p < q`: first fields, then second fields |
> | A box that keeps cards in arrival order | `vector<pair<A, B>>` |
> | A box that hands you the smallest card | `priority_queue` with `greater<>` |
> | A box where each left field is unique, and the right field is the content | `map<A, B>`, whose entries are `pair<const A, B>` |

![The pair card is the element of a vector, the entry of a map and the item of a priority queue](img/card.svg)

### The idea in plain words

A `pair<A, B>` holds a value of type `A` in `first` and a value of type `B` in `second`. That is all it stores. The comparison operators come with it. Two pairs are compared **lexicographically**: if the first fields differ, they decide. If the first fields are equal, the second fields decide.

This means a pair of `(cost, id)` sorts by cost, and breaks ties by id. You get a complete, well-behaved order without writing a comparator. The cost goes first because that is the key you care about. Everything else is a tie-breaker, or a passenger.

### The precise version

The notations you need:

{{code: LNG-17/snippets.cpp region=pair-in-containers}}

Go through the code line by line.

- `vector<pair<int, string>> v = {{3, "c"}, {1, "z"}, {1, "a"}};` writes three cards with braces. The type of the card is known from the vector, so you do not need `make_pair`.
- `sort(v.begin(), v.end())` orders the cards by `first`, then by `second`. The result is `{1, "a"}, {1, "z"}, {3, "c"}`.
- `for (auto& [num, name] : v) num *= 10;` is a **structured binding**. It gives names to the two fields of each card. The `&` makes `num` and `name` references to the real fields, so the change reaches the vector. Without the `&`, each loop round would make a copy of the card, and the change would be lost.
- `tie(a, b) = make_pair(5, 6);` assigns to two existing variables. It is handy when `a` and `b` were declared earlier.
- The last lines build a priority queue of `(cost, node)` with the type `pair<long long, int>`. With `greater<>` as the third template argument, the smallest pair comes out first. For the pairs `(7, 1)`, `(3, 2)` and `(3, 1)`, the smallest is `(3, 1)`: the costs tie, and the node `1` is smaller than `2`.

The next table makes the order of a priority queue visible. It pushes `(7, 1)`, `(3, 2)`, `(9, 0)` and `(3, 1)` into two heaps and pops them one by one:

{{trace: LNG-17/pairs.trace.md}}

The default heap hands out the **largest** pair first: `(9, 0)`, then `(7, 1)`, then `(3, 2)` before `(3, 1)`. The heap with `greater<>` hands out the smallest pair first. In both, the second field only matters when the first fields tie. This is the reason why graph algorithms write `(distance, node)` in that order, and not `(node, distance)`.

### Example 1: sorting positions with their values

A dispatcher has four deliveries with costs `{30, 10, 20, 10}`. The cheaper delivery goes first. If two cost the same, the earlier order wins. Before reading the code, predict the first two positions, counting from zero.

{{code: LNG-17/snippets.cpp region=positions-by-value}}

The two cheapest orders become `(10, 1)` and `(10, 3)`. Their costs tie, so `1` beats `3`. Read the second fields of the sorted cards `(10, 1), (10, 3), (20, 2), (30, 0)` and you get the dispatch order `1, 3, 2, 0`.

Did `sort` have to preserve a tie? The costs tied, but the **pairs** never did. Every position was different. Adding the position as the last key gives the same order as a stable sort by cost ([[LNG-15.05]]). If you swap the fields, the position decides first and the deliveries stay in input order.

### Example 2: what a `map` hands you

You will use the map in [[LNG-17.05]]. One fact about it belongs here: when you walk over a map, each element you get is a **pair**. The pair is `pair<const Key, Value>`: the key is read-only, because changing a key would break the order of the tree.

{{code: LNG-17/snippets.cpp region=map-walk}}

The function adds one to each value of `{"apple": 3, "fig": 5}`, through the reference, and returns the new sum `4 + 6 = 10`. A line such as `p.first = "x";` inside the loop would not compile, since the key is `const`.

Two habits follow. First, when you walk, write `auto&` or `const auto&`, not `auto`. With `auto` alone, each round copies the pair, and for a `string` key that means copying the string. Second, `it->first` and `it->second` are the notation for an iterator. `(*it).first` means the same, and `it.first` is wrong.

### Example 3: the smaller of two cards, and a best card

`min(p, q)` for two pairs returns the smaller card, using the same lexicographic rule. `*max_element(v.begin(), v.end())` gives the largest card of a vector. A contest favourite: to find the position of the largest value with the smallest position among ties, do not store `(value, position)` and take the maximum, because the maximum takes the *largest* position among ties. Store `(value, -position)`. The negative position reverses the tie-break.

When you need more than two fields, use `tuple`, or a `struct` with names ([[LNG-14.03]], [[LNG-14.01]]).

> [!why]
> **Why the lexicographic order is a proper order.** An order that `sort` and the tree containers can trust must be a **strict weak ordering**: irreflexive, transitive, and with a transitive "equivalent" ([[LNG-15.04]]). The pair order is built from two such orders. For `p < q`, the library defines: `p.first < q.first`, or (`p.first` and `q.first` are not less than each other, and `p.second < q.second`). If both fields use a proper order, so does the pair: two pairs are "equivalent" exactly when both fields are, and the rest follows field by field. This is why a pair of `int`s is always safe to put into `sort`, `set` and `map`. A pair of `double`s with `NaN` is not safe, because `NaN` breaks the order of the field.

### What it costs

A `pair<int, int>` takes 8 bytes, the same as a `long long`. A `pair<long long, int>` takes 16 bytes, because of alignment. The comparison needs one or two steps for numbers. For strings, it costs as much as comparing the strings.

Copying a pair copies both fields. For numbers, that is nothing. For a pair with a `string` or a `vector`, copying is expensive, so pass such pairs by `const` reference, and walk with `const auto&`.

Sorting `n` pairs takes `O(n log n)` comparisons. In practice, sorting a `vector<pair<int,int>>` of a million entries takes a fraction of a second.

### Where the picture breaks

On a paper card, the two boxes have headings: "price" and "order number". A pair has only `first` and `second`. After a few lines, nobody remembers which field meant what, and `p.second.first` is a signal that the code needs a `struct`. If a pair is used for more than a few lines, or if the two fields have the same type and are easy to mix up (`pair<int, int>` for `(row, column)` or `(column, row)`), a `struct` with named fields makes the code safer.

Also, a card in a box is only a card. A pair in a `map` is **not** freely changeable: the key is `const`. And in a `priority_queue`, the elements are not accessible either except the top one.

### Common mistakes

> [!watch]
> **The fields in the wrong order.** Symptom: the heap gives the wrong item first. Cause: `(node, cost)` instead of `(cost, node)`. The order of a pair follows `first`. Fix: put the key to sort by in `first`.

> [!watch]
> `auto` **instead of** `auto&` **in a loop that modifies.** Symptom: the change has no effect on the vector. Cause: `for (auto p : v) p.first = 0;` modifies a copy. Fix: `for (auto& p : v)`.

> [!watch]
> **Changing the key of a map entry.** Symptom: a compile error about assignment of a read-only member. Cause: the key is `const`. Fix: erase the old entry and insert a new one, or use another structure.

> [!watch]
> **A pair of** `int` **where the numbers are large.** Symptom: wrong answers on big tests only. Cause: `pair<int, int>` holds `int` fields, and `p.first * p.second` is computed in `int` and overflows. Fix: declare `pair<long long, long long>` from the start.

> [!watch]
> **Taking the maximum of** `(value, position)` **and expecting the first position.** Symptom: the answer is the last of several equal maxima. Cause: for equal `first` fields, the larger `second` wins. Fix: store `(value, -position)`, or write a comparator.

> [!watch]
> **Using a pair of** `double`**s as a key.** Symptom: two points that should be equal are different, or the set contains near-duplicates. Cause: floating-point rounding ([[LNG-15.04]]). Fix: use integers, for example by scaling, or compare with a tolerance outside of the container.

> [!watch] **A tie broken by a field you did not think of.** Symptom: the order of equal values differs from the expected output. Cause: `sort` on pairs `(points, id)` uses the id when the points are equal; after sorting backwards, the larger id comes first. Fix: decide the tie rule. For "most points first, then the smallest id", store `(-points, id)` and sort upwards.


### Check yourself

1. **Q1:** In what order does `sort` put `{2, 5}`, `{1, 9}`, `{2, 1}`?

<details class="answer">
<summary>Show answer</summary>

`{1, 9}`, `{2, 1}`, `{2, 5}`. The first fields decide where they differ, and the second fields break the tie between the two with `2`.

</details>

2. **Q2:** Which pair does a default `priority_queue<pair<int,int>>` return first among `(3, 1)`, `(3, 2)`, `(2, 9)`?

<details class="answer">
<summary>Show answer</summary>

`(3, 2)`. The default heap hands out the largest pair: first fields `3` beat `2`, and among the two `3`s, the second field `2` beats `1`.

</details>

3. **Q3:** Why does `for (auto p : m) p.second = 0;` not clear the values of a map `m`?

<details class="answer">
<summary>Show answer</summary>

`auto p` is a copy of the entry. The change reaches the copy only. `auto& p` would change the map.

</details>

4. **Q4:** What is the type of the elements of a `map<string, int>`?

<details class="answer">
<summary>Show answer</summary>

`pair<const string, int>`. The key is `const`, because the map is sorted by it, and a change would destroy the order.

</details>

5. **Q5:** What is the order of `(7, "b")` and `(7, "a")` in a sorted vector?

<details class="answer">
<summary>Show answer</summary>

`(7, "a")` comes first. The first fields tie, and `"a" < "b"`.

</details>

6. **Q6:** You want the most points first, and for equal points the smallest number first. Which pair do you store so that a plain `sort` does it?

<details class="answer">
<summary>Answer</summary>

`(-points, number)`. The negative sign turns the order of the points round, so many points come first. The second field stays as it is, so smaller numbers come first among equals.

</details>

### Variants and extensions

- `tuple<A, B, C>`. The same idea for three or more fields. `get<0>(t)` reads a field; structured bindings work, too ([[LNG-14.03]]).
- **Nested pairs.** `pair<int, pair<int, int>>` works but reads badly. A `struct` or a `tuple` is clearer.
- `pair` **as a return type.** A function can return two values: `pair<int, int> f()`, and the caller writes `auto [a, b] = f();`.
- `emplace`. `v.emplace_back(a, b)` builds the pair in place. `pq.emplace(a, b)` does the same for a queue.
- **Set of pairs.** `set<pair<int,int>>` is a sorted set of points, and `lower_bound({x, INT_MIN})` finds the first point with `first ≥ x` ([[LNG-17.04]]).
- **Comparators.** To sort by the second field, write `[](auto& a, auto& b) { return a.second < b.second; }` ([[LNG-15.03]]).

### What to practise next

- **Drill 1:** read `n` pairs of numbers `(a, b)`. Print them sorted by `a` descending, and by `b` ascending among ties. Which one trick do you need?
- **Drill 2:** put the pairs `(5, 1)`, `(2, 7)`, `(5, 0)`, `(2, 3)` into a `priority_queue` with `greater<>` and write down the pop order before running it.
- **Drill 3:** change the key-order experiment above to `(node, cost)` and see how the order changes.

### Quick recap

- A `pair` holds two values and compares them lexicographically: `first`, then `second`.
- The containers use pairs everywhere: vector entries, map entries, heap items.
- Put the sort key in `first`. The default heap gives the largest pair, `greater<>` the smallest.
- Loop with `auto&` to modify, and `const auto&` to avoid copies.
- A map keeps its keys const. Ordinary finite floating-point values can be keys, but exclude NaNs when using the default order. A NaN compares less than neither 1 nor 2, and neither number compares less than it. That would make it equivalent to both 1 and 2 even though those numbers are distinct.
- If the fields need names, use a `struct`.
