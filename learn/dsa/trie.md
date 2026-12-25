# Tries
icon: trie
tier: 2
order: 14
needs: hash-maps, dfs-i
line: Store words as a tree of letters, so that equal beginnings are stored once.
---
A trie, also called a prefix tree, keeps many words in one tree. Each edge carries a letter, and each way from the root spells the beginning of some word. Words with the same beginning share their first nodes. So a lookup costs as much as the word is long, no matter how many words there are.

| What a node holds | C++ | Python | Java |
| --- | --- | --- | --- |
| Children, small alphabet | `array<int, 26>` | list of 26 | `TrieNode[]` |
| Children, large alphabet | `unordered_map` | `dict` | `HashMap` |
| Does a word end here? | `bool` | `bool` | `boolean` |

No standard library has a trie, so you build the node yourself. An array per node is fastest for 26 letters. A hash map per node saves memory when there are many different symbols and few of them are used.

Never forget the mark for the **end of a word**. `car` is a word and also the beginning of `cart`. Without the mark the tree cannot tell a stored word from a mere beginning.

| Operation | Trie | Hash set |
| --- | --- | --- |
| Add or find a word of length $L$ | $O(L)$ | $O(L)$ |
| All words with a given beginning | $O(L + \text{hits})$ | $O(nL)$ |
| Memory | one node per different beginning | one entry per word |

Use a trie when the question is about beginnings and not about whole words: the shortest stored beginning of a word, or whether every beginning of a word is stored too. If the symbols are the bits of a number, you have a binary trie. That is a topic of its own in Tier III.

The first problem shows the idea without any tree. Then you build a trie to shorten words. In the last problem you look for words that can grow letter by letter.

=== longest-shared-prefix | bronze
You get a list of words. Return the longest beginning that all of them share. If there is none, return an empty string. Words may be empty.
@sig string sharedStart(vector<string>& words)
@ex words = ["plane","plan","planet"] => "plan"
@ex words = ["sun","moon"] => ""
@ex words = ["only"] => "only"
@lim
- 1 to 200 words of 0 to 200 lowercase letters
@lesson
## Idea

Go through all words at the same time, place by place. Stop as soon as one word ends or has another letter.

```cpp
string sharedStart(vector<string>& words) {
    string& first = words[0];
    for (size_t i = 0; i < first.size(); i++)
        for (string& w : words)
            if (i == w.size() || w[i] != first[i]) return first.substr(0, i);
    return first;
}
```

At worst every letter is looked at once: $O(S)$ for `S` letters in total. If the words differ early, you stop early.

## The tree behind it

Imagine the words as a tree of letters. All of them start at the root. As long as they agree, they walk along the same path. The shared beginning is the path up to the first fork, or up to the first word that ends. Here you need no tree, because one path is enough. In the next problem there are many paths, and it pays to store them.

## Good to know

After sorting it is enough to compare the first word with the last one. That is a nice trick, but sorting costs more than the simple walk.

## Try next

Find the longest beginning shared by at least `k` of the words. Why does walking side by side no longer work?

=== shortest-prefix-replacement | silver
You get a list `roots` of words and a `sentence` made of words with single spaces between them. If a word of the sentence begins with one of the roots, replace it by that root. If several roots fit, take the shortest. All other words stay as they are. Return the new sentence.
@sig string shorten(vector<string>& roots, string sentence)
@ex roots = ["in","inter","over"], sentence = "interest overtakes income again" => "in over in again"
@ex roots = ["cats"], sentence = "cat" => "cat" :: The root is longer than the word.
@lim
- 1 to 1,000 roots of 1 to 100 letters
- 1 to 1,000 words of 1 to 1,000 letters, all lowercase
@lesson
## Idea

Put all roots into a trie and mark where they end. Then walk along the tree with each word of the sentence, letter by letter. At the first mark you have found the shortest root. If the way ends before that, no root fits.

