---
id: LNG-15.02
title: "Reverse order"
level: L1
hard: false
prereqs: [LNG-15.01]
cues: ["reverse order", "decreasing order", "greater<>", "rbegin", "rend", "reverse", "descending", "largest first", "top k", "non-increasing", "negate keys"]
---

### The largest first

A quiz has `n` players with scores. The prizes go to the three best. You want the scores with the **highest first**. Sorting gives you the lowest first. What now?

You could read the list from the back. You could turn it round afterwards. Or you could tell `sort` to put the larger value first in the first place. All three work, and each has a place. The point of this section is to know all three, to choose between them without thinking, and to avoid the one trap that belongs to this subject: reversing *part* of a rule when you meant all of it.

> [!picture]
> **Everyday picture: children lined up by height.** A teacher lines up a class from the shortest to the tallest. Now the photographer wants the tallest at the left. The teacher has three options. She can re-do the line with the new instruction "tall children first". She can tell the children to turn round and read the line from the other end. Or she can keep the first line and ask everyone to walk to the mirror position.
>
> | In the classroom | In C++ |
> |---|---|
> | "Tall children first" | `sort(v.begin(), v.end(), greater<>())` |
> | Read the line from the other end | `sort(v.rbegin(), v.rend())` |
> | Line up, then turn the whole line round | `sort(...); reverse(...)` |
> | The new instruction applies to every pair | the comparison rule is changed |
> | Two children of the same height | equal elements: their order is not specified |
> | Height as a number | the key that is compared |

![Three ways to get 4, 3, 1 from the values 4, 1, 3](img/reverse.svg)

### The idea in plain words

Decreasing order means: for every two neighbours, the left one is **at least as large** as the right one. In a list of `{4, 3, 3, 1}` that holds. Notice the word "at least": two equal values may stand next to each other, so the precise name is **non-increasing**. In plain talk, "decreasing" is fine.

`sort` accepts a third argument, a rule that tells it which of two values should come first. The library contains a ready-made rule for "bigger first". It is called `greater<>()`. With it, `sort` produces the decreasing order directly.

### The precise version

Here are the four forms next to each other:

{{code: LNG-15/snippets.cpp region=reverse-forms}}

1. `sort(a.begin(), a.end(), greater<>())`. The third argument is a function-like object. When `sort` asks "should `x` go before `y`?", `greater<>` answers `x > y`. The empty angle brackets let the compiler choose the type from the data. You need the header `<functional>`, which `bits/stdc++.h` includes.
2. `sort(b.rbegin(), b.rend())`. Here `rbegin()` and `rend()` are **reverse iterators**. They walk the container from the back to the front. Sorting "increasing" along that walk produces a decreasing order in the container itself.
3. `sort(c.begin(), c.end()); reverse(c.begin(), c.end());`. Two calls: first sort, then turn the range round. `reverse` takes the same two iterators as `sort`.
4. `ranges::sort(d, greater<>())`, the C++20 form with no iterators. It matches the first form.

All four give `{4, 3, 1}`. Which one should you use?

| Situation | Choice |
|---|---|
| Plain numbers or strings | `greater<>()`. It says what you mean. |
| You already have the increasing order for another purpose | `reverse` |
| You like short code and the data is plain | `rbegin()`, `rend()` |
| You need the order by a key inside a struct | a comparator ([[LNG-15.03]]) |

The reason to prefer the first form is that it states the intention. Somebody reading `greater<>()` knows at once what the order is. The reverse-iterator form makes a reader stop and think.

### Example 1: the sum of the `k` largest

The quiz problem: the sum of the `k` best scores.

{{code: LNG-15/snippets.cpp region=top-sum}}

The vector is taken by value, so the caller keeps their order. After the sort, the `k` largest stand at the front. The call `accumulate(first, last, 0LL)` adds the numbers in the range. The `0LL` is the starting value, and it matters: it makes the sum a `long long`. With a plain `0` the sum would be computed in `int`, and large scores would overflow.

For `a = {2, 9, 4, 7}` and `k = 2`, the sorted list is `{9, 7, 4, 2}`. The first two are `9` and `7`, and their sum is `16`. For `k = 0` the range is empty, and the answer is `0`.

Compare this with the version in [[LNG-15.01]], which sorted increasingly and added the last `k`. Both are right. The decreasing version is easier to read, because "the first `k`" is simpler than "the last `k`".

### Example 2: a card game for two

Two players, Alice and Bob, take turns. Cards lie face up on the table, each with a number. On each turn a player takes one card. Alice goes first. Each player wants the largest possible sum. What is the difference between Alice's sum and Bob's sum when both play as well as they can?

