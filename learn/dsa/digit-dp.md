# Digit DP
icon: digits
tier: 4
order: 3
needs: linear-dp, bit-manipulation
line: Count the numbers with a property up to a huge limit by building them digit by digit.
---
How many numbers up to $10^{15}$ have a certain property? You cannot go through all of them. But if the property can be read off the digits, you can build the numbers digit by digit, from the highest to the lowest, and count whole bundles of them at once.

Three things decide what may follow:

| Part of the state | The question behind it |
| --- | --- |
| Position | How many digits are still missing? |
| Tight or free | Have the digits so far been **equal** to those of the limit? |
| Memory for the property | What of the digits so far still matters? |

The second line is the heart of it. As long as your digits equal those of the limit, the next one may not be larger than the digit of the limit. As soon as you have chosen a smaller digit once, you are **free**: all the rest is allowed. Then only the position and the memory count, and countless numbers share the same state.

Two more tricks belong to it:

- **Ranges:** the numbers from `low` to `high` are those up to `high` minus those up to `low - 1`.
- **Leading zeros:** a short number is a long one with zeros in front. Check whether these zeros could disturb the property. If they can, you need one more state: "the number has not begun yet".

| Approach | Time | Extra memory |
| --- | --- | --- |
| Test every number | $O(N)$ | $O(1)$ |
| Digit by digit, $s$ memory states, base $b$ | $O(\log N \cdot s \cdot b)$ | $O(s)$ |

It works in every base. In base 2 there are only two digits, and that makes it particularly simple.

Think of it when the limits are far beyond a billion and the question is "how many numbers between `low` and `high` …" with a condition about digits: their sum, a forbidden digit, a certain pattern.

The one problem here looks for the pattern 101 in the binary form.

=== count-numbers-with-binary-101 | gold
Return how many numbers from `low` to `high`, both included, contain the pattern `101` in their binary form. The binary form has no leading zeros. For example 5 is 101 and 10 is 1010, and both contain it.
@sig long long having101(long long low, long long high)
@ex low = 1, high = 12 => 3 :: 5, 10 and 11.
@ex low = 20, high = 21 => 2 :: 10100 and 10101.
@ex low = 1, high = 4 => 0
@lim
- 1 ≤ `low` ≤ `high` ≤ 9,000,000,000,000,000
@lesson
## Idea

First solve a simpler question: how many numbers from 0 to `x` contain the pattern? Then subtract, `f(high) - f(low - 1)`.

While reading a number bit by bit, you need to remember only how much of the pattern has just been seen:

| State | Seen at the end | next bit 0 | next bit 1 |
| --- | --- | --- | --- |
| 0 | nothing useful | 0 | 1 |
| 1 | `1` | 2 | 1 |
| 2 | `10` | 0 | 3 |
| 3 | `101` found | 3 | 3 |

Go through the bits of `x` from the top. `free[s]` counts the numbers that are already smaller than `x` and are in state `s`. Besides them there is exactly one number that is still equal to `x` so far. Its state is `tight`.

```cpp
long long upTo(long long x) {
    static const int go[4][2] = {{0, 1}, {2, 1}, {0, 3}, {3, 3}};
    array<long long, 4> free{};
    int tight = 0;
    for (int b = 53; b >= 0; b--) {
        array<long long, 4> next{};
        for (int s = 0; s < 4; s++)
            for (int bit : {0, 1}) next[go[s][bit]] += free[s];
        int digit = x >> b & 1;
        if (digit) next[go[tight][0]]++;           // take 0 instead of 1: smaller from now on
        tight = go[tight][digit];
        free = next;
    }
    return free[3] + (tight == 3);
}

long long having101(long long low, long long high) {
    return upTo(high) - upTo(low - 1);
}
```

54 bits with four states each. That is a few hundred steps for any limit.

## Follow the numbers

Every number below `x` agrees with `x` for some bits and then has a 0 where `x` has a 1. At this moment the code counts it in with `next[...]++`. From then on both bits are allowed, so it doubles with every further place. No number is forgotten, and none is counted twice.

## Why leading zeros do no harm

In state 0 another 0 leads back to state 0. So `000101` is treated like `101`. For the pattern `010` it would be different: a zero in front could complete it by mistake. Then you would need the state "not begun yet".

## Why state 1 stays at 1 after another 1

After `11` the last 1 can still be the beginning of `101`. So you do not go back to 0. Building such a table is the same idea as in string matching: after a mismatch, keep as much as is still useful.

## Mistakes to avoid

- Subtract `f(low - 1)` and not `f(low)`. The lower limit itself belongs to the range.
- $9 \cdot 10^{15}$ is below $2^{53}$, so 54 bits are enough. All counts need 64 bits.

## Try next

Count the numbers without two neighbouring 1s. How many states does the small machine have now? The same method in base 10 solves [[count-unit-step-digit-numbers]].
