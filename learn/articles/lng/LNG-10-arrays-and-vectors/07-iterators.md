---
id: LNG-10.07
title: A first look at iterators: begin, end, insert and erase
level: L1
hard: false
prereqs: [LNG-10.02]
cues: ["v.begin(), v.end()", "insert in the middle of a vector", "erase an element", "sort(v.begin(), v.end())", "remove duplicates", "rbegin"]
---
> [!story]
> You keep a playlist as a `vector<int>` of song numbers. Adding a song at the end is `push_back`. But now you want to put a song in third place, remove the song in second place, play the list backwards, and tidy it up by sorting it and dropping repeats. None of these is "at the end", and the vector's operations for them do not take an index. They take an **iterator**.

### The picture: a finger on the playlist

> [!picture] A finger resting on a printed playlist
> Print the playlist on paper and put your finger on a song. You can read the song under your finger, slide your finger down one line, or jump it a few lines at once. To say "add a song here", you put your finger on a line and the new song is written just above it. One special place matters: the empty line right after the last song. Your finger can rest there, but there is no song to read.
>
> | On the paper | In C++ |
> |---|---|
> | Your finger on a song | An iterator `it` |
> | Reading the song under your finger | `*it` |
> | Sliding down one line, or jumping k lines | `++it`, or `it + k` |
> | The first song | `v.begin()` |
> | The empty line after the last song | `v.end()`: a position, not a song |
> | "From the first song up to my finger, not including it" | The half-open range [`v.begin()`, `it`) |
> | Writing a new song just above your finger | `v.insert(it, x)` |
> | Crossing out the song under your finger | `v.erase(it)` |
>
> **Where the picture breaks:** after you add or cross out a song, every later line shifts, but your finger on paper stays on the same spot of the page. In a vector, an iterator kept from before an `insert` or `erase` may no longer point where you think, or anywhere valid. Get a fresh iterator after every change.

### The idea in plain words

An iterator marks a position inside a container, the way an index does for a vector. `begin()` marks the first element and `end()` marks the place just after the last one. Library functions describe a block of elements by two positions, "from here up to, but not including, there". The vector's `insert` and `erase` use a position to know where to act.

### Positions and ranges

- `v.begin() + k` is the position of element k. So `*(v.begin() + k)` is the same element as `v[k]`. PAPS shows the type in full, `vector<string>::iterator`, and notes that people write `auto` instead because the name is long [[book:PAPS:65|(p. 53 printed)]].
- A **range** is a pair of positions [first, last): it includes first and stops just before last. GCP points out the asymmetry: `begin()` points at an element while `end()` points outside the data [[book:GCP:73|(p. 59 printed)]].
- The whole vector is the range [`v.begin()`, `v.end()`). It holds `v.end() − v.begin()` elements, which equals `v.size()`.
- Half-open ranges have two pleasant properties. The number of elements is a plain subtraction, last − first. And an empty range is first = last, with no special case.

This explains the shape of the most common library calls:

```text
sort(v.begin(), v.end());          sort the whole vector
reverse(v.begin(), v.end());       reverse it
sort(v.begin(), v.begin() + 3);    sort only the first 3 elements
```

**Reverse iterators.** `v.rbegin()` marks the last element and `v.rend()` the place just before the first. Moving a reverse iterator forward with `++` walks towards the front of the vector, so a loop from `rbegin()` to `rend()` visits the elements backwards.

### A small example by hand

Start with an empty playlist and run these commands (positions are counted from 0):

| Command | Playlist afterwards | What happened |
|---|---|---|
| insert 0 5 | 5 | 5 goes before position 0 of an empty list, which is the end |
| insert 1 8 | 5 8 | position 1 is `end()` here, so 8 goes last |
| insert 1 2 | 5 2 8 | 2 goes before the 8, which was at position 1 |
| insert 0 8 | 8 5 2 8 | 8 goes in front |
| erase 2 | 8 5 8 | the 2 at position 2 is removed, and the last 8 shifts left |
| dedup | 5 8 | sorted to 5 8 8, then the extra 8 removed |
| back | (prints 8 5) | reverse iterators walk from the last song to the first |

