---
id: REF-01.008
title: "Containers: costs, and which iterators survive"
level: L3
book: TOUR
---

Which operation costs how much, and which pointers and iterators may still be used after a change. Lessons: [[LNG-17.09]] and [[LNG-17.07]].

### Costs

| Container | Access | Insert | Delete | Search | Order |
|---|---|---|---|---|---|
| `vector` | `O(1)` | at the end `O(1)` amortised, else `O(n)` | at the end `O(1)`, else `O(n)` | `O(n)`; sorted `O(log n)` | as inserted |
| `deque` | `O(1)` | both ends `O(1)` | both ends `O(1)` | `O(n)` | as inserted |
| `list` | `O(n)` | `O(1)` at an iterator | `O(1)` | `O(n)` | as inserted |
| `string` | `O(1)` | like `vector` | like `vector` | `find`: up to `O(n·m)` | |
| `set`, `map` | | `O(log n)` | `O(log n)` | `O(log n)` | sorted |
| `multiset` | | `O(log n)` | by iterator `O(1)` amortised | `O(log n)`; `count` plus number of hits | sorted |
| `unordered_set`, `unordered_map` | | `O(1)` on average, `O(n)` worst | the same | the same | none |
| `priority_queue` | top `O(1)` | `O(log n)` | top `O(log n)` | no | |
| `bitset<N>` | `O(1)` | | | `count` in `O(N/64)` | |

### What stays valid?

| Container | After inserting | After deleting |
|---|---|---|
| `vector`, `string` | all invalid if the capacity grows; otherwise those from the position on | those from the position on |
| `deque` | iterators all invalid; references survive at the ends | at the ends, only the deleted one; in the middle, all |
| `list`, `set`, `map`, `multi…` | everything stays valid | only the deleted one is invalid |
| `unordered_…` | iterators invalid if the table grows; pointers and references stay valid | only the deleted one is invalid |

### Worked example: deleting while walking

Delete all even numbers from the set {1, 2, 4, 5}.

`for (auto it = s.begin(); it != s.end(); ) { if (*it % 2 == 0) it = s.erase(it); else ++it; }`

At 2: `erase` returns the iterator to 4. At 4: the one to 5. The result is {1, 5} ✓. With `s.erase(it); ++it;`, the program would continue from a deleted node: undefined behaviour.

For a `vector`, the same loop is correct, but costs `O(n²)`, since everything behind moves up each time. There: `erase_if(v, [](int x) { return x % 2 == 0; });` (C++20), in one pass.

### Often used, often forgotten

- `lower_bound(s.begin(), s.end(), x)` on a `set` costs `O(n)` steps. `s.lower_bound(x)` costs `O(log n)`.
- `s.erase(x)` on a `multiset` deletes **all** copies. One copy: `s.erase(s.find(x))`.
- `m[key]` creates the entry if it is missing. Only looking: `m.count(key)` or `m.find(key)`.
- `v.clear()` keeps the memory. Giving it back: `vector<int>().swap(v)`.
- `v.reserve(n)` prevents moving while growing, so references also stay valid.
- `unordered_map` with known hashing can be attacked: use an own hash ([[LNG-18.06]]).

> [!pause] Quick check
> `int& first = v[0]; v.push_back(7); cout << first;` What can go wrong?
>
> <details class="answer">
> <summary>Answer</summary>
>
> If the capacity was full, `push_back` has moved everything to a new place. `first` still points to the old one: undefined behaviour.
>
> </details>
