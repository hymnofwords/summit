---
id: CMB-03.04
title: "Gray codes for subsets"
level: L4
hard: false
prereqs: [CMB-03.03]
cues: ["Gray codes for subsets"]
---

> [!story]
> A small circuit board has six switches. A technician needs to test every setting. With ordinary binary counting, the step from 011111 to 100000 changes all six switches. Switching several signals at once can make debugging difficult. The technician would prefer a traversal where each step flips exactly one switch.
> The binary reflected Gray code creates such an ordering of all 2^n settings.

### The picture

> [!picture] A mirror corridor
> To build the tour for one more switch, take an existing tour, leave the new switch off and walk forward. Then turn the new switch on and walk the same tour backwards. At the join, the old switches stay as they are and only the new switch flips.
>
> | In the situation | In the method |
> |---|---|
> | switch setting | bit mask |
> | forward tour | first half of Gray ordering |
> | mirror tour | reversed second half |
> | one changed switch | Hamming distance one |

![Three-bit Gray order 000,001,011,010,110,111,101,100 with consecutive one-bit transitions.](img/04.svg)

### The idea in plain words

A Gray code is an ordering in which neighbouring objects differ by a small specified change. For binary masks, we want exactly one changed bit between consecutive masks. The reflected construction gives all masks in that order. It can also compute the mask directly from a numeric step index with an XOR and a shift.

### A tiny example by hand

Start with one switch. The order is 0,1. To add a second switch, prefix zero to the forward order and one to its reverse. The result is 00,01,11,10. Add a third switch the same way.

| Step i | i in binary | i shifted right | g(i) |
|---|---|---|---|
| 0 | 000 | 000 | 000 |
| 1 | 001 | 000 | 001 |
| 2 | 010 | 001 | 011 |
| 3 | 011 | 001 | 010 |
| 4 | 100 | 010 | 110 |
| 5 | 101 | 010 | 111 |
| 6 | 110 | 011 | 101 |
| 7 | 111 | 011 | 100 |

> [!pause] Look at steps three and four
> Ordinary counting changes three bits from 011 to 100. Which Gray bit changes from 010 to 110?

Only the most significant bit changes. That is the mirror join between the two halves. Within each half, the older two-switch tour preserves its one-bit transitions.

### The precise version

Number the masks by an unsigned index i, with 0 <= i < 2^n. The binary reflected Gray value is i XOR (i shifted right by one).

{{code: CMB-03/generation.hpp region=gray}}

In the inverse function, start with the Gray value g. XOR it into the answer, then shift g right by one, and repeat until g is zero. The inverse reconstructs the original binary index. This gives a useful method for jumping directly to a step or answering which step contains a given mask.

When enumerating, initialise the current subset to mask zero. For each step after zero, compare the new mask with the previous mask using XOR. The result has one set bit. Its position is the switch that changes. Use countr_zero with a nonzero unsigned argument to identify that position. The new mask tells you whether the switch was added or removed. For a sum over selected items, add its weight when the new mask has the bit set and subtract otherwise.

Guard the shift used to form the loop limit. For a 64-bit mask, shifting 1 by 64 is invalid. Even a tour with 50 switches has too many steps to enumerate in a normal contest. The direct formula may still support a query about one step without constructing the tour.

### Why it works

First prove the mirror construction by induction on the number of switches. With zero switches the unique mask is zero. Suppose an n-bit tour contains every n-bit mask exactly once, and each pair of consecutive masks differs in one bit. Prefixing zero to that tour preserves its transitions. Prefixing one to the reversed tour also preserves its transitions. At the join the n old bits are identical, and only the new leading bit changes from zero to one.

The halves are disjoint because their new leading bits differ. Each contains every possible arrangement of the old n bits once. Hence their concatenation contains all (n+1)-bit masks once. It has the required transitions within each half and at the join. This proves that the construction works for every n.

We can also prove the direct formula has one-bit transitions. Consider i and i+1. In ordinary binary counting, adding one flips all trailing ones to zero, then changes the next zero to one. Suppose there are t trailing ones in i. The XOR d = i XOR (i+1) then has ones in positions zero through t and zeros above. The XOR of the two Gray values equals d XOR (d shifted right by one). This cancels the overlapping lower t positions and leaves exactly bit t set.