The best play is the **greedy** one: always take the largest card that is left. Then the order of play is the decreasing order of the numbers. Alice takes the first, Bob the second, Alice the third, and so on. So:

```text
sort(a.begin(), a.end(), greater<>());
long long diff = 0;
for (int i = 0; i < n; ++i) diff += (i % 2 == 0) ? a[i] : -a[i];
```

For the cards `3 1 4 1 5`, the decreasing order is `5 4 3 1 1`. Alice takes `5, 3, 1`, which is `9`. Bob takes `4, 1`, which is `5`. The difference is `4`. The loop computes `5 − 4 + 3 − 1 + 1 = 4`.

Why is the greedy play best? A short argument follows in the next block.

> [!why]
> **What if the other player changes their reply?** Say you have a plan that starts by taking `y`, with a larger card `x` still on the table. Take `x` instead. Imagine a second table where you took `y` as planned. The only difference is that the real table has `y` where the imagined one has `x`.
>
> Follow the old plan on the imagined table. Whenever either player picks the remaining `y` in the real game, record it as `x` in the imagined game, and vice versa. Every reply the opponent makes still corresponds to a legal reply there. Once that card is taken, the two tables match again.
>
> If you take both cards, your total is unchanged. If your opponent takes the other card, you get `x` instead of `y` and gain `x − y`. Either way you can guarantee at least what the old plan guaranteed. The same argument applies on the next turn, whoever is playing.

The argument is called an **exchange argument**. It appears again and again in greedy problems. The steps are: assume an optimal play that does something else, swap two choices, show that nothing gets worse. You will use it in the greedy topics later in the Ladder.

### The trap: reversing only part of a rule

With plain numbers, `greater<>()` is all you need. Problems begin when each element has several keys.

Suppose you have pairs `(score, name)` and want the highest score first, and for equal scores the names in alphabetical order. The tempting line is `sort(v.begin(), v.end(), greater<>())`. It reverses **both** keys. The scores come out decreasing, as wanted, but the names also come out from Z to A.

There are three standard remedies:

1. **Negate the numeric key.** Store `(−score, name)` and sort increasing. This works for numbers.
2. **Write a comparator** that says exactly which key runs in which direction ([[LNG-15.03]]). This works for everything, including strings.
3. **Sort twice with a stable sort.** First by the secondary key, then by the main key ([[LNG-15.05]]).

The negation trick has a limit. For `int`, the value `−2147483648` has no positive partner, so `−x` overflows for it. Statements with values near that limit are rare, but they exist. If a key is a `long long` or a `double`, negation is safe in practice.

### Ties and reversing

When you sort **pairs** `(value, position)` and then call `reverse`, the positions of equal values are reversed as well. The pairs `(10, 1)` and `(10, 3)` come out as `(10, 3)` before `(10, 1)`. With `greater<>()` on the pairs, the same thing happens, because the second element is reversed too.

If the statement wants "decreasing value, and among equal values the smaller position first", you need to treat the two keys separately. Use `(−value, position)` sorted increasingly. A sort on `(value, position)` with `greater<>()` gives larger positions first among equals, which is the opposite of what the statement says.

### What it costs

All forms have the same cost: `O(n log n)` for the sort. `reverse` adds `O(n)`, which is nothing next to it. A comparator object like `greater<>` is inlined by the compiler, so it is as fast as the built-in `<`.

The only cost to watch is human: three forms for the same job make a program harder to read when they are mixed. Pick one for the whole file.

### Where the picture breaks

A teacher can see at once which child is the tallest. `sort` cannot. It only learns about the data through the rule, one pair at a time. If you give it a rule that is only half right, it does not complain. It sorts according to the rule, and the answer is wrong.

Also, in a classroom two children of the same height are a minor matter. For `sort`, they are **equivalent**, and their order is not defined. If the order of ties matters, you must say so with the rule, or use `stable_sort`.

### Common mistakes

> [!watch]
> **Forgetting the brackets after** `greater<>`. Symptom: "no matching function for call to `sort`" with a long text. Cause: `greater<>` without `()` names the type, not an object. Fix: `greater<>()`.

> [!watch]
> **Reverse before sort.** Symptom: the vector is in increasing order after both calls. Cause: `reverse` ran first and `sort` then sorted the reversed data. Fix: sort first, reverse second.

> [!watch]
> **A starting value of** `0` **for a big sum.** Symptom: wrong sums that are sometimes negative. Cause: `accumulate(..., 0)` adds in `int`. Fix: `accumulate(..., 0LL)`.

