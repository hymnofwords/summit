/**
 * Creates the static test/fixtures/learn-mini/ fixture tree (LEARN-ARCHITECTURE §8.4)
 * with exact SHA-256 stress hashes and valid catalog/ladder/book references.
 * Also exports helpers to clone & mutate learn-mini into every broken fixture rule (§18).
 */

import { createHash } from 'node:crypto';
import { cpSync, existsSync, mkdirSync, readFileSync, writeFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const ROOT = path.resolve(__dirname, '../..');
const MINI_DIR = path.join(ROOT, 'test', 'fixtures', 'learn-mini');

function writeFile(rel, content) {
  const full = path.join(MINI_DIR, rel);
  mkdirSync(path.dirname(full), { recursive: true });
  writeFileSync(full, content, 'utf8');
}

function sha(text) {
  return createHash('sha256').update(text).digest('hex');
}

export function generateLearnMiniFixture() {
  // Reuse real learn/books.json so all 25 real book codes & page counts work identically
  const localBooks = path.join(ROOT, 'learn', 'books.json');
  const realBooks = readFileSync(existsSync(localBooks) ? localBooks : path.join(ROOT, 'learn', 'books.public.json'), 'utf8');
  writeFile('books.json', realBooks);

  writeFile('redirects.json', JSON.stringify({
    'DS-08.99': 'DS-08.01'
  }, null, 2) + '\n');

  // --- CODE FOLDER for DS-08 ---
  const teachCpp = `#include <bits/stdc++.h>
using namespace std;

// [region build]
struct SegTree {
    int n;
    vector<long long> t;
    SegTree(const vector<long long>& a) : n((int)a.size()), t(4 * n, 0) {
        build(1, 0, n - 1, a);
    }
    void build(int v, int l, int r, const vector<long long>& a) {
        if (l == r) { t[v] = a[l]; return; }
        int m = (l + r) / 2;
        build(2 * v, l, m, a);
        build(2 * v + 1, m + 1, r, a);
        t[v] = t[2 * v] + t[2 * v + 1];
    }
};
// [endregion]

int main() {
    vector<long long> a = {3, 1, 4, 1, 5};
    SegTree st(a);
    cout << st.t[1] << '\\n';
    return 0;
}
`;

  const contestCpp = `#include <bits/stdc++.h>
using namespace std;
int main() {
    int n = 5;
    cout << n << '\\n';
    return 0;
}
`;

  const traceMd = `| Node | Range | Value |
|---:|:---:|---:|
| 1 | [0, 3] | 10 |
| 2 | [0, 1] | 4 |
| 3 | [2, 3] | 6 |
`;

  writeFile('code/DS-08/segtree.teach.cpp', teachCpp);
  writeFile('code/DS-08/segtree.contest.cpp', contestCpp);
  writeFile('code/DS-08/segtree.trace.md', traceMd);
  writeFile('code/DS-08/stress.txt', [
    'result: PASS',
    'tests: 1000',
    'edgeCases: 14',
    'seed: 20261217',
    'compiler: g++ 15.2.0',
    'flags: -std=c++20 -O1 -g -Wall -Wextra -Wshadow -Werror',
    `files: teach=sha256:${sha(teachCpp)} contest=sha256:${sha(contestCpp)}`,
    'testedAt: 2026-12-17T12:00:00Z'
  ].join('\n') + '\n');

  // --- ARTICLE 1: CON-01 (L0 root, 2 sections) ---
  writeFile('articles/con/CON-01-judges/article.json', JSON.stringify({
    id: 'CON-01',
    title: 'How online judges work',
    aliases: ['judges', 'verdicts', 'online judge'],
    summaryLine: 'Understand input, output, limits, and verdicts before submitting.',
    status: 'done',
    version: 1,
    updated: '2026-12-17',
    hard: false,
    prereqs: [],
    cfTags: ['implementation'],
    ladderBlocks: [1],
    modules: ['A01'],
    sources: [
      { book: 'CPH', section: 'Input and output', pages: [13, 15], role: 'required', note: 'Clear overview of fast I/O' },
      { book: 'TOUR', chapter: 'OEBPS/xhtml/ch01.xhtml', section: '1 The Basics', role: 'also', note: 'Language foundations' }
    ],
    exercises: [{ book: 'CLRS', ref: '1.1-1', page: 30 }],
    practice: [{ id: 'CSES:1068', order: 1 }],
    external: [{ title: 'Codeforces Guide', url: 'https://codeforces.com/blog/entry/1' }],
    related: ['SRC-03'],
    sectionOrder: null
  }, null, 2) + '\n');

  writeFile('articles/con/CON-01-judges/article.md', `## The 60-second version
An online judge compiles your C++20 program and runs it on hidden test files with strict time and memory limits.

## Use this when
- You are compiling your very first solution.
- You want to decode AC, WA, TLE, MLE, and RE verdicts.

## When you're stuck on a problem like this
- Did you test on the smallest valid input $n = 1$?
- Did you flush output on interactive tasks?

## Cheat card
Always read constraints first: $10^8$ simple operations fit comfortably inside 1 second.
`);

  writeFile('articles/con/CON-01-judges/01-io-and-verdicts.md', `---
id: CON-01.01
title: Input, output and verdicts
level: L0
hard: false
prereqs: []
cues: ["getting WA on sample", "fast IO", "TLE on reading input"]
---
> [!story]
> Your program prints the right answer on your screen, yet the judge says Wrong Answer.

### Reading standard input
Use standard input and output without extra prompts. See [[book:CPH:13|CPH p. 13]] for details.

\`\`\`input
3
1 2 3
\`\`\`

\`\`\`output
6
\`\`\`
`);

  writeFile('articles/con/CON-01-judges/02-limits-and-complexity.md', `---
id: CON-01.02
title: Reading time and memory limits
level: L0
hard: false
prereqs: [CON-01.01]
cues: ["time limit 1 second", "256 MB memory"]
---
> [!why]
> Comparing your operation count against $10^8$ prevents wasted coding before you write a line.

### Estimating operations
When $n \\le 2 \\cdot 10^5$, an $O(n \\log n)$ algorithm takes around $3.5 \\cdot 10^6$ steps. Check [[IDX-constraints]] for the full table.
`);

  // --- ARTICLE 2: SRC-03 (L2 + L3, 3 sections, reachable from CON-01) ---
  writeFile('articles/src/SRC-03-binary-search/article.json', JSON.stringify({
    id: 'SRC-03',
    title: 'Binary search',
    aliases: ['bsearch', 'bisect', 'binary search on answer'],
    summaryLine: 'Halve a monotone search space in O(log n) queries.',
    status: 'done',
    version: 1,
    updated: '2026-12-17',
    hard: false,
    prereqs: ['CON-01'],
    cfTags: ['binary search'],
    ladderBlocks: [28],
    modules: ['B08'],
    sources: [
      { book: 'CPH', section: 'Binary search', pages: [41, 43], role: 'required', note: 'Two classic implementations' },
      { book: 'PEARLS', section: 'Writing Correct Programs', pages: [46, 57], role: 'also', note: 'Invariant discipline' }
    ],
    exercises: [],
    practice: [{ id: 'CSES:1620', order: 1 }],
    external: [{ title: 'USACO Guide: Binary Search', url: 'https://usaco.guide/silver/binary-search' }],
    related: ['DS-08'],
    sectionOrder: null
  }, null, 2) + '\n');

  writeFile('articles/src/SRC-03-binary-search/article.md', `## The 60-second version
Whenever a predicate switches from false to true exactly once, maintain an invariant bracket $[lo, hi]$ and halve it each step.

## Use this when
- The problem asks to **minimise the maximum** or **maximise the minimum**.
- You can test whether an answer $x$ is feasible in $O(n)$.

## When you're stuck on a problem like this
- Does feasibility stay true for every value larger than a valid $x$?
- Could \`lo + hi\` overflow a 32-bit integer?

## Cheat card
Keep \`ok(lo) == false\` and \`ok(hi) == true\`. Loop while \`hi - lo > 1\`.
`);

  writeFile('articles/src/SRC-03-binary-search/01-sorted-array.md', `---
id: SRC-03.01
title: Searching a sorted array
level: L2
hard: false
prereqs: [CON-01.02]
cues: ["sorted array lookup", "lower_bound"]
---
> [!picture]
> Looking up a word in a paper dictionary by opening the middle page.

### The bracket invariant
We keep \`lo\` strictly before the boundary and \`hi\` at or after it, requiring at most $\\lceil \\log_2 n \\rceil$ steps.
`);

  writeFile('articles/src/SRC-03-binary-search/02-search-on-answer.md', `---
id: SRC-03.02
title: Binary search on the answer
level: L3
hard: false
prereqs: [SRC-03.01]
cues: ["minimise the maximum", "yes/no gets easier as X grows"]
---
> [!watch]
> Always check both ends of the bracket before starting the loop.

### Monotone feasibility
If $f(x) \\implies f(x+1)$, then the smallest valid $x$ lies in $[L, R]$ and is found in $O(\\log(R - L))$ calls to $f$.

<details class="answer">
<summary>Check yourself: how many iterations for a range of $10^{18}$?</summary>
At most 60 iterations because $2^{60} > 10^{18}$.
</details>
`);

  writeFile('articles/src/SRC-03-binary-search/03-parallel-bs.md', `---
id: SRC-03.03
title: Parallel binary search
level: L6
hard: true
prereqs: [SRC-03.02]
cues: ["many queries each needing binary search", "offline time queries"]
---
> [!hard]
> Run all $q$ binary searches level by level while sweeping updates once per level.

### Total work across levels
Each of the $\\lceil \\log_2 m \\rceil$ rounds processes every update once, giving $O((m + q) \\log m)$.
`);

  // --- ARTICLE 3: DS-08 (L4 + L6, 3 sections, code, trace, SVG, frames, reachable from SRC-03) ---
  writeFile('articles/ds/DS-08-segment-tree-1/article.json', JSON.stringify({
    id: 'DS-08',
    title: 'Segment tree I',
    aliases: ['segtree', 'segment tree', 'range tree'],
    summaryLine: 'Answer range queries and point updates in O(log n).',
    status: 'done',
    version: 1,
    updated: '2026-12-17',
    hard: false,
    prereqs: ['SRC-03'],
    cfTags: ['data structures'],
    ladderBlocks: [65],
    modules: ['D04'],
    sources: [
      { book: 'CPH', section: 'Segment tree', pages: [98, 101], role: 'required', note: 'Compact bottom-up version' },
      { book: 'CLRS', section: 'Augmenting Data Structures', pages: [478, 485], role: 'also', note: 'Formal invariants' }
    ],
    exercises: [{ book: 'CLRS', ref: '17.1-3', page: 640 }],
    practice: [{ id: 'CSES:1648', order: 1 }, { id: 'CSES:1649', order: 2 }],
    external: [{ title: 'cp-algorithms: Segment Tree', url: 'https://cp-algorithms.com/data_structures/segment_tree.html' }],
    related: ['SRC-03'],
    sectionOrder: null
  }, null, 2) + '\n');

  writeFile('articles/ds/DS-08-segment-tree-1/article.md', `## The 60-second version
A segment tree stores precomputed answers for dyadic intervals in a binary tree of size $4n$, giving $O(\\log n)$ point updates and range queries.

## Use this when
- You have point updates and range sum, min, max, or gcd queries with $q \\le 2 \\cdot 10^5$.
- Prefix sums fail because elements change.

## When you're stuck on a problem like this
- Is your combine operation associative?
- Did you return the identity element on disjoint ranges?

## Cheat card
Build in $O(n)$, update in $O(\\log n)$, query in $O(\\log n)$ visiting at most $4 \\log_2 n$ nodes.
`);

  writeFile('articles/ds/DS-08-segment-tree-1/img/tree.svg', `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 240 120">
  <defs><marker id="arr" viewBox="0 0 10 10" refX="5" refY="5" markerWidth="6" markerHeight="6"><path d="M 0 0 L 10 5 L 0 10 z" fill="var(--dg-edge)"/></marker></defs>
  <line x1="120" y1="24" x2="60" y2="80" stroke="var(--dg-edge)" marker-end="url(#arr)"/>
  <line x1="120" y1="24" x2="180" y2="80" stroke="var(--dg-edge)" marker-end="url(#arr)"/>
  <circle id="root" cx="120" cy="24" r="16" fill="var(--dg-node)"/>
  <circle id="left" cx="60" cy="80" r="16" fill="var(--dg-node)"/>
  <circle id="right" cx="180" cy="80" r="16" fill="var(--dg-node)"/>
  <text x="120" y="29" text-anchor="middle">10</text>
</svg>
`);

  writeFile('articles/ds/DS-08-segment-tree-1/img/build-f01.svg', `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 160 60"><rect id="box" x="10" y="10" width="140" height="40" fill="var(--dg-node)"/><text x="80" y="35" text-anchor="middle">Frame 1</text></svg>`);
  writeFile('articles/ds/DS-08-segment-tree-1/img/build-f02.svg', `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 160 60"><rect id="box" x="10" y="10" width="140" height="40" fill="var(--dg-node)"/><text x="80" y="35" text-anchor="middle">Frame 2</text></svg>`);

  writeFile('articles/ds/DS-08-segment-tree-1/01-building-the-tree.md', `---
id: DS-08.01
title: Building the tree
level: L4
hard: false
prereqs: [SRC-03.01]
cues: ["range sum with point updates", "q <= 2e5"]
---
> [!story]
> Recomputing a prefix sum array after every single update costs $O(nq)$, which times out immediately.

### The picture: a company org chart
Each manager holds the sum of the two managers below them. See [[book:CPH:98]] and [[SRC-03.01]].

![Segment tree layout](img/tree.svg)

{{frames: img/build-f*.svg | Step-by-step build}}

### Recursive build in C++20
{{code: DS-08/segtree.teach.cpp region=build}}

### Hand trace table
{{trace: DS-08/segtree.trace.md}}
`);

  writeFile('articles/ds/DS-08-segment-tree-1/02-range-queries.md', `---
id: DS-08.02
title: Answering range queries
level: L4
hard: false
prereqs: [DS-08.01]
cues: ["range sum query", "range minimum query"]
---
> [!why]
> Any interval $[l, r]$ decomposes into at most $2 \\lceil \\log_2 n \\rceil$ tree nodes.

### Complexity proof
$$\\sum_{k=0}^{\\lceil \\log_2 n \\rceil} 2 = O(\\log n)$$

Also link via redirect: [[DS-08.99|Building section via redirect]].
`);

  writeFile('articles/ds/DS-08-segment-tree-1/03-beats-preview.md', `---
id: DS-08.03
title: Lazy tags and advanced nodes
level: L6
hard: true
prereqs: [DS-08.02]
cues: ["range add and range sum", "lazy propagation"]
---
> [!hard]
> Push deferred updates downward only when descending into children.

### Storing lazy tags
Keep \`lazy[v]\` alongside \`t[v]\` so range updates remain $O(\\log n)$.
`);

  // --- ARTICLE 4 (DRAFT, for testing showDrafts toggle in draft mode vs strict exclusion) ---
  writeFile('articles/dp/DP-01-intro/article.json', JSON.stringify({
    id: 'DP-01',
    title: 'Dynamic programming I',
    aliases: ['dp', 'memoization'],
    summaryLine: 'Draft article for testing unfinished toggle.',
    status: 'draft',
    version: 1,
    updated: '2026-12-17',
    hard: false,
    prereqs: ['CON-01'],
    cfTags: ['dp'],
    ladderBlocks: [48],
    modules: ['C03'],
    sources: [{ book: 'CPH', section: 'Dynamic programming', pages: [75, 82], role: 'required', note: 'Core intro' }],
    exercises: [],
    practice: [{ id: 'CSES:1633', order: 1 }],
    external: [],
    related: ['SRC-03'],
    sectionOrder: null
  }, null, 2) + '\n');

  writeFile('articles/dp/DP-01-intro/article.md', `## The 60-second version
Save answers to overlapping subproblems instead of recomputing them.

## Use this when
- Counting ways or minimising cost over sequential decisions.

## When you're stuck on a problem like this
- What is the smallest information needed to make the next decision?

## Cheat card
Define state, base case, transition, and evaluation order.
`);

  writeFile('articles/dp/DP-01-intro/01-states.md', `---
id: DP-01.01
title: States and transitions
level: L3
hard: false
prereqs: [CON-01.02]
cues: ["counting ways", "minimum coins"]
---
### Writing the state clearly
Write what \`dp[i]\` means in plain English before coding any loop.
`);

  // --- SHELVES: REF-01 (contest_path=true) & REF-15 (contest_path=false, beyond contests) ---
  writeFile('shelves/REF-01-notation/shelf.json', JSON.stringify({
    id: 'REF-01',
    title: 'Shared notation and conventions',
    contestPath: true,
    order: 1
  }, null, 2) + '\n');

  writeFile('shelves/REF-01-notation/001-intervals.md', `---
id: REF-01.001
title: Interval notation
level: L0
cues: ["half-open interval", "[l, r)"]
---
### Closed vs half-open intervals
We write $[l, r]$ for closed intervals and $[l, r)$ for half-open intervals.
`);

  writeFile('shelves/REF-01-notation/002-complexity.md', `---
id: REF-01.002
title: Big-O conventions
level: L1
cues: ["asymptotic notation", "big O"]
---
### Standard shorthand
In complexity expressions, $\\log n$ means $\\log_2 n$ unless stated otherwise.
`);

  writeFile('shelves/REF-15-beyond/shelf.json', JSON.stringify({
    id: 'REF-15',
    title: 'Beyond contests (deep theory)',
    contestPath: false,
    order: 15
  }, null, 2) + '\n');

  writeFile('shelves/REF-15-beyond/001-simplex.md', `---
id: REF-15.001
title: Simplex method overview
level: L8
book: CLRS
pages: [850, 860]
cues: ["linear programming", "simplex pivot"]
---
### Linear programming pivots
The simplex algorithm walks vertices of a convex polytope; see [[book:CLRS:850]].
`);

  // --- INDEX FILES ---
  writeFile('index/constraints.json', JSON.stringify([
    { bound: 'n <= 20', complexity: 'O(2^n * n)', techniques: ['SRC-03.01'], sources: ['CPH:30'] },
    { bound: 'n <= 2e5', complexity: 'O(n log n)', techniques: ['SRC-03.02', 'DS-08.01'], sources: ['CPH:30', 'GCP:47'] }
  ], null, 2) + '\n');

  writeFile('index/symptoms.json', JSON.stringify([
    { phrase: 'Answer is yes/no and gets easier as X grows', targets: ['SRC-03.02'] },
    { phrase: 'Point updates and range sum queries', targets: ['DS-08.01', 'DS-08.02'] }
  ], null, 2) + '\n');

  writeFile('index/stuck-ladder.md', `## When you are stuck
1. Re-read the statement and constraints slowly.
2. Test small hand examples ($n = 1, 2, 3$).
3. Check the [[IDX-constraints]] table and [[IDX-symptoms]] index.
`);

  writeFile('index/checklists/L0.json', JSON.stringify([
    { section: 'CON-01.01', text: 'Read standard input and decode all judge verdicts' },
    { section: 'CON-01.02', text: 'Estimate operation counts from time limits' }
  ], null, 2) + '\n');

  writeFile('index/checklists/L4.json', JSON.stringify([
    { section: 'DS-08.01', text: 'Build a segment tree for range sums' },
    { section: 'DS-08.02', text: 'Answer range queries in O(log n)' }
  ], null, 2) + '\n');

  writeFile('index/synonyms.json', JSON.stringify([
    ['bisection', 'binary search'],
    ['rsq', 'range sum query']
  ], null, 2) + '\n');

  // --- COVERAGE CSVs ---
  writeFile('coverage/ladder.csv', [
    'day,learnText,sectionIds',
    '1,Install compiler and understand judges,CON-01.01;CON-01.02',
    '2,Practice binary search basics,SRC-03.01',
    '3,Build a segment tree,DS-08.01;DS-08.02'
  ].join('\n') + '\n');

  writeFile('coverage/modules.csv', [
    'moduleId,articleIds,sectionIds',
    'A01,CON-01,CON-01.01;CON-01.02',
    'B08,SRC-03,SRC-03.01;SRC-03.02',
    'D04,DS-08,DS-08.01;DS-08.02'
  ].join('\n') + '\n');

  writeFile('coverage/books.csv', [
    'bookCode,bookmarkTitle,pdfPage,target',
    'CPH,Input and output,13,CON-01.01',
    'CPH,Binary search,41,SRC-03.01',
    'CPH,Segment tree,98,DS-08.01',
    'CLRS,Simplex method,850,REF-15.001',
    'CPH,Preface,1,NONCONCEPT:preface'
  ].join('\n') + '\n');

  writeFile('coverage/cf-tags.csv', [
    'cfTag,targetIds',
    'binary search,SRC-03.01;SRC-03.02',
    'data structures,DS-08.01;DS-08.02',
    'implementation,CON-01.01'
  ].join('\n') + '\n');

  writeFile('coverage/cses.csv', [
    'csesSection,targetIds',
    'Introductory Problems,CON-01.01',
    'Sorting and Searching,SRC-03.01;SRC-03.02',
    'Range Queries,DS-08.01;DS-08.02'
  ].join('\n') + '\n');

  writeFile('coverage/acl.csv', [
    'aclModule,targetIds',
    'segtree,DS-08.01;DS-08.02'
  ].join('\n') + '\n');

  return MINI_DIR;
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const dir = generateLearnMiniFixture();
  console.log(`Generated learn-mini fixture at ${dir}`);
}
