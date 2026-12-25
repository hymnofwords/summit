"""
Writes data/leetcode-statements.json: statements for 89 LeetCode problems whose official text is paid content.

The wording and the examples are Summit's own. Only the task itself, the function signature and the limits follow
LeetCode, so a solution written here also fits there. A reference solver computes every example answer.
"""
import bisect, collections, functools, heapq, itertools, json, re
from pathlib import Path

OUT = {}
INF = 2147483647


def show(v):
    return re.sub(r'(?<=[\]\d"el]), ?(?=[\[\d"\-ntf])', ',', json.dumps(v, ensure_ascii=False))


def write(num, sig, text, limits, examples):
    parts = [text.strip(), '## Function', '```cpp\n' + sig.strip() + '\n```']
    for i, body in enumerate(examples, 1):
        parts += [f'## Example {i}', body]
    parts += ['## Limits', '\n'.join('- ' + x.strip() for x in limits.split(';'))]
    assert f'LeetCode:{num}' not in OUT, num
    OUT[f'LeetCode:{num}'] = '\n\n'.join(parts)


def P(num, sig, text, limits, names, solve, *cases, raw=False):
    """A problem with one function. A case is a tuple of arguments, optionally followed by Why(...)."""
    examples = []
    for case in cases:
        why = case[-1] if isinstance(case[-1], Why) else None
        args = case[:-1] if why else case
        copy = json.loads(json.dumps(args))
        got = solve(*copy)
        given = ', '.join(f'{n} = {show(a)}' for n, a in zip(names.split(), args))
        examples.append(f'Input: {given}\nOutput: {got if raw else show(got)}' + (f'\nWhy: {why}' if why else ''))
    write(num, sig, text, limits, examples)


class Why(str):
    pass


def D(num, sig, text, limits, cls, *runs):
    """A class to design. A run is a list of (method, arguments...); the first entry is the constructor."""
    examples = []
    for run in runs:
        obj, lines = None, []
        for name, *args in run:
            call = f'{name}({", ".join(show(a) for a in args)})'
            if obj is None:
                obj = cls(*json.loads(json.dumps(args)))
            else:
                r = getattr(obj, name)(*args)
                call += '' if r is None else f'  // {show(r)}'
            lines.append(call)
        examples.append('```\n' + '\n'.join(lines) + '\n```')
    write(num, sig, text, limits, examples)


# ---------- trees ----------
class N:
    def __init__(s, v, l=None, r=None): s.v, s.l, s.r = v, l, r


def T(a):
    if not a: return None
    root = N(a[0]); q = collections.deque([root]); i = 1
    while q and i < len(a):
        n = q.popleft()
        if a[i] is not None: n.l = N(a[i]); q.append(n.l)
        i += 1
        if i < len(a) and a[i] is not None: n.r = N(a[i]); q.append(n.r)
        i += 1
    return root


def L(root):
    out, q = [], collections.deque([root])
    while q:
        n = q.popleft(); out.append(n.v if n else None)
        if n: q += [n.l, n.r]
    while out and out[-1] is None: out.pop()
    return out


def inorder(n): return inorder(n.l) + [n.v] + inorder(n.r) if n else []


TREE = ' Trees are written level by level, with null for a missing child.'

# ---------- 156 to 186 ----------
def f(a):
    def go(n):
        if not n or not n.l: return n
        top = go(n.l); n.l.l, n.l.r = n.r, n; n.l = n.r = None
        return top
    return L(go(T(a)))
P(156, 'TreeNode* upsideDownBinaryTree(TreeNode* root);', """
You get a binary tree with a special shape: a node may have a right child only if it also has a left child, and every right child is a leaf.

Rebuild the tree so that it hangs from its leftmost node. Do this for each node on the left edge: its left child becomes its parent, its right child becomes the left child of that new parent, and the node itself becomes the right child of that new parent. Return the new root.""" + TREE,
  '0 to 10 nodes;Node values are from 1 to 10;Every right child is a leaf and has a left sibling', 'root', f,
  ([5, 3, 8, 1, 4], Why('1 is the leftmost node, so it is the new root. 4 and 3 hang below it, and 8 and 5 hang below 3.')), ([7, 2],), ([],))

def rd(file, qs):
    out, i = [], 0
    for n in qs: out.append(file[i:i + n]); i += n
    return out
P(157, 'int read4(char* buf4);  // given\nint read(char* buf, int n);', """
A file can only be read through a given function, read4. Each call copies the next characters of the file, four at most, into buf4 and returns how many it copied. It returns fewer than four only at the end of the file, and it remembers its position between calls.

Use read4 to write read, which stores the first n characters of the file in buf and returns how many characters were stored. That number is smaller than n when the file is too short. You cannot open the file yourself, and buf has room for exactly the characters you were asked for. In each test, read is called once.""",
  'The file has 1 to 500 letters and digits;1 ≤ n ≤ 1000', 'file n', lambda s, n: len(s[:n]),
  ('summit', 5, Why('Two calls of read4 give "summ" and "it". Only the first 5 characters, "summi", go into buf.')), ('abc', 8, Why('The file ends after 3 characters.')))
P(158, 'int read4(char* buf4);  // given\nint read(char* buf, int n);', """
This is the harder version of "Read N Characters Given Read4". A file can only be read through read4, which copies up to four of the next characters into buf4 and returns how many it copied.

Write read, which puts the next n characters of the file into buf and returns how many there were. This time read is called many times on the same file, and each call goes on where the last one stopped. Characters that read4 delivered but the last call did not need must not be lost. The output below lists what each call puts into buf.""",
  'The file has 1 to 500 letters and digits;1 to 10 calls, each with 1 ≤ n ≤ 500;Clear your saved state for each new test', 'file queries', rd,
  ('ladder', [1, 4, 3], Why('The first call uses only "l" of the four characters it received. "add" must be kept for the second call.')), ('xy', [2, 1]))

def longest(s, k):
    best = i = 0; c = collections.Counter()
    for j, ch in enumerate(s):
        c[ch] += 1
        while len(c) > k:
            c[s[i]] -= 1
            if not c[s[i]]: del c[s[i]]
            i += 1
        best = max(best, j - i + 1)
    return best
P(159, 'int lengthOfLongestSubstringTwoDistinct(string s);', """
Look at all blocks of neighbouring characters in the string s that use no more than two different characters. Return the length of the longest one.""",
  '1 ≤ s.length ≤ 10^5;s has English letters only', 's', lambda s: longest(s, 2), ('abbacbc', Why('The longest such block is "abba".')), ('zz',))

def one(s, t):
    if len(s) > len(t): s, t = t, s
    if len(t) - len(s) > 1: return False
    if len(s) == len(t): return sum(a != b for a, b in zip(s, t)) == 1
    return any(t[:i] + t[i + 1:] == s for i in range(len(t)))
P(161, 'bool isOneEditDistance(string s, string t);', """
An edit changes a string in one of three ways: put in one character, take out one character, or replace one character with a different one.

Return true if exactly one edit turns s into t. Two equal strings are zero edits apart, so the answer for them is false.""",
  '0 ≤ s.length, t.length ≤ 10^4;Both strings have letters and digits only', 's t', one, ('plane', 'plan'), ('grid', 'grip'), ('tree', 'tree'))

def missing(nums, lo, hi):
    out, x = [], lo
    for v in nums + [hi + 1]:
        if v > x: out.append([x, v - 1])
        x = v + 1
    return out
P(163, 'vector<vector<int>> findMissingRanges(vector<int>& nums, int lower, int upper);', """
nums is a sorted list of different integers, all between lower and upper. Some integers from lower to upper (both included) are not in the list.

Describe exactly those missing integers with as few ranges as possible. A range [a, b] stands for a, a + 1, ..., b. Return the ranges in increasing order.""",
  '−10^9 ≤ lower ≤ upper ≤ 10^9;0 ≤ nums.length ≤ 100;Every value in nums is different and lies in [lower, upper]', 'nums lower upper', missing,
  ([4, 5, 9], 2, 12), ([1, 2], 1, 2, Why('Nothing is missing.')), ([], -3, -3))

class TwoSum:
    def __init__(s): s.c = collections.Counter()
    def add(s, x): s.c[x] += 1
    def find(s, v): return any((v - x in s.c) and (v - x != x or s.c[x] > 1) for x in s.c)
D(170, 'class TwoSum {\npublic:\n  TwoSum();\n  void add(int number);\n  bool find(int value);\n};', """
Build a collection of numbers that grows over time and can answer sum questions.

- add(number) puts a number into the collection. The same number may be added again.
- find(value) returns true if two entries of the collection add up to value. A number may be used twice only if it was added twice.""",
  '−10^5 ≤ number ≤ 10^5;value fits in a 32-bit signed integer;Up to 10^4 calls in total', TwoSum,
  [('TwoSum',), ('add', 4), ('find', 8), ('add', 4), ('find', 8), ('add', -1), ('find', 3), ('find', 5)])

P(186, 'void reverseWords(vector<char>& s);', """
The character array s holds a sentence: words with one space between neighbours and no space at either end. Turn the order of the words around inside the array. The letters inside each word keep their order.

Change s itself and use only a constant amount of extra memory.""",
  '1 ≤ s.length ≤ 10^5;s has letters, digits and spaces;There is at least one word', 's', lambda s: list(' '.join(''.join(s).split(' ')[::-1])),
  (list('go up now'),), (list('hi'),))