Thus every consecutive pair of indices in range maps to masks differing in exactly one bit. To prove uniqueness, consider one binary word b and its Gray word g. From the formula, the most significant Gray bit equals the most significant binary bit. Each lower Gray bit equals the XOR of the binary bit at that position and the binary bit immediately above it. Given the already reconstructed higher binary bit, we XOR it with the current Gray bit to reconstruct the next binary bit. Proceed from high to low. Every Gray word uniquely determines a binary word. The direct mapping is therefore a bijection over n-bit words.

The inverse code uses the same reasoning in another arrangement. Each output bit is the XOR of its Gray bit and every Gray bit above it. Repeatedly XORing shifted versions of g accumulates these prefix XORs simultaneously in every position.

For n>=1 the last Gray mask is a one in the highest position with all lower positions zero. It differs from the first mask, zero, in one bit. Thus the reflected Gray ordering is cyclic. For n=0 there is only one mask and no transition.

### What it costs

Computing g(i) requires a fixed number of word operations. For a fixed-width unsigned integer it is O(1). Inverting by repeated shifts takes O(n) bit steps in the worst case, at most the word width. Another inverse implementation XORs shifts by 1,2,4,8,16,32 in succession for a 64-bit word, which performs a prefix XOR in a fixed number of steps.

Enumerating all masks still requires 2^n iterations. What changes is the cost of maintaining useful information. Recomputing the sum of selected weights for every mask costs O(n 2^n). Gray ordering updates one selected bit at each transition, reducing that work to O(2^n) plus initialisation. This can be valuable for n around twenty. It does not make n=100 feasible.

Storing the whole tour needs O(2^n) masks. The direct formula only needs the current and previous masks, plus the input weights. Therefore the enumeration itself can use O(1) extra storage beyond whatever state the problem needs. If full bit strings must be printed, output still costs O(n 2^n).

### Tested input and output driver

{{code: CMB-03/task04.cpp}}

### Example problem E1: Updating a subset score

Four tasks have weights 3, 5, -2 and 7. Imagine checking every possible subset's total score against a target. The empty subset has score zero. Follow the first eight masks of the reflected order.

| Mask | Changed item (zero-based) | Change | Sum |
|---|---:|---|---:|
| 0000 | none | start | 0 |
| 0001 | 0 | add 3 | 3 |
| 0011 | 1 | add 5 | 8 |
| 0010 | 0 | remove 3 | 5 |
| 0110 | 2 | add -2 | 3 |
| 0111 | 0 | add 3 | 6 |
| 0101 | 1 | remove 5 | 1 |
| 0100 | 0 | remove 3 | -2 |

Suppose your program removes an item of weight -2. Removing it increases the sum by two, because you subtract the item's weight. Do not assume removal always makes the sum smaller.

The invariant after each update is that the maintained score equals the sum of weights of the set bits in the current mask. It holds at mask zero. Each transition changes exactly one bit, and adding or subtracting the corresponding weight preserves the invariant. By induction the score is correct for every visited mask. Since every mask occurs once, testing the target condition visits every subset once.

### Example problem E2: Finding a test number

A device log reports the switch setting 1011 as a Gray value. What ordinary index generated it?

Start from the top bit. The first binary bit is one. The second Gray bit is zero, so its binary bit remains one. The third Gray bit is one, so the next binary bit changes to zero. The last Gray bit is one, so the final binary bit changes to one. The reconstructed binary word is 1101, decimal 13.

Check using the forward formula. 1101 shifted right gives 0110. XOR produces 1011. The answer is index 13, or the fourteenth test if numbering begins at one.

This distinction between index and mask matters when retrieving a specific record. The Gray mask is the setting. Its numeric value interpreted in binary is not its position in the reflected ordering. Always apply the inverse when the position is required.

### Example problem E3: Choosing a traversal for fixed size

Suppose you need to visit subsets of exactly three selected items. Filtering the binary Gray code by popcount three does visit every such subset. But adjacent retained masks no longer necessarily differ by one bit. In fact, two distinct masks of the same size must differ by an even number of bits because additions and removals balance. If you need to update a fixed-size selection by exchanging one item at a time, choose a combination Gray order specifically designed for that contract.

