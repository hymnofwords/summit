# Binary Tries
icon: binary-trie
tier: 3
order: 12
needs: trie, bit-manipulation
line: Store numbers bit by bit in a tree and find the best XOR partner in a single walk.
---
A binary trie is an ordinary trie with only two letters, 0 and 1. Each number is entered as its bits, the highest first. So all numbers with the same leading bits share the beginning of their path. If a node exists, there is at least one stored number that begins with exactly these bits.

| How to store it | C++ | Python | Java |
| --- | --- | --- | --- |
| Two children per node | `int child[2]` | list of 2 | `int[] child` |
| All nodes in one array | `vector<array<int, 2>>` | one long list | `int[]` |
| One level at a time | `unordered_set` of leading bits | `set` | `HashSet` |

It is made for one question: which stored number gives the **largest XOR** with a given one? XOR brings a 1 wherever two bits differ. So walk down from the top and at each step take the child with the **opposite** bit, if there is one. This is safe, because one high bit is worth more than all lower bits together.

The usual mistake is the number of bits. If the numbers go up to $2^{31} - 1$, you need 31 levels, from bit 30 down to bit 0. With 30 levels the highest bit is missing.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try all pairs | $O(n^2)$ | $O(1)$ |
| Binary trie, all numbers once | $O(31n)$ | $O(31n)$ |
| Binary trie with $q$ sorted questions | $O(31(n + q))$ plus sorting | $O(31n)$ |

Use it when the best XOR partner is wanted. If a limit says which numbers may take part, sort the questions by this limit and let the trie grow as you go. Line sweep uses the same trick of putting the questions in order.

First you look for the best pair in a list. Then you answer many questions, each with its own upper limit.

=== maximum-xor-pair | silver
You get a list of numbers that are not negative. Return the largest value that the XOR of two of them can have. You may also take the same number twice, which gives 0.
@sig int bestXor(vector<int>& nums)
@ex nums = [4,9,2] => 13 :: 4 XOR 9: 0100 and 1001 make 1101.
@ex nums = [7] => 0
@lim
- 1 to 100,000 values between 0 and 2,147,483,647
@lesson
## Idea

Put the numbers into a binary trie. For each number walk from the top and always try to go to the opposite bit. If that child exists, this bit of the result is 1. If not, you have to take the other child, and the bit is 0.

```cpp
int bestXor(vector<int>& nums) {
    vector<array<int, 2>> child(1);                // node 0 is the root
    for (int v : nums) {
        int node = 0;
        for (int b = 30; b >= 0; b--) {
            int bit = v >> b & 1;
            if (!child[node][bit]) {
                child[node][bit] = child.size();
                child.push_back({});
            }
            node = child[node][bit];
        }
    }
    int best = 0;
    for (int v : nums) {
        int node = 0, value = 0;
        for (int b = 30; b >= 0; b--) {
            int want = (v >> b & 1) ^ 1;
            if (child[node][want]) { value |= 1 << b; node = child[node][want]; }
            else node = child[node][want ^ 1];
        }
        best = max(best, value);
    }
    return best;
}
```

With 31 steps per number this is $O(31n)$.

## Why the greedy walk is right

Bit `b` is worth $2^b$. All lower bits together are worth only $2^b - 1$. So a 1 at a high place can never be made up for by lower ones. Decide from top to bottom, and each step is final.

## Why the walk never ends too early

All numbers have the same length of 31 bits. So below every node there is at least one child, down to the last level. If the opposite one is missing, the other one is there.

## Another way without a tree

Build the answer from the highest bit down. Suppose the next bit can be 1. Collect the leading bits of all numbers in a set and check whether two of them give the desired beginning. If `a ^ b = c`, then `a ^ c = b`, so one lookup per number is enough.

## Try next

Return the two numbers as well. What do you store at the leaves?

=== maximum-xor-under-limit | gold
You get a list `nums` of numbers that are not negative, and a list of questions `[x, limit]`. For each question only the numbers up to `limit` may be used. Return the largest XOR of `x` with one of them, or -1 if no number is small enough. Return the answers in the order of the questions.
@sig vector<int> limitedXor(vector<int>& nums, vector<vector<int>>& queries)
@ex nums = [1,4,6], queries = [[3,4],[2,0],[5,9]] => [7,-1,4] :: 3 XOR 4, nothing allowed, 5 XOR 1.
@lim
- 1 to 100,000 numbers and 1 to 100,000 questions
- All values are between 0 and 1,000,000,000
@lesson
## Idea

The trie from [[maximum-xor-pair]] contains all numbers, but here each question allows only some of them. So change the **order of the work**. Sort the numbers, and sort the questions by their limit. Before you answer a question, put in all numbers up to its limit. Then the trie contains exactly the allowed ones.

```cpp
vector<int> limitedXor(vector<int>& nums, vector<vector<int>>& queries) {
    sort(nums.begin(), nums.end());
    vector<int> order(queries.size()), answers(queries.size(), -1);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return queries[a][1] < queries[b][1]; });
    vector<array<int, 2>> child(1);
    size_t added = 0;
    for (int q : order) {
        int x = queries[q][0], limit = queries[q][1];
        for (; added < nums.size() && nums[added] <= limit; added++) {
            int node = 0;
            for (int b = 29; b >= 0; b--) {
                int bit = nums[added] >> b & 1;
                if (!child[node][bit]) {
                    child[node][bit] = child.size();
                    child.push_back({});
                }
                node = child[node][bit];
            }
        }
        if (!added) continue;                      // nothing allowed: the answer stays -1
        int node = 0, value = 0;
        for (int b = 29; b >= 0; b--) {
            int want = (x >> b & 1) ^ 1;
            if (child[node][want]) { value |= 1 << b; node = child[node][want]; }
            else node = child[node][want ^ 1];
        }
        answers[q] = value;
    }
    return answers;
}
```

Sorting plus 30 steps per number and per question: $O(n \log n + q \log q + 30(n + q))$.

## Why nothing ever has to be removed

The limits rise. So a number that was allowed once stays allowed. The trie only grows, and each number goes in once.

This is called working **offline**: all questions are known in advance, so you may answer them in the order that suits you. Only at the end the answers return to their original places.

## Without sorting the questions

You can also store in each node the smallest number below it. On the walk you then go to a child only if its smallest number is within the limit. That works even if the questions arrive one by one.

## Mistakes to avoid

- Check for an empty trie. In it, the walk would find no children and return nonsense.
- A billion is smaller than $2^{30}$. So 30 bits are enough here, from bit 29 on.

## The two problems compared

| Problem | What is in the trie | Order |
| --- | --- | --- |
| [[maximum-xor-pair]] | all numbers | does not matter |
| this one | only the allowed ones | rising limit |

## Try next

Each question now has a lower limit too. Why is sorting no longer enough? What would you have to count in the nodes?