The teaching program below, given exactly these commands with "show" after some of them, prints `8 5 2 8`, then `8 5 8`, then `5 8`, then `8 5`.

![begin points at the first element and end at the empty place behind the last](img/begin-end.svg)

### The code

The loop that prints the playlist walks a position from `begin()` until it reaches `end()`:

{{code: LNG-10/iter.teach.cpp region=loop}}

- `auto it = songs.begin()` starts at the first song.
- `it != songs.end()` keeps going until the position is the place after the last song. Notice it is `!=`, not `<`: some containers' iterators cannot be compared with `<`.
- `*it` reads the song at the position.

The editing commands each take a position:

{{code: LNG-10/iter.teach.cpp region=edit}}

- `songs.insert(songs.begin() + p, x)` puts x before position p. With p equal to the size, the position is `end()`, so x goes last, exactly like `push_back`.
- `songs.erase(songs.begin() + p)` removes the song at position p, and every later song moves one place left.
- The tidy-up is a famous three-step idiom: `sort` brings equal songs together, `unique` moves one copy of each to the front and returns the position where the leftovers begin, and `erase(firstExtra, songs.end())` removes the leftover range. GCP uses the same idiom [[book:GCP:74|(p. 60 printed)]].

The program was checked against a version that shifts elements by hand with index loops, on 1,000 random command lists and 3 hand-made ones.

### What it costs

- Moving or reading through an iterator: O(1), like an index.
- `insert` and `erase` in the middle: O(n), because every later element must shift by one place. Near the end they are cheap. At the front of a long vector they are the slowest case. Inserting at the front 10^5 times into a growing vector costs about 5·10^9 element moves.
- `sort`: O(n log n). The sorting articles explain why.

If a problem needs many inserts and erases in the middle, a vector is the wrong tool. Other containers, from the STL toolbox article (LNG-17) onwards, handle that.

### Mistakes to avoid

> [!watch] Reading *v.end()
> `v.end()` is the place after the last element, not an element. `*v.end()` reads past the end. The checking build stops it. For the last element, use `v.back()` or `*(v.end() - 1)`, and only when the vector is not empty.

> [!watch] Erasing inside a loop and keeping the old iterator
> After `v.erase(it)`, the iterator `it` no longer points at a valid element. A loop that erases and then does `++it` breaks. Use the iterator that `erase` returns, `it = v.erase(it);`, and do not `++` in that round.

> [!watch] Forgetting the erase in the dedup idiom
> Try `auto stop = unique(v.begin(), v.end());` on `{1, 1, 2}`. The range `[v.begin(), stop)` now contains `{1, 2}`. The size is still 3, and you cannot rely on the last value. Use `v.erase(stop, v.end());` to shrink the vector. On `{1, 2, 1}` the same call keeps all three elements because the equal values are separated.

### Check yourself

**1. Predict the output.**
`vector<int> v = {3, 1, 2}; v.insert(v.begin() + 1, 9); v.erase(v.begin()); for (int x : v) cout << x << ' ';`

<details class="answer">
<summary>Answer</summary>

`9 1 2`. The insert gives {3, 9, 1, 2}: 9 goes before position 1, where the 1 was. The erase removes position 0, the 3.

</details>

**2. What changes if …**
you call `sort(v.begin() + 1, v.end() - 1)` on v = {9, 4, 7, 1, 0}?

<details class="answer">
<summary>Answer</summary>

Only the elements at positions 1 to 3 are sorted, because the range stops just before `v.end() - 1`, which is position 4. The positions 1 to 3 hold 4, 7, 1, which become 1, 4, 7. The result is {9, 1, 4, 7, 0}: the first and last elements are untouched.

</details>

**3. True or false, with a reason.**
`v.end() - v.begin()` always equals `v.size()`.

<details class="answer">
<summary>Answer</summary>

True. The range [begin, end) holds every element, and the number of elements in a half-open range is last − first. For an empty vector both are the same position, and the difference is 0.

</details>

### Where this goes next

Iterators work the same way for every standard container, including ones whose elements are not side by side, such as `set` and `map`. The STL toolbox article (LNG-17) covers them, together with the rest of the algorithms. Searching a sorted range with `lower_bound` and `upper_bound` is in [[SRC-03]].
