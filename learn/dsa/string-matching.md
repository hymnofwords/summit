# String Matching
icon: pattern
tier: 4
order: 5
needs: hash-maps
line: Find a pattern in a text without ever going back in the text.
---
Where does a pattern of length `m` occur in a text of length `n`? The simple way tries every place and compares letter by letter. That is often fast. But for a text like `aaaa…a` and a pattern like `aa…ab` it takes $n \cdot m$ steps, since each attempt fails only at the last letter.

The way out is to use what you already know. If you have matched `k` letters and then fail, you know the last `k` letters of the text: they are the beginning of the pattern. So you can work out in advance how far you may shift the pattern. You never read a letter of the text twice.

| Method | Idea | Time |
| --- | --- | --- |
| Compare at each place | start again every time | $O(nm)$ |
| KMP | keep the longest beginning that still fits | $O(n + m)$ |
| Z function | for each place: how long does it agree with the beginning? | $O(n + m)$ |
| Rolling hash | compare numbers instead of strings | $O(n + m)$, with a tiny chance of error |

KMP is named after Knuth, Morris and Pratt. It rests on one table. For every beginning of the pattern it says: what is the longest piece that stands both at its **front** and at its **end**, but is not the whole of it? Such a piece is called a border. For `abab` it is `ab`, for `aaa` it is `aa`.

| Beginning of `ababc` | `a` | `ab` | `aba` | `abab` | `ababc` |
| --- | --- | --- | --- | --- | --- |
| Longest border | 0 | 0 | 1 | 2 | 0 |

For everyday work the built-in search of your language is enough. You need this knowledge when texts are long and full of repeats, when all occurrences are asked for, or when borders and periods of a string are the actual question.

For several patterns at once there is the Aho-Corasick algorithm. It combines this table with a trie.

=== count-pattern-occurrences | silver | core
You get two strings of lowercase letters, `text` and `pattern`. Return at how many positions of the text the pattern begins. Occurrences may overlap.
@sig int timesFound(string text, string pattern)
@ex text = "abababa", pattern = "aba" => 3 :: At 0, 2 and 4.
@ex text = "hello", pattern = "lll" => 0
@ex text = "ab", pattern = "abc" => 0
@lim
- Both strings have 1 to 1,000,000 letters
@lesson
## Idea

Build the table of borders for the pattern. Then go through the text once. `k` says how many letters of the pattern match at the moment. If the next letter does not fit, do not start again: go back to the longest border of what has matched, and try again there.

```cpp
int timesFound(string text, string pattern) {
    int m = pattern.size(), found = 0;
    vector<int> border(m, 0);
    for (int i = 1, k = 0; i < m; i++) {
        while (k && pattern[i] != pattern[k]) k = border[k - 1];
        if (pattern[i] == pattern[k]) k++;
        border[i] = k;
    }
    int k = 0;
    for (char c : text) {
        while (k && c != pattern[k]) k = border[k - 1];
        if (c == pattern[k]) k++;
        if (k == m) {
            found++;
            k = border[k - 1];                     // the end may already be a new beginning
        }
    }
    return found;
}
```

Time $O(n + m)$, memory $O(m)$.

## Why nothing is skipped

Suppose `k` letters match and the next one does not. Where could the next occurrence begin? It must start somewhere inside these `k` letters. Then the end of the matched part is also a beginning of the pattern, so it is a border. The longest border belongs to the earliest possible start. Anything before that is certainly wrong.

## Why it is linear although there is a `while`

`k` grows by at most 1 per letter. In the `while` loop it gets smaller each time. It cannot fall more often than it has risen. So over the whole text there are at most `n` steps back.

## The table is built in the same way

To find the borders, the pattern searches for **itself**, one place later. That is why both loops look alike. The second one starts at `i = 1`, because at 0 the pattern would match itself completely.

## Mistakes to avoid

After a hit do not set `k` to 0. Otherwise overlapping occurrences are lost: `aa` occurs three times in `aaaa`, not twice.

## Try next

What is the shortest string that gives your pattern when it is repeated? The last entry of the table tells you. For the longest palindrome at the beginning of a string, join the string, a separator and its reverse, and look at the same entry.
