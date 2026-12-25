# Bit Manipulation
icon: bits
tier: 2
order: 12
needs:
line: Read a number as a row of switches and work with all of them at once.
---
An integer is a row of 32 or 64 switches, each on or off. AND, OR, XOR and shifts work on all switches in a single instruction. So a question about them costs the same small amount of time for each number.

| Trick | In code | What it does |
| --- | --- | --- |
| XOR cancels | `a ^ a == 0`, `a ^ 0 == a` | pairs disappear, a single one remains |
| Lowest 1 bit | `n & (n - 1)` | removes it, so a loop runs once per 1 bit |
| Number as a set | `n & (1 << k)`, `n | (1 << k)` | asks for member `k`, or adds it |

The most common trap is the sign. The top bit of an ordinary integer means "negative". In Java and JavaScript, shifting such a number to the right with `>>` never reaches 0, and you need `>>>`. JavaScript also cuts numbers to 32 bits for these operations. In C++ choose an unsigned or a 64-bit type when the top bits matter.

Two facts about powers of two help again and again. The binary form of a number is the shortest way to write it as a sum of **different** powers of two. And every power of two can be split into two of the next smaller one.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Look at all 32 places | 32 steps per number | $O(1)$ |
| Remove the lowest 1 until 0 is left | one step per 1 bit | $O(1)$ |
| Reuse the result of `n >> 1` | $O(1)$ per number | $O(n)$ |

Think of XOR when equal values should cancel. Think of masks when a rule is about which bits are set, or when powers of two appear.

First you cancel pairs and count bits. Then you work with sums of powers of two, reuse earlier results and bring a number down to 0. At the end you compare bits with an upper limit.

=== single-number | bronze | core
You get a list of integers in which every value appears exactly twice, except for one that appears only once. Return this one. Use $O(n)$ time and only a constant amount of extra memory.
@sig int loner(vector<int>& nums)
@ex nums = [7,3,7] => 3
@ex nums = [-5] => -5
@lim
- 1 to 30,000 values between -30,000 and 30,000
@lesson
## Idea

Combine all numbers with XOR. Equal numbers cancel each other, and what remains is the single one.

```cpp
int loner(vector<int>& nums) {
    int rest = 0;
    for (int v : nums) rest ^= v;
    return rest;
}
```

One pass and one number of memory.

## Why it works

Three rules are enough:

- `x ^ x` is 0: a number cancels itself.
- `x ^ 0` is `x`: 0 changes nothing.
- The order does not matter. So you may imagine the pairs standing next to each other.

You can also look at a single bit. In the result it is 1 if an odd number of the values had it. The pairs always bring an even number, so only the single value decides. Negative numbers follow the same rule, since their sign is just another bit.

## Other ways

A hash set also finds the answer, but it needs memory. Sorting needs $O(n \log n)$ time.

## Try next

Now **two** values appear once. XOR gives you the XOR of these two. Take any 1 bit of it: the two differ there. How do you use that to split the list into two groups?

=== count-one-bits | bronze | core
You get a positive integer. Return how many 1s its binary form contains.
@sig int onesIn(int n)
@ex n = 13 => 3 :: 13 is 1101.
@ex n = 64 => 1 :: 64 is 1000000.
@ex n = 26 => 3 :: 26 is 11010.
@lim
- `n` is between 1 and 2,147,483,647
@lesson
## Idea

`n & (n - 1)` removes the lowest 1 and leaves everything else as it is. Count how often you can do that until 0 is left.

```cpp
int onesIn(int n) {
    int count = 0;
    for (; n; n &= n - 1) count++;
    return count;
}
```

One round per 1 bit, so 31 rounds at most.

## Why the lowest 1 disappears

Subtracting 1 turns the lowest 1 into 0 and all 0s below it into 1s. Above it nothing changes. For example:

```text
  10100     n
  10011     n - 1
  -----
  10000     both together with AND
```

AND keeps only what both have in common, and that is the part above the lowest 1.

## Worth remembering

| Expression | Result |
| --- | --- |
| `n & (n - 1)` | the lowest 1 is removed |
| `n & -n` | only the lowest 1 is left |
| `(n >> k) & 1` | the bit at place `k` |

## Good to know

C++ has `__builtin_popcount(n)` and, since C++20, `std::popcount`. Know the trick anyway. It appears in other tasks where you want to visit each 1 bit.