# ---------- 243 to 256 ----------
def near(w, a, b):
    ia = [i for i, x in enumerate(w) if x == a]; ib = [i for i, x in enumerate(w) if x == b]
    return min(abs(i - j) for i in ia for j in ib if i != j)
P(243, 'int shortestDistance(vector<string>& wordsDict, string word1, string word2);', """
wordsDict is a list of words in which a word may appear several times. word1 and word2 are two different words from the list.

The distance between two positions is the difference of their indices. Return the smallest distance between a position of word1 and a position of word2.""",
  '2 ≤ wordsDict.length ≤ 3 × 10^4;Words have 1 to 10 lowercase letters;word1 ≠ word2, and both are in the list', 'wordsDict word1 word2', near,
  (['red', 'blue', 'green', 'red', 'pink', 'blue'], 'blue', 'red'), (['up', 'down'], 'down', 'up'))
class WordDistance:
    def __init__(s, w): s.w = w
    def shortest(s, a, b): return near(s.w, a, b)
D(244, 'class WordDistance {\npublic:\n  WordDistance(vector<string>& wordsDict);\n  int shortest(string word1, string word2);\n};', """
The list of words is given once, in the constructor. After that, many questions follow.

shortest(word1, word2) returns the smallest difference between an index where word1 stands and an index where word2 stands. Prepare the list so that each question is fast.""",
  '1 ≤ wordsDict.length ≤ 3 × 10^4;Words have 1 to 10 lowercase letters;word1 ≠ word2, and both are in the list;Up to 5000 calls of shortest', WordDistance,
  [('WordDistance', ['sun', 'sea', 'sky', 'sun', 'ice', 'sea']), ('shortest', 'sun', 'sky'), ('shortest', 'sea', 'sun'), ('shortest', 'sky', 'ice')])
P(245, 'int shortestWordDistance(vector<string>& wordsDict, string word1, string word2);', """
wordsDict is a list of words with possible repeats. Return the smallest index difference between an occurrence of word1 and an occurrence of word2.

Here word1 and word2 may be the same word. Then they stand for two separate occurrences in the list, so the answer is never 0.""",
  '1 ≤ wordsDict.length ≤ 10^5;Words have 1 to 10 lowercase letters;Both words are in the list. A word asked with itself occurs at least twice', 'wordsDict word1 word2', near,
  (['a', 'b', 'c', 'a', 'a', 'b'], 'a', 'a'), (['a', 'b', 'c', 'a', 'a', 'b'], 'c', 'b'))

FLIP = {'0': '0', '1': '1', '6': '9', '8': '8', '9': '6'}
strobo = lambda s: all(c in FLIP for c in s) and ''.join(FLIP[c] for c in reversed(s)) == s
TURN = 'Turn a digit by 180 degrees: 0, 1 and 8 look the same, 6 becomes 9 and 9 becomes 6. The other digits become unreadable.'
P(246, 'bool isStrobogrammatic(string num);', TURN + """

num is a number written as a string. Return true if the whole number reads the same after the page is turned upside down.""",
  '1 ≤ num.length ≤ 50;num has digits only and no leading zero, except the number 0 itself', 'num', strobo, ('6119',), ('66',), ('808',))
def strobos(n):
    def go(k):
        if k == 0: return ['']
        if k == 1: return ['0', '1', '8']
        return [a + m + FLIP[a] for m in go(k - 2) for a in '01689' if k < n or a != '0']
    return sorted(go(n))
P(247, 'vector<string> findStrobogrammatic(int n);', TURN + """

Return all numbers with exactly n digits that read the same after a turn by 180 degrees. Numbers with more than one digit must not start with 0. Any order is accepted.""", '1 ≤ n ≤ 14', 'n', strobos, (1,), (2,))
P(248, 'int strobogrammaticInRange(string low, string high);', TURN + """

Count the integers from low to high, both included, that read the same after a turn by 180 degrees. The bounds are given as strings because they can be long.""",
  '1 ≤ low.length, high.length ≤ 15;low ≤ high;Neither bound has a leading zero, except the number 0 itself', 'low high', lambda a, b: sum(strobo(str(x)) for x in range(int(a), int(b) + 1)),
  ('1', '100', Why('1, 8, 11, 69, 88 and 96.')), ('2', '7'))
def groups(ws):
    g = {}
    for w in ws: g.setdefault(tuple((ord(c) - ord(w[0])) % 26 for c in w), []).append(w)
    return list(g.values())
P(249, 'vector<vector<string>> groupStrings(vector<string>& strings);', """
Shifting a string moves each of its letters one step forward in the alphabet, and z becomes a. For example, "xyz" becomes "yza".

Two strings belong together if some number of shifts turns one into the other. Split the given strings into such groups. The order of the groups and the order inside a group do not matter.""",
  '1 ≤ strings.length ≤ 200;1 ≤ strings[i].length ≤ 50;Lowercase letters only', 'strings', groups, (['ad', 'be', 'za', 'b', 'zc', 'q'],), (['m'],))
def unival(a):
    cnt = 0
    def go(n):
        nonlocal cnt
        if not n: return True
        l, r = go(n.l), go(n.r)
        ok = l and r and all(c is None or c.v == n.v for c in (n.l, n.r)); cnt += ok
        return ok
    go(T(a)); return cnt
P(250, 'int countUnivalSubtrees(TreeNode* root);', """
The subtree of a node is that node with everything below it. Count the subtrees of the given binary tree in which every node has the same value. A single leaf counts as one of them.""" + TREE,
  '0 to 1000 nodes;−1000 ≤ Node.val ≤ 1000', 'root', unival, ([2, 2, 3, 2, 2, None, 3], Why('Three leaves, the left subtree with three 2s, and the right subtree with two 3s.')), ([],))
class Vector2D:
    def __init__(s, v): s.q = collections.deque(x for r in v for x in r)
    def next(s): return s.q.popleft()
    def hasNext(s): return bool(s.q)
D(251, 'class Vector2D {\npublic:\n  Vector2D(vector<vector<int>>& vec);\n  int next();\n  bool hasNext();\n};', """
Write an iterator that walks through a list of rows as if it were one long list: the first row from left to right, then the second row, and so on. Some rows may be empty.

- next() returns the current element and moves on. It is only called while elements are left.
- hasNext() tells whether an element is left.""",
  '0 ≤ vec.length ≤ 200;0 ≤ vec[i].length ≤ 500;−500 ≤ vec[i][j] ≤ 500;Up to 10^5 calls', Vector2D,
  [('Vector2D', [[7], [], [2, 5]]), ('next',), ('hasNext',), ('next',), ('next',), ('hasNext',)])
P(252, 'bool canAttendMeetings(vector<vector<int>>& intervals);', """
Each entry [start, end] of intervals is a meeting. Return true if one person can go to all of them, which means that no two meetings overlap. A meeting may begin at the moment another one ends.""",
  '0 ≤ intervals.length ≤ 10^4;0 ≤ start < end ≤ 10^6', 'intervals', lambda v: all(a[1] <= b[0] for a, b in itertools.pairwise(sorted(v))),
  ([[9, 11], [4, 6], [6, 9]],), ([[1, 5], [4, 8]],))
P(253, 'int minMeetingRooms(vector<vector<int>>& intervals);', """
Each entry [start, end] of intervals is a meeting that needs a room for its whole time. A room is free again at the moment a meeting ends. Return the smallest number of rooms with which all meetings can take place.""",
  '1 ≤ intervals.length ≤ 10^4;0 ≤ start < end ≤ 10^6', 'intervals', lambda v: max(sum(a <= s < b for a, b in v) for s, _ in v),
  ([[1, 6], [2, 4], [5, 9], [4, 7]], Why('At time 5 the first, third and fourth meetings are running.')), ([[3, 5], [5, 8]],))