> [!watch]
> **Reversing every key of a pair.** Symptom: scores come out right, but ties come out in the wrong order. Cause: `greater<>()` flips both parts of the pair. Fix: negate the numeric key and sort increasing, or write a comparator.

> [!watch]
> **A wrong range for the top** `k`. Symptom: an off-by-one sum, or a crash for `k = n`. Cause: `a.begin() + k + 1` or similar. Fix: after sorting decreasingly, the top `k` are exactly `[begin, begin + k)`.

> [!watch]
> **Negating the minimum signed value.** On this platform, `-INT_MIN` overflows a 32-bit signed integer. Assigning the result to a wider key comes too late. For an `int` score, write `-static_cast<long long>(score)`, or compare scores directly with `>`.

> [!watch] **Sorting text numbers backwards.** Symptom: with `greater<>()` the strings `"9"`, `"80"`, `"100"` stay in this order. Cause: strings are compared from the left, so `"9"` is the largest. Fix: convert them to numbers, or compare the length first and then the text.


### Check yourself

1. **Q1:** What is the decreasing order of `{5, 2, 5, 1}`?

<details class="answer">
<summary>Show answer</summary>

`{5, 5, 2, 1}`. The two fives stand side by side, and "decreasing" here means non-increasing.

</details>

2. **Q2:** Which of these three lines does *not* give a decreasing order? `sort(a.begin(), a.end(), greater<>());` `sort(a.rbegin(), a.rend());` `reverse(a.begin(), a.end()); sort(a.begin(), a.end());`

<details class="answer">
<summary>Show answer</summary>

The third. It reverses the list and then sorts increasingly, so the result is increasing. The first two are right.

</details>

3. **Q3:** For the cards `8 3 5`, what is Alice's sum minus Bob's sum with the greedy play?

<details class="answer">
<summary>Show answer</summary>

The decreasing order is `8 5 3`. Alice takes `8` and `3`, which is `11`. Bob takes `5`. The difference is `6`.

</details>

4. **Q4:** You need "most points first, and for equal points the smaller name first". Which key do you sort increasing?

<details class="answer">
<summary>Show answer</summary>

Sort by `(−points, name)` in ascending order if the negation fits. For 32-bit scores use `-static_cast<long long>(points)` to handle the minimum value. Scores 9 and 7 become −9 and −7, so 9 comes first. Equal scores leave the names in ascending order.

</details>

5. **Q5:** Why can `greater<>()` not be used for `set<int>` to get a decreasing set in the same way as for a vector?

<details class="answer">
<summary>Show answer</summary>

It can, but the syntax is different: the order is part of the type, `set<int, greater<int>>`. A vector has the order passed to `sort`, a set has it fixed when it is created.

</details>

6. **Q6:** `v = {3, 8, 5}`. What do you get from `sort(v.rbegin(), v.rend());`, and why?

<details class="answer">
<summary>Answer</summary>

`{8, 5, 3}`. The sort puts the smallest value first, but "first" for the reverse iterators is the last place of the vector.

</details>

### Variants and extensions

- `priority_queue`. It hands out the largest element by default. To get the smallest first, use `priority_queue<int, vector<int>, greater<int>>`. The same `greater` appears there ([[LNG-17]]).
- `sort` **on strings.** `sort(words.begin(), words.end(), greater<>())` puts words in reverse alphabetical order. For length first, use a comparator.
- `is_sorted` **with an order.** `is_sorted(v.begin(), v.end(), greater<>())` checks for decreasing order.
- **Largest in** `O(n)`. If you need only the largest or smallest value, `max_element` is linear. Sort only when you need several ranks.

### What to practise next

- **Drill 1:** read `n` numbers and print the second largest *different* value, or `NONE`. Try with and without `unique` ([[LNG-15.06]]).
- **Drill 2:** solve the card game for `n = 10^5` cards and print who wins, or `DRAW`.
- **Drill 3:** read `n` players with `(name, score)` and print them with the highest score first. Check your output with equal scores.

### Quick recap

- Decreasing order: `sort(v.begin(), v.end(), greater<>())`.
- Two alternatives: sort the reverse iterators `rbegin(), rend()`, or sort and then `reverse`.
- With several keys, `greater<>()` flips all of them. Negate one numeric key, or write a comparator.
- `accumulate(first, last, 0LL)` adds in `long long`.
- Always taking the largest card is optimal in the card game. The proof swaps two choices and shows that nothing gets worse.