## Try next

With one of these expressions you can test in one line whether a number is a power of two. Which one, and what about 0?

=== fewest-powers-of-two-summing-to-target | bronze
You get a list `nums` that contains only powers of two, and a number `target`. Choose elements whose sum is exactly `target`, each at most once. Return the smallest number of elements that can do it, or -1 if it is impossible.
@sig int fewestPowers(vector<int>& nums, int target)
@ex nums = [1,1,4,2,8], target = 7 => 3 :: 4 + 2 + 1.
@ex nums = [1,1,1,1], target = 3 => 3
@ex nums = [4,16], target = 6 => -1
@lim
- 1 to 100,000 elements between 1 and $2^{30}$
- `target` is between 1 and 1,000,000,000
@lesson
## Idea

Count how often each power appears. Then go from the largest to the smallest and take as many as fit.

```cpp
int fewestPowers(vector<int>& nums, int target) {
    vector<int> have(31, 0);
    for (int v : nums) have[__builtin_ctz(v)]++;   // number of zeros at the end: the exponent
    int used = 0;
    for (int p = 30; p >= 0; p--) {
        int take = min(have[p], target >> p);
        target -= take << p;
        used += take;
    }
    return target == 0 ? used : -1;
}
```

Counting costs $O(n)$, the rest is 31 steps.

## Why the largest first is right here

With arbitrary coins this can fail. With the coins 1, 3 and 4 and the sum 6 it takes 4 + 1 + 1, but 3 + 3 is better. With powers of two each one is a multiple of all smaller ones.

Suppose you could take a power `P` but fill the space with smaller ones. Then some of these smaller ones add up to **exactly** `P`: put them together from large to small, and the sum can never jump over `P`. Replace them by the one `P`, and you need fewer elements. So leaving `P` out never helps.

## Good to know

`__builtin_ctz` counts the zeros at the end of the binary form. For a power of two that is its exponent.

## Try next

Suppose you may also split an element into two halves, and each split costs 1. How do you find the cheapest one to split?

=== count-bits-up-to-n | bronze
You get a number `n`. Return a list with `n + 1` entries. Entry `i` says how many 1s the binary form of `i` has. Use $O(n)$ time and no built-in function for counting bits.
@sig vector<int> onesTable(int n)
@ex n = 3 => [0,1,1,2]
@ex n = 0 => [0]
@ex n = 8 => [0,1,1,2,1,2,2,3,1]
@lim
- `n` is between 0 and 100,000
@lesson
## Idea

Cut off the last bit of `i`, and you get `i >> 1`. This number is smaller, so its answer is already in the table. Only the bit you cut off is missing.

$$\text{ones}(i) = \text{ones}(i / 2) + (i \bmod 2)$$

```cpp
vector<int> onesTable(int n) {
    vector<int> ones(n + 1, 0);
    for (int i = 1; i <= n; i++) ones[i] = ones[i >> 1] + (i & 1);
    return ones;
}
```

One step per number: $O(n)$. Counting each number anew would take $O(n \log n)$.

## Other ways to the same table

| Rule | How to read it |
| --- | --- |
| `ones[i >> 1] + (i & 1)` | without the last bit |
| `ones[i & (i - 1)] + 1` | without the lowest 1 |

Both go back to a smaller number. That is all a table like this needs: a rule that uses only finished entries. This is dynamic programming in its simplest form.

## A pattern in the result

From 0 to 3 the entries are `0 1 1 2`. From 4 to 7 they are `1 2 2 3`, the same with 1 added. For each new leading bit the table so far repeats, raised by 1.

## Try next

You need the numbers of 1s only for a few large values. Is the table still a good idea?

=== min-power-of-two-steps-to-zero | silver
You get a positive integer. In one step you may add or subtract any power of two. Return the smallest number of steps to reach exactly 0.
@sig int stepsToZero(long long n)
@ex n = 6 => 2 :: 6 - 2 = 4, 4 - 4 = 0.
@ex n = 7 => 2 :: 7 + 1 = 8, 8 - 8 = 0.
@ex n = 27 => 3 :: 27 + 1 = 28, 28 + 4 = 32, 32 - 32 = 0.
@lim
- `n` is between 1 and $2^{53} - 1$
@lesson
## Idea