This is a common implementation decision. The binary reflected sequence offers one-bit updates when the subset size can vary freely. Lexicographic combinations offer an easy way to enumerate a fixed size. Neither promise automatically transfers to another representation.

### Where the picture breaks

The mirror picture describes a recursively constructed list. The efficient code never stores the two halves or literally reflects an existing array. It computes the bit pattern from the index. A binary Gray order also changes subset size at every step, so it cannot serve directly as a one-bit traversal of fixed-size combinations.

### Mistakes and misconceptions

> [!watch] Using OR instead of XOR
> At i=3, 11 OR 01 gives 11; XOR gives 10, the correct Gray mask.

> [!watch] Confusing the mask with its position
> The third mask in the order is `11`, that is the number 3. But it stands at index 2. If you use the mask as a step number, you print the order wrongly. Keep both: `i` counts the steps, and `i ^ (i >> 1)` is the set.

> [!watch] Shifting by the complete width
> For `n = 64` the limit would be `1ULL << 64`. Shifting by 64 has no defined result, and often gives 1, so the loop ends after a single mask. Such a tour would never end anyway. Test the size of `n` first.

> [!watch] Signed numbers for the top bits
> If the highest bit of a signed number is set, it is negative, and `>>` fills with ones from the left. The formula `i ^ (i >> 1)` then switches off bits that it should keep. Use `unsigned long long` for the index and the mask.

> [!watch] The wrong sign when an item leaves
> The total is 5 and an item of weight -3 leaves the set. The new total is `5 - (-3) = 8`. If you think "removing makes it smaller" and subtract 3, you get 2, and all later sums are wrong too. Always subtract the original weight, with its sign.

> [!watch] Calling bit-position operations on an invalid transition
> You take the place of the changed bit with `ctz(a ^ b)`. If `a` and `b` are equal, the argument is 0 and the result is undefined. If two bits differ, you see only the lower one. Test first that `x = a ^ b` is not 0 and that `x & (x − 1)` is 0.

> [!watch] Assuming fixed-size Gray order
> The Gray order of 3 bits is 000, 001, 011, 010, 110, 111, 101, 100. If you keep only the masks with two ones, you get 011, 110, 101. Between neighbours **two** bits change: one item leaves and one comes. A sum that you update by one item is then wrong. Update both.

### Check yourself

Gray value of binary 0101?

<details class="answer">
<summary>Shift and XOR</summary>

`0101 XOR 0010 = 0111`: the number and the same number shifted by one place.

</details>

Which bit changes after i=7 to i=8?

<details class="answer">
<summary>Count trailing ones</summary>

Bit three, with the value 8. Seven is `0111` and has three ones at the end.

</details>

Can two indices produce the same Gray value?

<details class="answer">
<summary>Use the inverse</summary>

No. Every Gray value has a unique reconstructed binary index.

</details>

What is the first mask?

<details class="answer">
<summary>Start at zero</summary>

Zero, the empty subset: `0 XOR 0 = 0`.

</details>

How many masks are in a six-bit tour?

<details class="answer">
<summary>All binary settings</summary>

`2^6 = 64`, one for each subset of six items.

</details>

If a sum is updated per transition, what work changes?

<details class="answer">
<summary>One item per step</summary>

In place of a new sum over `n` weights, one weight is added or subtracted. The number of masks stays `2^n`.

</details>

### Change one thing

In the subset-score example, change the weight of item two from -2 to 4. At mask 0110 the score is now 5+4=9. At 0111 add three to obtain 12. Removing item one gives seven, matching the selected weights 3 and 4.

### Variants and extensions

Gray representations also arise in hardware encoders because only one bit changes between neighbouring numeric positions in the chosen traversal. There are other Gray sequences besides the reflected binary ordering. Use the inverse formula here only for this particular construction.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: CMB-03/04.trace.md}}

### Quick recap

Binary reflected Gray code maps i to i XOR (i>>1). It visits every mask exactly once with a one-bit transition. The inverse uses prefix XORs, and incremental subset calculations can exploit each transition.