def factors(n, lo=2):
    out, d = [], lo
    while d * d <= n:
        if n % d == 0: out += [[d, n // d]] + [[d] + r for r in factors(n // d, d)]
        d += 1
    return out
P(254, 'vector<vector<int>> getFactors(int n);', """
Find all ways to write n as a product of two or more integers that are greater than 1. Two products with the same factors in another order are the same way. Return each way as a list of its factors, in any order.""",
  '1 ≤ n ≤ 10^7', 'n', lambda n: sorted(factors(n)), (18,), (24,), (13, Why('A prime number has no such product.')))
def preok(a):
    low, st = -INF, []
    for x in a:
        if x < low: return False
        while st and st[-1] < x: low = st.pop()
        st.append(x)
    return True
P(255, 'bool verifyPreorder(vector<int>& preorder);', """
A preorder walk of a binary tree visits a node first, then its left subtree, then its right subtree. In a binary search tree, everything in a left subtree is smaller than the node and everything in a right subtree is larger.

You get a list of different integers. Return true if it is the preorder walk of some binary search tree.""",
  '1 ≤ preorder.length ≤ 10^4;1 ≤ preorder[i] ≤ 10^4;All values are different', 'preorder', preok, ([8, 3, 1, 6, 10],), ([8, 10, 3], Why('Once 10 appears, the walk is right of 8, so 3 cannot follow.')))

def paint(costs):
    d = [0] * len(costs[0])
    for c in costs: d = [x + min([d[j] for j in range(len(d)) if j != i]) for i, x in enumerate(c)]
    return min(d)
P(256, 'int minCost(vector<vector<int>>& costs);', """
A street has n houses in a row. Each house is painted red, blue or green, and neighbours must have different colours. costs[i] holds the three prices for house i, in the order red, blue, green. Return the lowest total price.""",
  '1 ≤ n ≤ 100;costs[i].length = 3;1 ≤ costs[i][j] ≤ 20', 'costs', paint, ([[4, 9, 7], [3, 8, 6], [5, 2, 9]], Why('Red, green, blue: 4 + 6 + 2.')), ([[6, 1, 3]],))
P(265, 'int minCostII(vector<vector<int>>& costs);', """
A street has n houses in a row and there are k colours. Painting house i with colour j costs costs[i][j]. Neighbouring houses must have different colours. Return the lowest total price for the whole street.

Can you do it in O(n · k) time?""",
  '1 ≤ n ≤ 100;2 ≤ k ≤ 20;1 ≤ costs[i][j] ≤ 20', 'costs', paint, ([[3, 8, 5, 6], [2, 9, 4, 7]], Why('3 + 4 is best, because colour 0 cannot be used twice in a row.')), ([[5, 6], [2, 9]],))

# ---------- 259 to 299 ----------
P(259, 'int threeSumSmaller(vector<int>& nums, int target);', """
Count the triples of indices i < j < k for which nums[i] + nums[j] + nums[k] is less than target. Equal values at different indices count separately.""",
  '0 ≤ nums.length ≤ 3500;−100 ≤ nums[i], target ≤ 100', 'nums target', lambda a, t: sum(sum(c) < t for c in itertools.combinations(a, 3)),
  ([4, -1, 2, 0], 5, Why('(4, −1, 0) and (−1, 2, 0).')), ([1, 1], 9))
def comps(n, edges):
    p = list(range(n))
    def find(x):
        while p[x] != x: x = p[x]
        return x
    for a, b in edges: p[find(a)] = find(b)
    return len({find(x) for x in range(n)})
P(261, 'bool validTree(int n, vector<vector<int>>& edges);', """
An undirected graph has n nodes, numbered 0 to n − 1, and the given edges. Return true if the graph is a tree: every node can be reached from every other node, and there is no cycle.""",
  '1 ≤ n ≤ 2000;0 ≤ edges.length ≤ 5000;No edge joins a node to itself, and no edge is repeated', 'n edges', lambda n, e: len(e) == n - 1 and comps(n, e) == 1,
  (4, [[0, 2], [2, 1], [2, 3]]), (4, [[0, 1], [1, 2], [2, 0]]))
odd = lambda s: [c for c, k in collections.Counter(s).items() if k % 2]
P(266, 'bool canPermutePalindrome(string s);', """
A palindrome reads the same from both ends. Return true if the letters of s can be put in some order that forms a palindrome. All letters must be used.""",
  '1 ≤ s.length ≤ 5000;Lowercase letters only', 's', lambda s: len(odd(s)) < 2, ('kayka', Why('"kayak" is one such order.')), ('abca',))
def palis(s):
    o = odd(s)
    if len(o) > 1: return []
    half = ''.join(c * (k // 2) for c, k in collections.Counter(s).items())
    return sorted({''.join(p) + ''.join(o) + ''.join(p)[::-1] for p in itertools.permutations(half)})
P(267, 'vector<string> generatePalindromes(string s);', """
Return every palindrome that uses all letters of s exactly as often as s does. List each palindrome once, in any order. If there is none, return an empty list.""",
  '1 ≤ s.length ≤ 16;Lowercase letters only', 's', palis, ('ttoon',), ('xy',))
def alien(ws):
    g = {c: set() for w in ws for c in w}
    for a, b in itertools.pairwise(ws):
        d = next(((x, y) for x, y in zip(a, b) if x != y), None)
        if d: g[d[0]].add(d[1])
        elif len(a) > len(b): return ''
    deg = collections.Counter(y for v in g.values() for y in v); q = [c for c in g if not deg[c]]; out = ''
    while q:
        c = q.pop(0); out += c
        for y in sorted(g[c]):
            deg[y] -= 1
            if not deg[y]: q.append(y)
    return out if len(out) == len(g) else ''
P(269, 'string alienOrder(vector<string>& words);', """
A foreign language uses our lowercase letters, but in a different alphabetical order. words is a list from its dictionary, sorted by that unknown order. As in our dictionaries, a word comes before every longer word that starts with it.

Return the letters that occur in words, arranged in an order that fits the list. If several orders fit, return any one of them. If the list cannot be sorted under any order, return an empty string.""",
  '1 ≤ words.length ≤ 100;1 ≤ words[i].length ≤ 100;Lowercase letters only', 'words', alien,
  (['ba', 'bc', 'ac'], Why('"ba" before "bc" gives a before c. "bc" before "ac" gives b before a.')), (['x', 'y', 'x'],), (['tea', 'te'], Why('A word cannot come before its own beginning.')))
P(270, 'int closestValue(TreeNode* root, double target);', """
You get a binary search tree and a number target, which may have a fraction. Return the value in the tree that is nearest to target. If two values are equally near, return the smaller one.""" + TREE,
  '1 to 10^4 nodes;0 ≤ Node.val ≤ 10^9;−10^9 ≤ target ≤ 10^9', 'root target', lambda a, t: min(inorder(T(a)), key=lambda v: (abs(v - t), v)),
  ([6, 3, 9, 1, 4], 4.8), ([5, 2], 3.5, Why('2 and 5 are both 1.5 away.')))
def codec(v):
    s = ''.join(f'{len(x)}#{x}' for x in v); out, i = [], 0
    while i < len(s): j = s.index('#', i); n = int(s[i:j]); out.append(s[j + 1:j + 1 + n]); i = j + 1 + n
    return out
P(271, 'string encode(vector<string>& strs);\nvector<string> decode(string s);', """
Two programs can exchange only one single string. Write encode, which packs a list of strings into one string, and decode, which gets that string and rebuilds the list exactly.

The strings may hold any character, including whichever one you would like to use as a separator, and they may be empty. decode may use nothing but its argument. The output below is decode(encode(strs)).""",
  '1 ≤ strs.length ≤ 200;0 ≤ strs[i].length ≤ 200;Characters can be any of the 256 byte values', 'strs', codec, (['a,b', '', '4#x'],), ([''],))
P(272, 'vector<int> closestKValues(TreeNode* root, double target, int k);', """
You get a binary search tree, a number target and a count k. Of all values in the tree, return the k nearest to target, in any order. The tests are made so that there is only one correct set of values.

If the tree is balanced, can you do better than O(n) time?""" + TREE,
  '1 ≤ k ≤ n ≤ 10^4, where n is the number of nodes;0 ≤ Node.val ≤ 10^9;−10^9 ≤ target ≤ 10^9', 'root target k', lambda a, t, k: sorted(sorted(inorder(T(a)), key=lambda v: abs(v - t))[:k]),
  ([6, 3, 9, 1, 4], 4.6, 3), ([2], 7.0, 1))
def fence(n, k): return sum(all(not (c[i] == c[i + 1] == c[i + 2]) for i in range(n - 2)) for c in itertools.product(range(k), repeat=n))
P(276, 'int numWays(int n, int k);', """
A fence has n posts, and you have k colours. Each post gets one colour. Three posts in a row must not all have the same colour. Return the number of ways to paint the whole fence.""",
  '1 ≤ n ≤ 50;1 ≤ k ≤ 10^5;The answer fits in a 32-bit signed integer', 'n k', fence, (4, 2), (3, 3), (3, 1))
def celeb(g):
    n = len(g); return next((i for i in range(n) if all(g[j][i] for j in range(n)) and sum(g[i]) == 1), -1)
P(277, 'bool knows(int a, int b);  // given\nint findCelebrity(int n);', """
There are n people at a party, numbered 0 to n − 1. A celebrity is a person whom everybody else knows and who knows nobody else. There can be at most one.

You can only ask knows(a, b), which returns true if person a knows person b. Return the number of the celebrity, or −1 if there is none. Try to use few questions; 3n are enough.

In the examples, graph[a][b] = 1 means that a knows b. Your function does not see this table.""",
  '2 ≤ n ≤ 100;Everybody knows themselves', 'graph', celeb, ([[1, 0, 1], [1, 1, 1], [0, 0, 1]],), ([[1, 1], [1, 1]],))
def wiggle(a):
    for i in range(len(a) - 1):
        if (a[i] > a[i + 1]) == (i % 2 == 0): a[i], a[i + 1] = a[i + 1], a[i]
    assert all(a[i] <= a[i + 1] if i % 2 == 0 else a[i] >= a[i + 1] for i in range(len(a) - 1)); return a
P(280, 'void wiggleSort(vector<int>& nums);', """
Rearrange nums, in place, so that it goes up and down in turn: nums[0] ≤ nums[1] ≥ nums[2] ≤ nums[3] ≥ and so on. Any arrangement of that kind is accepted.

Can you do it in O(n) time?""", '1 ≤ nums.length ≤ 5 × 10^4;0 ≤ nums[i] ≤ 10^4;An answer always exists', 'nums', wiggle, ([4, 7, 1, 1, 9],), ([2, 2, 2],))
class ZigzagIterator:
    def __init__(s, a, b): s.q = [x for p in itertools.zip_longest(a, b) for x in p if x is not None]
    def next(s): return s.q.pop(0)
    def hasNext(s): return bool(s.q)
D(281, 'class ZigzagIterator {\npublic:\n  ZigzagIterator(vector<int>& v1, vector<int>& v2);\n  int next();\n  bool hasNext();\n};', """
Write an iterator over two lists that takes turns: first an element of v1, then one of v2, then v1 again, and so on. When one list has run out, the rest of the other list follows.

next() returns the next element, and hasNext() tells whether one is left. As an extra, think about how to handle k lists instead of two.""",
  '0 ≤ v1.length, v2.length ≤ 1000;The two lists are not both empty;Values fit in a 32-bit signed integer', ZigzagIterator,
  [('ZigzagIterator', [1, 2], [7, 8, 9]), ('next',), ('next',), ('next',), ('next',), ('hasNext',), ('next',), ('hasNext',)])
P(285, 'TreeNode* inorderSuccessor(TreeNode* root, TreeNode* p);', """
You get a binary search tree and one of its nodes, p. Return the node that comes right after p when all values are listed in increasing order: the node with the smallest value greater than p's. Return null if p holds the largest value.

In the examples, nodes are shown by their values.""" + TREE,
  '1 to 10^4 nodes;−10^5 ≤ Node.val ≤ 10^5;All values are different', 'root p', lambda a, p: min((v for v in inorder(T(a)) if v > p), default=None), ([6, 3, 9, 1, 4], 4), ([6, 3, 9, 1, 4], 9))
def bfs(g, starts, free):
    d = {s: 0 for s in starts}; q = collections.deque(starts)
    while q:
        x, y = q.popleft()
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= a < len(g) and 0 <= b < len(g[0]) and (a, b) not in d and g[a][b] == free: d[a, b] = d[x, y] + 1; q.append((a, b))
    return d
def gates(g):
    d = bfs(g, [(i, j) for i, r in enumerate(g) for j, v in enumerate(r) if v == 0], INF)
    return [[d.get((i, j), v) for j, v in enumerate(r)] for i, r in enumerate(g)]
P(286, 'void wallsAndGates(vector<vector<int>>& rooms);', """
rooms is a grid with three kinds of cells: −1 is a wall, 0 is a gate, and 2147483647 is an empty room. You can walk from a cell to the cell above, below, left or right of it, but not through walls.

Replace the number of each empty room with the number of steps to its nearest gate. A room from which no gate can be reached keeps 2147483647. Change the grid in place.""",
  '1 ≤ m, n ≤ 250 for a grid with m rows and n columns;Every cell is −1, 0 or 2147483647', 'rooms', gates, ([[INF, -1, 0], [INF, INF, INF], [0, -1, INF]],), ([[INF, -1, 0]],))
ab = lambda w: w if len(w) < 3 else f'{w[0]}{len(w) - 2}{w[-1]}'
class ValidWordAbbr:
    def __init__(s, d): s.d = d
    def isUnique(s, w): return all(x == w for x in s.d if ab(x) == ab(w))
D(288, 'class ValidWordAbbr {\npublic:\n  ValidWordAbbr(vector<string>& dictionary);\n  bool isUnique(string word);\n};', """
The short form of a word is its first letter, the number of letters in between, and its last letter: "ladder" becomes "l4r". A word with one or two letters is its own short form.

The constructor gets a dictionary. isUnique(word) returns true if no other word in the dictionary has the same short form as word. The word itself may be in the dictionary, even several times.""",
  '1 ≤ dictionary.length ≤ 3 × 10^4;Words have 1 to 20 lowercase letters;Up to 5000 calls of isUnique', ValidWordAbbr,
  [('ValidWordAbbr', ['stone', 'plane', 'store', 'it']), ('isUnique', 'stone'), ('isUnique', 'plane'), ('isUnique', 'prune'), ('isUnique', 'at'), ('isUnique', 'glass')])
def wp(p, s, m=None):
    m = m or {}
    if not p: return not s
    if p[0] in m: return s.startswith(m[p[0]]) and wp(p[1:], s[len(m[p[0]]):], m)
    return any(s[:i] not in m.values() and wp(p[1:], s[i:], {**m, p[0]: s[:i]}) for i in range(1, len(s) + 1))
P(291, 'bool wordPatternMatch(string pattern, string s);', """
Replace every letter of pattern with a non-empty string. The same letter must always get the same string, and different letters must get different strings. Return true if the result can be exactly s.""",
  '1 ≤ pattern.length, s.length ≤ 20;Lowercase letters only', 'pattern s', wp, ('aba', 'gonego', Why('a stands for "go" and b for "ne".')), ('ab', 'z'), ('ab', 'tt', Why('a and b would both have to be "t".')))
moves = lambda s: [s[:i] + '--' + s[i + 2:] for i in range(len(s) - 1) if s[i:i + 2] == '++']
P(293, 'vector<string> generatePossibleNextMoves(string currentState);', """
A game is played on a string of plus and minus signs. A move picks two neighbouring plus signs and turns both into minus signs.

Return every string that can result from a single move, in any order. If no move is possible, return an empty list.""", '1 ≤ currentState.length ≤ 500;Only the characters + and -', 'currentState', moves, ('+++-++',), ('-+-',))
win = functools.cache(lambda s: any(not win(t) for t in moves(s)))
P(294, 'bool canWin(string currentState);', """
Two players take turns on a string of plus and minus signs. A move turns two neighbouring plus signs into minus signs. A player who cannot move loses.

Return true if the player who starts can win no matter how the other one plays.""", '1 ≤ currentState.length ≤ 60;Only the characters + and -', 'currentState', win, ('+++++', Why('After any first move, exactly one more move can be made, and the other player makes it.')), ('++++', Why('Turn the two middle signs. No move is left.')), ('-',))
def meet(g):
    pts = [(i, j) for i, r in enumerate(g) for j, v in enumerate(r) if v]
    return min(sum(abs(i - a) + abs(j - b) for a, b in pts) for i in range(len(g)) for j in range(len(g[0])))
P(296, 'int minTotalDistance(vector<vector<int>>& grid);', """
In the grid, each 1 is the home of a friend and each 0 is an empty place. All friends want to meet in one cell. A friend who walks from (r1, c1) to (r2, c2) covers |r1 − r2| + |c1 − c2| steps.

Return the smallest possible total number of steps for all friends together. They may meet at a home.""", '1 ≤ m, n ≤ 200 for a grid with m rows and n columns;At least two friends', 'grid', meet, ([[1, 0, 0], [0, 0, 1], [1, 0, 0]],), ([[1, 1]],))
def consec(a):
    best = 0
    def go(n, prev, k):
        nonlocal best
        if not n: return
        k = k + 1 if n.v == prev + 1 else 1
        best = max(best, k); go(n.l, n.v, k); go(n.r, n.v, k)
    go(T(a), -INF, 0); return best
P(298, 'int longestConsecutive(TreeNode* root);', """
Follow a path in a binary tree that starts at any node and only goes down, from parent to child. Return the number of nodes on the longest such path where each value is exactly 1 greater than the value before it.""" + TREE,
  '1 to 3 × 10^4 nodes;−3 × 10^4 ≤ Node.val ≤ 3 × 10^4', 'root', consec, ([4, 5, 2, 9, 6, None, 3], Why('4, 5, 6.')), ([3, 2, 2, 1], Why('Values that go down do not count.')))

# ---------- 302 to 325 ----------
def rect(g, x, y):
    p = [(i, j) for i, r in enumerate(g) for j, v in enumerate(r) if v == '1']
    return (max(i for i, _ in p) - min(i for i, _ in p) + 1) * (max(j for _, j in p) - min(j for _, j in p) + 1)
P(302, 'int minArea(vector<vector<char>>& image, int x, int y);', """
In a black and white picture, "1" is a black pixel and "0" is a white one. All black pixels form one connected shape; they are joined up, down, left and right. The pixel in row x and column y is black.

Return the area of the smallest rectangle with sides along the grid that covers all black pixels. Your solution must be faster than O(m · n), so looking at each pixel is too slow.""",
  '1 ≤ m, n ≤ 100 for a picture with m rows and n columns;image[x][y] is "1"', 'image x y', rect, ([['0', '1', '0', '0'], ['0', '1', '1', '1'], ['0', '0', '1', '0']], 1, 2), ([['1']], 0, 0))
def isl(m, n, pos):
    out, land = [], set()
    for p in pos:
        land.add(tuple(p)); left, c = set(land), 0
        while left:
            c += 1; st = [left.pop()]
            while st:
                x, y = st.pop()
                for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if q in left: left.remove(q); st.append(q)
        out.append(c)
    return out
P(305, 'vector<int> numIslands2(int m, int n, vector<vector<int>>& positions);', """
A map with m rows and n columns starts as open water. One after another, the cells [row, column] in positions are turned into land. An island is a group of land cells joined up, down, left or right.

After each step, count the islands. Return all these counts in order. A position may appear again, and then nothing changes.""",
  '1 ≤ m, n, positions.length ≤ 10^4;m · n ≤ 10^4;Every position lies on the map', 'm n positions', isl, (2, 3, [[0, 0], [1, 1], [0, 1], [0, 1], [1, 2]], Why('The third cell joins the first two islands.')), (1, 1, [[0, 0]]))
class NumMatrix:
    def __init__(s, m): s.m = m
    def update(s, r, c, v): s.m[r][c] = v
    def sumRegion(s, a, b, c, d): return sum(sum(r[b:d + 1]) for r in s.m[a:c + 1])
D(308, 'class NumMatrix {\npublic:\n  NumMatrix(vector<vector<int>>& matrix);\n  void update(int row, int col, int val);\n  int sumRegion(int row1, int col1, int row2, int col2);\n};', """
The constructor gets a table of integers. Support two operations and make both of them fast:

- update(row, col, val) stores val in one cell.
- sumRegion(row1, col1, row2, col2) returns the sum of all cells in the rectangle with (row1, col1) as its upper left corner and (row2, col2) as its lower right corner. Both corners belong to it.""",
  '1 ≤ m, n ≤ 200 for a table with m rows and n columns;Values are from −1000 to 1000;row1 ≤ row2 and col1 ≤ col2;Up to 5000 calls', NumMatrix,
  [('NumMatrix', [[2, 0, 1], [4, 3, -1]]), ('sumRegion', 0, 0, 1, 1), ('update', 1, 1, 10), ('sumRegion', 0, 0, 1, 1), ('sumRegion', 1, 2, 1, 2)])
P(311, 'vector<vector<int>> multiply(vector<vector<int>>& mat1, vector<vector<int>>& mat2);', """
Return the matrix product of mat1, which has m rows and k columns, and mat2, which has k rows and n columns. Most entries of both matrices are 0. Use that to skip work.""",
  '1 ≤ m, k, n ≤ 100;Entries are from −100 to 100', 'mat1 mat2', lambda a, b: [[sum(x * y for x, y in zip(r, c)) for c in zip(*b)] for r in a], ([[0, 2, 0], [1, 0, 0]], [[5, 0], [0, 3], [0, 0]]), ([[4]], [[0]]))
def vert(a):
    d, q = {}, collections.deque([(T(a), 0)])
    while q:
        n, c = q.popleft()
        if n: d.setdefault(c, []).append(n.v); q += [(n.l, c - 1), (n.r, c + 1)]
    return [d[c] for c in sorted(d)]
P(314, 'vector<vector<int>> verticalOrder(TreeNode* root);', """
Give every node of a binary tree a column. The root is in column 0, a left child is one column to the left of its parent, and a right child one column to the right.

Return the values column by column, from left to right. Inside a column go from top to bottom, and list nodes on the same level from left to right.""" + TREE,
  '0 to 100 nodes;−100 ≤ Node.val ≤ 100', 'root', vert, ([1, 2, 3, 4, 5, 6],), ([],))
def build(g):
    b = [(i, j) for i, r in enumerate(g) for j, v in enumerate(r) if v == 1]; ds = [bfs(g, [s], 0) for s in b]
    return min((sum(d[i, j] for d in ds) for i, r in enumerate(g) for j, v in enumerate(r) if v == 0 and all((i, j) in d for d in ds)), default=-1)
P(317, 'int shortestDistance(vector<vector<int>>& grid);', """
Each cell of the grid is empty land (0), a building (1) or an obstacle (2). You want to build a house on empty land. From there you walk up, down, left and right over empty land only, never through buildings or obstacles.

Return the smallest possible sum of the walking distances from the house to all buildings. If no cell can reach every building, return −1.""",
  '1 ≤ m, n ≤ 50 for a grid with m rows and n columns;At least one building', 'grid', build, ([[1, 0, 1], [0, 0, 0], [2, 1, 0]], Why('The middle cell is 2, 2 and 1 steps away from the buildings.')), ([[1, 2, 0]], Why('The only empty cell is cut off.')))
def abbrs(w):
    out = []
    for mask in range(1 << len(w)):
        s, k = '', 0
        for i, c in enumerate(w):
            if mask >> i & 1: k += 1
            else: s += (str(k) if k else '') + c; k = 0
        out.append(s + (str(k) if k else ''))
    return out
P(320, 'vector<string> generateAbbreviations(string word);', """
You can shorten a word by replacing some blocks of letters with their lengths. The blocks must not overlap and must not touch each other. For example, "climb" can become "c3b", "1l3" or "5", but not "c12b", because there two blocks touch.

Return every form of the word, including the word itself, in any order.""", '1 ≤ word.length ≤ 15;Lowercase letters only', 'word', abbrs, ('sky',), ('a',))
P(323, 'int countComponents(int n, vector<vector<int>>& edges);', """
An undirected graph has nodes 0 to n − 1 and the given edges. Nodes belong to the same part if you can get from one to the other along edges. Return the number of separate parts.""",
  '1 ≤ n ≤ 2000;1 ≤ edges.length ≤ 5000;No edge joins a node to itself, and no edge is repeated', 'n edges', comps, (6, [[0, 4], [4, 2], [1, 5]], Why('{0, 2, 4}, {1, 5} and {3}.')), (3, [[0, 1], [1, 2]]))
P(325, 'int maxSubArrayLen(vector<int>& nums, int k);', """
Return the length of the longest block of neighbouring elements in nums whose sum is exactly k. Return 0 if there is no such block. The numbers may be negative.""",
  '1 ≤ nums.length ≤ 2 × 10^5;−10^4 ≤ nums[i] ≤ 10^4;−10^9 ≤ k ≤ 10^9', 'nums k', lambda a, k: max([j - i for i in range(len(a)) for j in range(i + 1, len(a) + 1) if sum(a[i:j]) == k], default=0),
  ([2, -1, 3, 1, -2, 4], 3, Why('2 − 1 + 3 + 1 − 2 = 3.')), ([5, 5], 4))

# ---------- 333 to 379 ----------
def lbst(a):
    def go(n):
        if not n: return True, INF, -INF, 0, 0
        l, r = go(n.l), go(n.r); size = l[3] + r[3] + 1
        ok = l[0] and r[0] and l[2] < n.v < r[1]
        return ok, min(l[1], r[1], n.v), max(l[2], r[2], n.v), size, size if ok else max(l[4], r[4])
    return go(T(a))[4]
P(333, 'int largestBSTSubtree(TreeNode* root);', """
The subtree of a node is the node with everything below it. In a binary search tree, all values left of a node are smaller than the node and all values right of it are larger.

Some subtrees of the given binary tree are binary search trees. Return the number of nodes in the largest one.""" + TREE, '0 to 10^4 nodes;−10^4 ≤ Node.val ≤ 10^4', 'root', lbst, ([4, 6, 9, 5, 8, None, 7], Why('The subtree of 6 is ordered. The whole tree is not.')), ([],))
def depth(v, d=1): return sum(depth(x, d + 1) if isinstance(x, list) else x * d for x in v)
def md(v): return 1 + max([md(x) for x in v if isinstance(x, list)], default=0)
def inv(v):
    m = md(v)
    def go(v, d): return sum(go(x, d + 1) if isinstance(x, list) else x * (m - d + 1) for x in v)
    return go(v, 1)
NEST = '1 ≤ nestedList.length ≤ 50;Integers are from −100 to 100;No integer is deeper than 50'
P(339, 'int depthSum(vector<NestedInteger>& nestedList);', """
Every entry of nestedList is an integer or another list of the same kind. An integer that sits inside d lists has depth d, and an integer directly in nestedList has depth 1.

Multiply each integer by its depth and return the sum of these products. A NestedInteger offers isInteger(), getInteger() and getList().""", NEST, 'nestedList', depth, ([3, [4, [-1]]], Why('3 · 1 + 4 · 2 − 1 · 3 = 8.')), ([0],))
P(364, 'int depthSumInverse(vector<NestedInteger>& nestedList);', """
Every entry of nestedList is an integer or another list of the same kind. An integer that sits inside d lists has depth d. This time deep integers count least: the weight of an integer is (greatest depth of any integer) − (its own depth) + 1, so the deepest ones have weight 1.

Return the sum of all integers, each multiplied by its weight. A NestedInteger offers isInteger(), getInteger() and getList().""", NEST, 'nestedList', inv, ([3, [4, [-1]]], Why('3 · 3 + 4 · 2 − 1 · 1 = 16.')), ([[2, 2], 5],))
P(340, 'int lengthOfLongestSubstringKDistinct(string s, int k);', """
Return the length of the longest block of neighbouring characters in s that uses at most k different characters.""", '1 ≤ s.length ≤ 5 × 10^4;0 ≤ k ≤ 50', 's k', longest, ('banana', 2, Why('"anana".')), ('abc', 0))
class MovingAverage:
    def __init__(s, n): s.q = collections.deque(maxlen=n)
    def next(s, v): s.q.append(v); r = sum(s.q) / len(s.q); return int(r) if r == int(r) else r
D(346, 'class MovingAverage {\npublic:\n  MovingAverage(int size);\n  double next(int val);\n};', """
Numbers arrive one at a time. next(val) takes the next number and returns the average of the last size numbers. While fewer than size numbers have arrived, it returns the average of all of them.""", '1 ≤ size ≤ 1000;−10^5 ≤ val ≤ 10^5;Up to 10^4 calls of next', MovingAverage, [('MovingAverage', 2), ('next', 4), ('next', 7), ('next', 1), ('next', -3)])
class TicTacToe:
    def __init__(s, n): s.n, s.b = n, {}
    def move(s, r, c, p):
        s.b[r, c] = p; R = range(s.n)
        lines = [[(i, j) for j in R] for i in R] + [[(j, i) for j in R] for i in R] + [[(i, i) for i in R], [(i, s.n - 1 - i) for i in R]]
        return p if any(all(s.b.get(x) == p for x in l) for l in lines) else 0
D(348, 'class TicTacToe {\npublic:\n  TicTacToe(int n);\n  int move(int row, int col, int player);\n};', """
Two players, 1 and 2, put their marks on an n × n board. A player who fills a whole row, a whole column or one of the two diagonals wins.

move(row, col, player) puts down a mark for that player and returns the player's number if this move wins, otherwise 0. All moves are legal, and no moves follow a win. Can you make move faster than O(n)?""",
  '2 ≤ n ≤ 100;player is 1 or 2;0 ≤ row, col < n;No cell is used twice', TicTacToe, [('TicTacToe', 3), ('move', 1, 1, 1), ('move', 0, 0, 2), ('move', 0, 2, 1), ('move', 2, 2, 2), ('move', 2, 0, 1)])
def unlock(m, n):
    mid = {(a, b): (a + b) // 2 for a in range(9) for b in range(9) if a != b and (a // 3 + b // 3) % 2 == 0 and (a % 3 + b % 3) % 2 == 0}
    def go(last, seen, k): return (m <= k <= n) + (0 if k == n else sum(go(x, seen | {x}, k + 1) for x in range(9) if x not in seen and mid.get((last, x), x) in seen | {x}))
    return sum(go(s, {s}, 1) for s in range(9))
P(351, 'int numberOfPatterns(int m, int n);', """
A phone is unlocked by drawing a pattern over nine dots, placed as a 3 × 3 square and numbered 1 to 9 row by row. A pattern visits a number of different dots in a chosen order with straight lines.

If the line from one dot to the next passes exactly over the centre of a third dot, that third dot must have been visited already. So 1 to 3 is allowed only after 2, but 1 to 6 is always allowed.

Return the number of different patterns that use at least m and at most n dots. The order of the dots matters.""", '1 ≤ m, n ≤ 9', 'm n', unlock, (1, 1), (1, 2), (3, 3))
class SnakeGame:
    def __init__(s, w, h, food): s.w, s.h, s.f, s.b, s.p = w, h, food, collections.deque([(0, 0)]), 0
    def move(s, d):
        x, y = s.b[0]; dx, dy = {'U': (-1, 0), 'D': (1, 0), 'L': (0, -1), 'R': (0, 1)}[d]; h = (x + dx, y + dy)
        if s.p < len(s.f) and list(h) == s.f[s.p]: s.p += 1
        else: s.b.pop()
        if not (0 <= h[0] < s.h and 0 <= h[1] < s.w) or h in s.b: return -1
        s.b.appendleft(h); return s.p
D(353, 'class SnakeGame {\npublic:\n  SnakeGame(int width, int height, vector<vector<int>>& food);\n  int move(string direction);\n};', """
Build the classic snake game on a board with the given width and height. The snake starts in the upper left cell (0, 0) with a length of 1.

food lists cells as [row, column]. They appear one at a time: the next one shows up when the one before has been eaten. When the snake's head reaches the food, the snake grows by one cell and the score goes up by 1. Food never appears on the snake.

move(direction) moves the head one cell: "U" is up, "D" down, "L" left and "R" right. It returns the score, or −1 if the game is over because the head left the board or hit the body. The tail moves at the same moment as the head, so the cell that the tail leaves is free.""",
  '1 ≤ width, height ≤ 10^4;1 ≤ food.length ≤ 50;Up to 10^4 calls of move', SnakeGame, [('SnakeGame', 3, 2, [[0, 1], [1, 1]]), ('move', 'R'), ('move', 'D'), ('move', 'R'), ('move', 'U'), ('move', 'U')])
def refl(p):
    s = {tuple(x) for x in p}; t = min(x for x, _ in s) + max(x for x, _ in s); return all((t - x, y) in s for x, y in s)
P(356, 'bool isReflected(vector<vector<int>>& points);', """
You get points [x, y] in the plane. Is there a vertical line that works as a mirror for the whole set, so that reflecting all points in it gives the same set of points? Return true or false. A point may be listed more than once, which makes no difference.""",
  '1 ≤ n ≤ 10^4, where n is the number of points;−10^8 ≤ x, y ≤ 10^8', 'points', refl, ([[0, 2], [6, 2], [3, 5]], Why('The line x = 3.')), ([[0, 2], [6, 3]],))
def rearr(s, k):
    c = collections.Counter(s); out = []
    for i in range(len(s)):
        ok = [x for x in c if c[x] and x not in out[max(0, i - k + 1):i]]
        if not ok: return ''
        x = max(ok, key=lambda x: (c[x], x)); c[x] -= 1; out.append(x)
    return ''.join(out)
P(358, 'string rearrangeString(string s, int k);', """
Put the letters of s in a new order so that equal letters are at least k positions apart. Return any order that works, or an empty string if there is none.""", '1 ≤ s.length ≤ 3 × 10^5;0 ≤ k ≤ s.length;Lowercase letters only', 's k', rearr, ('aabbc', 3), ('aaab', 2), ('ee', 0))
class Logger:
    def __init__(s): s.t = {}
    def shouldPrintMessage(s, t, m):
        if t < s.t.get(m, 0): return False
        s.t[m] = t + 10; return True
D(359, 'class Logger {\npublic:\n  Logger();\n  bool shouldPrintMessage(int timestamp, string message);\n};', """
A program sends messages with a time in seconds. To keep the log short, the same message may be printed at most once every 10 seconds: after it is printed at time t, it is refused until time t + 10.

shouldPrintMessage(timestamp, message) returns true if the message is printed now and false if it is refused. A refused message does not start a new wait. The times never decrease, and several messages may have the same time.""",
  '0 ≤ timestamp ≤ 10^9;1 ≤ message.length ≤ 30;Up to 10^4 calls', Logger, [('Logger',), ('shouldPrintMessage', 3, 'low fuel'), ('shouldPrintMessage', 5, 'door open'), ('shouldPrintMessage', 12, 'low fuel'), ('shouldPrintMessage', 13, 'low fuel')])
P(360, 'vector<int> sortTransformedArray(vector<int>& nums, int a, int b, int c);', """
nums is sorted in increasing order. Replace each number x with a · x² + b · x + c and return the results in increasing order. Can you do it in O(n) time, without sorting again?""", '1 ≤ nums.length ≤ 200;nums[i], a, b and c are from −100 to 100', 'nums a b c', lambda v, a, b, c: sorted(a * x * x + b * x + c for x in v), ([-3, 0, 1, 2], 1, 1, 0), ([-1, 4], -2, 0, 5))
def bomb(g):
    best = 0
    for i, r in enumerate(g):
        for j, v in enumerate(r):
            if v != '0': continue
            k = 0
            for dx, dy in ((0, 1), (1, 0), (0, -1), (-1, 0)):
                x, y = i, j
                while 0 <= x < len(g) and 0 <= y < len(r) and g[x][y] != 'W': k += g[x][y] == 'E'; x += dx; y += dy
            best = max(best, k)
    return best
P(361, 'int maxKilledEnemies(vector<vector<char>>& grid);', """
The grid is a map: "W" marks a wall, "E" an enemy and "0" an empty place. You have one bomb and may put it in an empty cell. It hits every enemy in the same row and the same column, but its blast stops at walls.

Return the greatest number of enemies that one bomb can hit.""", '1 ≤ m, n ≤ 500 for a grid with m rows and n columns', 'grid', bomb, ([['0', 'E', 'W', 'E'], ['E', '0', '0', 'E'], ['0', 'E', '0', '0']], Why('Row 1, column 1 (counting from 0) hits enemies on all four sides.')), ([['W', 'E']],))
class HitCounter:
    def __init__(s): s.h = []
    def hit(s, t): s.h.append(t)
    def getHits(s, t): return sum(t - 300 < x <= t for x in s.h)
D(362, 'class HitCounter {\npublic:\n  HitCounter();\n  void hit(int timestamp);\n  int getHits(int timestamp);\n};', """
Count the visits to a website during the last five minutes. Times are in seconds, and calls arrive in order of time.

- hit(timestamp) records one visit. Several visits can happen in the same second.
- getHits(timestamp) returns the number of visits in the last 300 seconds: those with a time greater than timestamp − 300, up to timestamp itself.""", '1 ≤ timestamp ≤ 2 × 10^9;Up to 300 calls', HitCounter, [('HitCounter',), ('hit', 10), ('hit', 10), ('hit', 200), ('getHits', 309), ('getHits', 310), ('getHits', 500)])
def leaves(a):
    out = []
    def go(n):
        if not n: return -1
        h = 1 + max(go(n.l), go(n.r))
        if h == len(out): out.append([])
        out[h].append(n.v); return h
    go(T(a)); return out
P(366, 'vector<vector<int>> findLeaves(TreeNode* root);', """
Collect all leaves of a binary tree and cut them off. Then do the same with the tree that is left, again and again, until nothing remains.

Return the values collected in each round, one list per round. Inside a round any order is accepted.""" + TREE, '1 to 100 nodes;−100 ≤ Node.val ≤ 100', 'root', leaves, ([8, 3, 5, 1, None, 7, 9],), ([4],))
P(369, 'ListNode* plusOne(ListNode* head);', """
A linked list holds the digits of a non-negative integer, one digit per node, with the most significant digit first. Add 1 to the number and return the head of the resulting list.""", '1 to 100 nodes;0 ≤ Node.val ≤ 9;No leading zero, except the number 0 itself', 'head', lambda d: [int(c) for c in str(int(''.join(map(str, d))) + 1)], ([4, 0, 9],), ([9, 9],))
def addr(n, u):
    a = [0] * n
    for i, j, x in u:
        for k in range(i, j + 1): a[k] += x
    return a
P(370, 'vector<int> getModifiedArray(int length, vector<vector<int>>& updates);', """
An array of the given length starts with zeros only. Each update [start, end, inc] adds inc to every element from index start to index end, both included. Return the array after all updates.""", '1 ≤ length ≤ 10^5;0 ≤ updates.length ≤ 10^4;0 ≤ start ≤ end < length;−1000 ≤ inc ≤ 1000', 'length updates', addr, (6, [[0, 3, 2], [2, 5, -1], [3, 3, 4]]), (2, []))
class PhoneDirectory:
    def __init__(s, n): s.f = list(range(n))
    def get(s): return s.f.pop(0) if s.f else -1
    def check(s, x): return x in s.f
    def release(s, x): x in s.f or s.f.append(x)
D(379, 'class PhoneDirectory {\npublic:\n  PhoneDirectory(int maxNumbers);\n  int get();\n  bool check(int number);\n  void release(int number);\n};', """
A phone company manages the numbers 0 to maxNumbers − 1. At first all of them are free.

- get() hands out any free number and returns it, or returns −1 if none is free.
- check(number) returns true if the number is free.
- release(number) makes the number free again. Releasing a free number changes nothing.

get may hand out the free numbers in any order, so your output can differ from the example.""", '1 ≤ maxNumbers ≤ 10^4;0 ≤ number < maxNumbers;Up to 2 × 10^4 calls', PhoneDirectory, [('PhoneDirectory', 2), ('get',), ('check', 0), ('check', 1), ('get',), ('get',), ('release', 1), ('get',)])

# ---------- 408 to 505 ----------
def vab(w, a):
    i = 0
    for t in re.findall(r'\d+|[a-z]', a):
        if t.isdigit():
            if t[0] == '0': return False
            i += int(t)
        elif i < len(w) and w[i] == t: i += 1
        else: return False
    return i == len(w)
P(408, 'bool validWordAbbreviation(string word, string abbr);', """
A word can be shortened by replacing blocks of letters with their lengths. The blocks are not empty, and two blocks never touch each other. The lengths are written without leading zeros.

Return true if abbr is such a short form of word.""", '1 ≤ word.length ≤ 20;1 ≤ abbr.length ≤ 10;word has lowercase letters, abbr has lowercase letters and digits;Numbers in abbr fit in a 32-bit integer', 'word abbr', vab, ('mountain', 'm5in'), ('mountain', 'mo04in', Why('04 has a leading zero.')), ('hill', 'h2t'))
def minab(t, d):
    forms = sorted(((sum(1 for _ in re.findall(r'\d+|[a-z]', a)), a) for a in abbrs(t)))
    return next(a for _, a in forms if not any(vab(w, a) for w in d))
P(411, 'string minAbbreviation(string target, vector<string>& dictionary);', """
A word can be shortened by replacing blocks of letters that do not touch each other with their lengths. The size of a short form is the number of letters that are left plus the number of replaced blocks. For example, "s3e" has size 3 and "s10n" also has size 3.

Find the smallest short form of target that is not a short form of any word in dictionary. If several have the smallest size, return any of them.""", '1 ≤ m ≤ 21, where m is the length of target;0 ≤ n ≤ 1000, where n is the size of the dictionary;If n > 0, then log2(n) + m ≤ 21;Words have 1 to 100 lowercase letters;target is not in the dictionary', 'target dictionary', minab, ('stone', ['shine', 'store'], Why('"5", "s4", "s3e" and other short forms also fit "shine" or "store".')), ('map', []))
def fit(s, rows, cols):
    i = n = 0
    for _ in range(rows):
        left = cols
        while left >= len(s[i]):
            left -= len(s[i]) + 1; i += 1
            if i == len(s): i = 0; n += 1
    return n
P(418, 'int wordsTyping(vector<string>& sentence, int rows, int cols);', """
A screen has the given number of rows and columns. The sentence, a list of words, is written on it again and again. The words stay in order, a word is never split between two rows, and one space separates two words in the same row.

Return how many times the complete sentence fits on the screen.""", '1 ≤ sentence.length ≤ 100;1 ≤ sentence[i].length ≤ 10;1 ≤ rows, cols ≤ 2 × 10^4', 'sentence rows cols', fit, (['we', 'climb'], 3, 11, Why('The rows are "we climb we", "climb we" and "climb we".')), (['long'], 2, 3))
def wsq(w): return all(j < len(w) and i < len(w[j]) and w[j][i] == c for i, r in enumerate(w) for j, c in enumerate(r))
P(422, 'bool validWordSquare(vector<string>& words);', """
Write the words below each other, one per row, all starting in the first column. They form a word square if, for every k, row k and column k read the same. The words may have different lengths.

Return true if they form a word square.""", '1 ≤ words.length ≤ 500;1 ≤ words[i].length ≤ 500;Lowercase letters only', 'words', wsq, (['top', 'ore', 'pet'],), (['abc', 'bd', 'c'],), (['no', 'at'],))
P(425, 'vector<vector<string>> wordSquares(vector<string>& words);', """
All given words are different and have the same length. A word square is a list of words, written below each other, in which row k and column k read the same for every k.

Build all word squares from the given words. A word may be used more than once in a square. Return the squares in any order.""", '1 ≤ words.length ≤ 1000;1 ≤ words[i].length ≤ 4;Lowercase letters only', 'words', lambda w: [list(p) for p in itertools.product(w, repeat=len(w[0])) if wsq(list(p))], (['top', 'ore', 'pet', 'oar'],), (['ab', 'ba', 'bb'],))
P(426, 'Node* treeToDoublyList(Node* root);', """
Turn a binary search tree into a sorted, circular, doubly linked list without creating new nodes. In the result, a node's left pointer leads to the next smaller value and its right pointer to the next larger value. The smallest and the largest node are linked to each other, which closes the circle.

Return a pointer to the node with the smallest value, or null for an empty tree. The output below lists the values you meet when you follow the right pointers once around.""" + TREE, '0 to 2000 nodes;−1000 ≤ Node.val ≤ 1000;All values are different', 'root', lambda a: inorder(T(a)), ([5, 2, 8, 1, 3],), ([],))
NARY = ' Such trees are written level by level: after the root and after each group of children comes null.'
P(428, 'string serialize(Node* root);\nNode* deserialize(string data);', """
In an n-ary tree, a node can have any number of children, and their order matters. Write serialize, which turns such a tree into a string, and deserialize, which rebuilds the same tree from that string alone. The format of the string is up to you.

Do not keep anything in global or static variables between the two calls. The output below is the tree that comes back.""" + NARY, '0 to 10^4 nodes;0 ≤ Node.val ≤ 10^4;The height of the tree is at most 1000', 'root', lambda a: a, ([6, None, 2, 9, 4, None, 7, None, None, 1, 3],), ([],))
P(431, 'TreeNode* encode(Node* root);\nNode* decode(TreeNode* root);', """
In an n-ary tree, a node can have any number of children, and their order matters. A binary tree node has only a left and a right child.

Write encode, which stores an n-ary tree in a binary tree, and decode, which gets that binary tree and rebuilds the original. How you store it is up to you. Do not keep anything in global or static variables between the calls. The output below is decode(encode(root)).""" + NARY, '0 to 10^4 nodes;0 ≤ Node.val ≤ 10^4;The height of the tree is at most 1000', 'root', lambda a: a, ([5, None, 8, 1, None, 3, 7],), ([],))
def tern(e):
    def go(i):
        if i + 1 < len(e) and e[i + 1] == '?':
            a, j = go(i + 2); b, k = go(j + 1); return (a if e[i] == 'T' else b), k
        return e[i], i + 1
    return go(0)[0]
P(439, 'string parseTernary(string expression);', """
The expression "c?x:y" has the value of x if c is T (true), and the value of y if c is F (false). x and y can be expressions of this kind themselves. They are grouped from right to left, as in C++: "F?1:T?2:3" means "F?1:(T?2:3)".

Work out the given expression. The result is a single digit, "T" or "F".""", '5 ≤ expression.length ≤ 10^4;It has only digits, T, F, ? and :;It is always valid, and every number has one digit', 'expression', tern, ('T?F?4:7:9',), ('F?1:T?2:3',))
def recon(nums, seqs):
    pairs = {p for s in seqs for p in itertools.pairwise(s)}; return all(p in pairs for p in itertools.pairwise(nums))
P(444, 'bool sequenceReconstruction(vector<int>& nums, vector<vector<int>>& sequences);', """
nums is an arrangement of the numbers 1 to n. Every list in sequences can be made from nums by deleting some numbers and keeping the order of the rest.

Look at the shortest lists that contain all the given sequences in this sense. Return true if nums is the only one of that length.""", '1 ≤ n ≤ 10^4;1 ≤ sequences.length ≤ 10^4;The lengths of all sequences add up to at most 10^5;All sequences are different', 'nums sequences', recon, ([3, 1, 2], [[3, 1], [1, 2]]), ([3, 1, 2], [[3, 1], [3, 2]], Why('[3, 2, 1] contains both sequences too.')), ([1, 2, 3], [[1, 3]], Why('[1, 3] is shorter.')))
def settle(t):
    b = collections.Counter()
    for a, c, x in t: b[a] += x; b[c] -= x
    v = tuple(x for x in b.values() if x)
    def go(v):
        v = v[next((i for i, x in enumerate(v) if x), len(v)):]
        if not v: return 0
        return 1 + min(go(v[1:i] + (v[i] + v[0],) + v[i + 1:]) for i in range(1, len(v)) if v[i] * v[0] < 0)
    return go(v)
P(465, 'int minTransfers(vector<vector<int>>& transactions);', """
A group of friends lent each other money. Each entry [from, to, amount] means that person from gave that amount to person to.

Now they want to settle everything. One payment moves any amount from one person to another. Return the smallest number of payments after which nobody owes anything.""", '1 ≤ transactions.length ≤ 8;0 ≤ from, to < 12, and from ≠ to;1 ≤ amount ≤ 100', 'transactions', settle, ([[0, 1, 6], [2, 1, 4]], Why('Person 1 pays 6 to person 0 and 4 to person 2.')), ([[0, 1, 5], [1, 2, 5], [2, 0, 5]], Why('All debts cancel out.')))
def convex(p):
    n = len(p); s = [(p[(i + 1) % n][0] - p[i][0]) * (p[(i + 2) % n][1] - p[i][1]) - (p[(i + 1) % n][1] - p[i][1]) * (p[(i + 2) % n][0] - p[i][0]) for i in range(n)]
    return all(x >= 0 for x in s) or all(x <= 0 for x in s)
P(469, 'bool isConvex(vector<vector<int>>& points);', """
points lists the corners of a polygon in the order in which its border connects them. The border closes from the last point back to the first and never crosses itself.

Return true if the polygon is convex, which means that it has no dent: no inner angle is larger than 180 degrees.""", '3 ≤ points.length ≤ 10^4;−10^4 ≤ x, y ≤ 10^4;All points are different', 'points', convex, ([[0, 0], [4, 0], [5, 3], [1, 4]],), ([[0, 0], [4, 0], [1, 1], [0, 4]], Why('The corner (1, 1) points inwards.')))
@functools.cache
def enc(s):
    best = s
    for i in range(1, len(s)): best = min(best, enc(s[:i]) + enc(s[i:]), key=len)
    for k in range(1, len(s)):
        if len(s) % k == 0 and s[:k] * (len(s) // k) == s: best = min(best, f'{len(s) // k}[{enc(s[:k])}]', key=len)
    return best
P(471, 'string encode(string s);', """
The notation k[text] stands for text written k times in a row, where k is a positive integer. The text inside the brackets may use the same notation again.

Return the shortest string that stands for s. Use the notation only where it makes the result shorter. If several results have the shortest length, return any of them.""", '1 ≤ s.length ≤ 150;Lowercase letters only', 's', enc, ('zzz', Why('"3[z]" would be longer.')), ('xyxyxyxyxyq',), ('aaaaaabaaaaaab',))
P(484, 'vector<int> findPermutation(string s);', """
The string s of length n − 1 describes an arrangement of the numbers 1 to n. The letter s[i] is "I" if the number at index i is smaller than the next one, and "D" if it is larger.

Several arrangements can fit. Return the one that comes first when they are compared number by number from the left.""", '1 ≤ s.length ≤ 10^5;Only the letters I and D', 's', lambda s: list(next(p for p in itertools.permutations(range(1, len(s) + 2)) if all((a < b) == (c == 'I') for a, b, c in zip(p, p[1:], s)))), ('IDD',), ('DID',))
P(487, 'int findMaxConsecutiveOnes(vector<int>& nums);', """
nums holds only zeros and ones. You may change at most one 0 into a 1. Return the length of the longest run of ones you can get.

Can you solve it when the numbers arrive one at a time and cannot all be stored?""", '1 ≤ nums.length ≤ 10^5;nums[i] is 0 or 1', 'nums', lambda a: max(j - i for i in range(len(a)) for j in range(i + 1, len(a) + 1) if a[i:j].count(0) < 2), ([1, 1, 0, 1, 0, 0, 1], Why('Change the first 0.')), ([0, 0],))
P(489, 'class Robot {  // given\npublic:\n  bool move();\n  void turnLeft();\n  void turnRight();\n  void clean();\n};\nvoid cleanRoom(Robot& robot);', """
A cleaning robot stands in a room that is laid out as a grid. Some cells are free and some are blocked. You control the robot, but you know neither the shape of the room nor the robot's position.

- move() goes one cell forward and returns true. If that cell is blocked or outside the room, the robot stays and move() returns false.
- turnLeft() and turnRight() turn the robot by 90 degrees on the spot.
- clean() cleans the cell under the robot.

Write cleanRoom so that every free cell gets cleaned. At the start the robot faces up. In the examples, 1 is a free cell, 0 is a blocked cell, and the robot starts at (row, col). Your function does not see these values. The output is the number of cells to clean.""", '1 ≤ m ≤ 100 and 1 ≤ n ≤ 200 for a room with m rows and n columns;The robot starts on a free cell;All free cells can be reached from there', 'room row col', lambda g, r, c: len(bfs(g, [(r, c)], 1)), ([[1, 1, 0], [0, 1, 1]], 0, 1), ([[1]], 0, 0))
def maze(g, s, hole=None):
    """Shortest (distance, path) to every stopping cell."""
    d, h = {}, [(0, '', tuple(s))]
    while h:
        k, p, c = heapq.heappop(h)
        if c in d: continue
        d[c] = (k, p)
        if c == hole: continue
        for n, dx, dy in (('d', 1, 0), ('l', 0, -1), ('r', 0, 1), ('u', -1, 0)):
            x, y = c; m = 0
            while 0 <= x + dx < len(g) and 0 <= y + dy < len(g[0]) and not g[x + dx][y + dy]:
                x += dx; y += dy; m += 1
                if (x, y) == hole: break
            if m: heapq.heappush(h, (k + m, p + n, (x, y)))
    return d
ROLL = """A ball lies in a maze, a grid in which 0 is free and 1 is a wall. The border of the maze is closed by walls as well. The ball rolls up, down, left or right, and it does not stop before it hits a wall. Then you may choose the next direction."""
MZ = '1 ≤ m, n ≤ 100 for a maze with m rows and n columns;Both cells are free and different from each other;The maze has at least two free cells'
G = [[0, 0, 1, 0], [0, 0, 0, 0], [1, 0, 0, 1]]
P(490, 'bool hasPath(vector<vector<int>>& maze, vector<int>& start, vector<int>& destination);', ROLL + """

Return true if the ball can come to rest on the destination cell. Rolling over it is not enough. Cells are given as [row, column].""", MZ, 'maze start destination', lambda g, s, t: tuple(t) in maze(g, s), (G, [0, 0], [2, 1]), (G, [0, 0], [1, 1], Why('The ball rolls over this cell but never stops there.')))
P(505, 'int shortestDistance(vector<vector<int>>& maze, vector<int>& start, vector<int>& destination);', ROLL + """

The length of a route is the number of cells the ball moves, without its start cell. Return the length of the shortest route after which the ball rests on the destination cell, or −1 if there is none. Cells are given as [row, column].""", MZ, 'maze start destination', lambda g, s, t: maze(g, s).get(tuple(t), (-1,))[0], (G, [0, 0], [2, 1]), (G, [0, 0], [1, 1]))
P(499, 'string findShortestWay(vector<vector<int>>& maze, vector<int>& ball, vector<int>& hole);', ROLL + """

This maze also has a hole. The ball drops into it as soon as it rolls over it.

Find the route on which the ball moves over the fewest cells before it drops, and return it as a string of directions: "u", "d", "l" and "r". If several routes are equally short, return the one that comes first in alphabetical order. If the ball cannot reach the hole, return "impossible". Cells are given as [row, column].""", MZ, 'maze ball hole', lambda g, s, t: maze(g, s, tuple(t)).get(tuple(t), (0, 'impossible'))[1], (G, [0, 0], [1, 2]), (G, [0, 3], [0, 1]), ([[0, 1, 0]], [0, 0], [0, 2]))

if __name__ == '__main__':
    path = Path(__file__).resolve().parent.parent / 'data' / 'leetcode-statements.json'
    path.write_text(json.dumps(OUT, ensure_ascii=False, indent=1) + '\n', encoding='utf-8', newline='\n')
    print(f'{len(OUT)} statements written to {path}')