Look at the binary form from the right. Zeros at the end cost nothing. A single 1 costs one subtraction. But a whole block of 1s is cheaper with an addition: `0111 + 1 = 1000` turns three 1s into one. The last two bits tell you which case you have.

```cpp
int stepsToZero(long long n) {
    int steps = 0;
    while (n) {
        if (n & 1) {
            steps++;
            n += (n & 3) == 3 ? 1 : -1;            // ends in 11: add, ends in 01: subtract
        }
        n >>= 1;
    }
    return steps;
}
```

At most one step per bit: $O(\log n)$.

## Why two bits are enough

- **`...01`**: subtracting removes this 1 and touches nothing else. Adding would make a new 1 beside it and win nothing.
- **`...11`**: subtracting removes only one of the 1s. Adding removes both, and the carry moves up. If it lands on a 0, it becomes a single 1 that costs one step later. If more 1s follow, it removes them too. So adding is never worse.

For exactly two 1s, as in 3, both ways cost 2.

After the step the last bit is 0, so you can cut it off. The powers of two then simply count from the next place.

## Mistakes to avoid

`n` needs more than 32 bits. Use a 64-bit type for all calculations.

## Try next

Trace `110111`. How often does the carry help, and what is the total?

=== max-score-within-or-limit | gold
You get two lists of the same length, `nums` and `scores`, and a number `limit`. Choose any positions, or none. The OR of the chosen values from `nums` must be at most `limit`. With no choice the OR is 0. Return the largest sum of the scores at the chosen positions.
@sig int bestUnderOr(vector<int>& nums, vector<int>& scores, int limit)
@ex nums = [1,2,4], scores = [3,4,6], limit = 5 => 9 :: 1 OR 4 is 5.
@ex nums = [1,2,4], scores = [3,4,6], limit = 4 => 7 :: 1 OR 2 is 3. That beats the 4 alone.
@ex nums = [8], scores = [5], limit = 7 => 0
@lim
- 1 to 100,000 positions
- `nums` and `limit` are between 0 and $2^{30} - 1$
- Scores are between 1 and 10,000
@lesson
## Idea

Turn the question around. Suppose the OR may use only the bits of a certain mask `m`. Then you can judge every value alone: it fits if it has no bit outside `m`. And since all scores are positive, you take every value that fits.

Which masks are worth trying? The OR must not exceed `limit`. Either it uses only bits of `limit` itself. Or, at some place, `limit` has a 1 and the OR has a 0. From there on downwards the OR may use **all** bits. That gives at most 31 masks.

```cpp
int bestUnderOr(vector<int>& nums, vector<int>& scores, int limit) {
    vector<int> masks{limit};
    for (int b = 0; b < 30; b++)
        if (limit >> b & 1) masks.push_back(((limit >> (b + 1)) << (b + 1)) | ((1 << b) - 1));
    long long best = 0;
    for (int m : masks) {
        long long sum = 0;
        for (size_t i = 0; i < nums.size(); i++)
            if ((nums[i] & ~m) == 0) sum += scores[i];
        best = max(best, sum);
    }
    return best;
}
```

Time $O(30 n)$.

## An example for the masks

Take `limit = 101100`.

| Mask | How it is made |
| --- | --- |
| `101100` | the limit itself |
| `101011` | the lowest 1 becomes 0, everything below is free |
| `100111` | the same with the next 1 |
| `011111` | the same with the top 1 |

Every number up to `limit` has only bits that lie in one of these masks. And each mask is itself at most `limit`. So nothing is forgotten and nothing forbidden is allowed.

## Why you cannot choose value by value

Two values can be small enough alone and too large together, like 4 and 3 with the limit 5. So the order in which you choose would matter. With a fixed mask this dependence disappears.

## Looking back at this topic

| Problem | Trick |
| --- | --- |
| [[single-number]] | pairs cancel |
| [[count-one-bits]] | remove the lowest 1 |
| [[fewest-powers-of-two-summing-to-target]] | each power is a multiple of the smaller ones |
| [[count-bits-up-to-n]] | reuse a smaller number |
| [[min-power-of-two-steps-to-zero]] | a block of 1s disappears with a carry |
| this one | fix the mask, then judge each value alone |

## Try next

The same idea of equal leading bits works for XOR: [[maximum-xor-under-limit]].