```cpp
string shorten(vector<string>& roots, string sentence) {
    vector<array<int, 26>> child(1);               // node 0 is the root of the tree
    vector<char> isEnd(1, 0);
    for (string& r : roots) {
        int node = 0;
        for (char c : r) {
            if (!child[node][c - 'a']) {
                child[node][c - 'a'] = child.size();
                child.push_back({});
                isEnd.push_back(0);
            }
            node = child[node][c - 'a'];
        }
        isEnd[node] = 1;
    }
    stringstream words(sentence);
    string word, out;
    while (words >> word) {
        int node = 0;
        for (size_t i = 0; i < word.size(); i++) {
            node = child[node][word[i] - 'a'];
            if (!node) break;                      // no root goes this way
            if (isEnd[node]) { word.resize(i + 1); break; }
        }
        out += (out.empty() ? "" : " ") + word;
    }
    return out;
}
```

Building costs one step per letter of the roots, the walk at most one step per letter of the sentence.

## Why the first mark is the shortest root

The walk visits the beginnings of the word in order of their length: 1 letter, 2 letters, 3 letters. So the first beginning that is a root is also the shortest one.

## Two reasons to stop

- **No child:** no root goes on like this word. Leave the word as it is.
- **A mark:** found. Cut the word here.

If the word ends before either happens, it is only the beginning of a root. It stays as it is too.

## Good to know

Nodes in a list with numbers instead of pointers are quick and need no cleanup. The 0 can mean "no child" here, because nobody has the root as a child.

## Try next

Replace by the **longest** fitting root instead. What do you have to remember on the way?

=== longest-buildable-word | silver
You get a list of words. A word is buildable if you can write it letter by letter from the front and every step on the way is also a word of the list. So for `cat`, the words `c` and `ca` must be there too. Return the longest buildable word. If several are equally long, return the first one in alphabetical order. If there is none, return an empty string.
@sig string bestGrown(vector<string>& words)
@ex words = ["t","to","ton","tone","a","at"] => "tone"
@ex words = ["b","ba","a","ab"] => "ab" :: Both have two letters.
@ex words = ["ab","abc"] => "" :: The word a is missing.
@lim
- 1 to 1,000 words of 1 to 30 lowercase letters
@lesson
## Idea

Put all words into a trie. Then search from the root, but go only to nodes where a word **ends**. Every node you reach like this is a buildable word. Among them take the deepest.

```cpp
void grow(int node, vector<array<int, 26>>& child, vector<char>& isEnd, string& path, string& best) {
    if (path.size() > best.size()) best = path;
    for (int c = 0; c < 26; c++) {
        int next = child[node][c];
        if (!next || !isEnd[next]) continue;
        path += char('a' + c);
        grow(next, child, isEnd, path, best);
        path.pop_back();
    }
}

string bestGrown(vector<string>& words) {
    vector<array<int, 26>> child(1);
    vector<char> isEnd(1, 0);
    for (string& w : words) {
        int node = 0;
        for (char c : w) {
            if (!child[node][c - 'a']) {
                child[node][c - 'a'] = child.size();
                child.push_back({});
                isEnd.push_back(0);
            }
            node = child[node][c - 'a'];
        }
        isEnd[node] = 1;
    }
    string path, best;
    grow(0, child, isEnd, path, best);
    return best;
}
```

Every letter is handled a constant number of times (times 26 for the children).

## Why the first one in the alphabet wins

The children are tried from `a` to `z`. So among words of equal length, the alphabetically first is found first. The test uses `>`, and a later word of the same length does not replace it.

## It also works without a tree

Sort the words. Then every word comes after its own beginnings. Go through the list and keep a set of buildable words: a word is buildable if it has one letter, or if the word without its last letter is in the set. This is shorter to write. The trie is better when many such questions follow, or when new words keep coming.

## Looking back at this topic

| Problem | What the tree is used for |
| --- | --- |
| [[longest-shared-prefix]] | only in your mind |
| [[shortest-prefix-replacement]] | walk along it with other words |
| this one | search in the tree itself |

## Try next

A letter may now be added at the front or at the back. Why does the trie not help any more?
