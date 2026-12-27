"""Writes data/problem-links.db: for every problem in the library, the Learn sections that teach what it needs.

Evidence, strongest first:
  1. links made by hand: cses-links.txt, and the practice ladders of the Learn articles;
  2. the problem's own tags;
  3. its editorial, when the offline library has one;
  4. its statement: telling phrases, and a model trained on the tagged Codeforces problems;
  5. its title: a telling phrase, or a tagged problem with the same title on another site;
  6. a model's guess from the title, when there is nothing else (marked 'guess').
Among the articles on a topic, the one nearest the problem's difficulty wins.

Needs Python with scikit-learn, data/catalog.db, data/learn.db and the offline statement library.
Run again after either database changes:  python scripts/build-problem-links.py
"""
import html, logging, os, re, sqlite3, sys, warnings
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LIBRARY = Path(os.environ.get('SUMMIT_LIBRARY_DIR') or ROOT.parent / 'Summit Library' / 'Collection')
OUT = ROOT / 'data' / 'problem-links.db'
MOST = 4  # links per problem

# Broad topics: the Codeforces tag names. The article is picked by difficulty.
# The number says how much the tag tells you: "math" alone says little, "2-sat" says everything.
BROAD = {
    'implementation': (0.42, 'LNG-06 LNG-07 LNG-08 ADH-02'),
    'math': (0.50, 'MTH-01 NT-01 MTH-03 MTH-04'),
    'brute force': (0.50, 'LNG-08 SRC-01 SRC-07'),
    'greedy': (0.62, 'GRD-01 GRD-02 ADH-06 GRD-03'),
    'constructive algorithms': (0.60, 'ADH-03 ADH-04 ADH-06 ADH-08 ADH-10 ADH-11 ADH-12'),
    'sortings': (0.58, 'LNG-15 GRD-01 SRT-02'),
    'data structures': (0.66, 'LNG-10 DS-01 DS-03 LNG-18 DS-08 DS-10 DS-14 DS-19'),
    'dp': (0.80, 'DP-01 DP-02 DP-07 DP-10 DP-11'),
    'graphs': (0.62, 'GR-01 GR-03 GR-14'),
    'dfs and similar': (0.72, 'GR-02 GR-03 GR-07'),
    'trees': (0.78, 'TR-01 TR-02 TR-05 TR-09 TR-10'),
    'strings': (0.66, 'LNG-11 STR-01 STR-02 STR-03 STR-05 STR-06'),
    'number theory': (0.78, 'NT-01 NT-02 NT-04 NT-05 NT-06 NT-07 NT-08'),
    'combinatorics': (0.80, 'CMB-01 CMB-02 CMB-04 CMB-05 CMB-07'),
    'geometry': (0.85, 'GEO-01 GEO-02 GEO-03 GEO-04'),
    'probabilities': (0.85, 'PRB-01 DP-06 PRB-02 PRB-04 PRB-05'),
    'bitmasks': (0.78, 'BITS-01 BITS-02 BITS-03 DP-04 ALG-03'),
    'binary search': (0.80, 'SRC-03 SRC-05 DS-14'),
    'two pointers': (0.80, 'SRC-02 SRC-06'),
    'dsu': (0.86, 'DS-06'),
    'shortest paths': (0.86, 'GR-04 GR-12'),
    'divide and conquer': (0.76, 'SRT-01 SRC-10'),
    'hashing': (0.80, 'STR-02 PRB-03'),
    'games': (0.86, 'GAM-01 GAM-02 PRB-05'),
    'flows': (0.90, 'GR-10 GR-13'),
    'graph matchings': (0.90, 'GR-10 GR-13'),
    'interactive': (0.88, 'ADH-05 ADH-09 ADH-13'),
    'matrices': (0.86, 'ALG-01 ALG-06'),
    'string suffix structures': (0.90, 'STR-04 STR-05 STR-06'),
    'fft': (0.92, 'ALG-04 ALG-05'),
    'ternary search': (0.90, 'SRC-08'),
    'expression parsing': (0.92, 'ADH-07'),
    'meet-in-the-middle': (0.92, 'SRC-09'),
    '2-sat': (0.95, 'GR-11'),
    'chinese remainder theorem': (0.95, 'NT-05'),
    'schedules': (0.70, 'GRD-02 SRT-02'),
    'recursion': (0.75, 'LNG-16 SRC-04'),
    'matroids': (0.90, 'RARE-04'),
    'prefix sums': (0.82, 'DS-02 DS-05'),
}

# Other sites' names for the same broad topics.
SAME = {
    'dynamic programming': 'dp', 'memoization': 'dp', 'graph theory': 'graphs', 'graph': 'graphs', 'string': 'strings',
    'string algorithms': 'strings', 'sorting': 'sortings', 'simple math': 'math', 'intermediate math': 'number theory',
    'advanced math': 'number theory', 'greedy algorithms': 'greedy', 'depth-first search': 'dfs and similar', 'tree': 'trees',
    'simulation': 'implementation', 'enumeration': 'brute force', 'ad hoc': 'constructive algorithms', 'constructive': 'constructive algorithms',
    'brainteaser': 'constructive algorithms', 'union-find': 'dsu', 'game theory': 'games', 'shortest path': 'shortest paths',
    'prefix sum': 'prefix sums', 'bitmask': 'bitmasks', 'array': 'implementation', 'hash function': 'hashing', 'probability and statistics': 'probabilities',
    'design': 'data structures', 'project euler': 'math',
}

# What a series says about its problems.
SERIES = {
    ('AtCoder', 'Educational DP'): 'dp', ('Library Checker', 'graph'): 'graphs', ('Library Checker', 'tree'): 'trees',
    ('Library Checker', 'data_structure'): 'data structures', ('Library Checker', 'number_theory'): 'number theory',
    ('Library Checker', 'geo'): 'geometry', ('Library Checker', 'string'): 'strings', ('Library Checker', 'polynomial'): 'fft',
    ('Library Checker', 'convolution'): 'fft', ('Library Checker', 'linear_algebra'): 'matrices', ('Library Checker', 'enumerative_combinatorics'): 'combinatorics',
}

# Exact techniques. (Learn section, broad topics it belongs to, tags of other sites that name it, phrases).
# The last field says where a phrase counts: every phrase counts in a title and an editorial, 's' also in a statement.
FINE = [
    ('DB-01.02', '', 'database', r'\bsql\b', ''),
    ('LNG-03.01', 'implementation', '', r'hello,? world', ''),
    ('LNG-16.03', 'math', '', r'\bfactorials?\b|\bfibonacci\b|階乗', ''),
    ('SRT-01.01', 'sortings', '', r'\bbubble sort|\binsertion sort', 's'),
    ('SRT-01.03', 'sortings|divide and conquer', 'merge sort', r'\bmerge sort', ''),
    ('SRT-01.05', 'sortings', 'counting sort|radix sort|bucket sort', r'\bcounting sort|\bradix sort|\bbucket sort', ''),
    ('SRT-02.04', 'sortings|data structures', '', r'coordinate compress|compress (?:the )?(?:coordinates|values)|座標圧縮', ''),
    ('SRT-02.05', 'sortings|data structures', 'intervals|line sweep', r'sweep[- ]?line|line sweep|scan[- ]?line|\bsweeping\b', ''),
    ('SRT-03.01', 'sortings', 'quickselect', r'quick ?select|nth_element', ''),
    ('DS-01.01', 'data structures|implementation', 'counting', r'\bfrequency (?:array|table)|\bcounting array|バケット', ''),
    ('DS-01.02', 'data structures', 'hash table', r'\bhash ?(?:map|table)', ''),
    ('DS-02.01', 'data structures|implementation|prefix sums', 'prefix sums', r'\bprefix[- ]sums?|\bpartial sums|\bcumulative sums?|累積和', ''),
    ('DS-02.03', 'data structures|prefix sums', 'difference array', r'\bdifference array', ''),
    ('DS-02.04', 'dp|greedy', "kadane's algorithm", r"\bkadane|maximum (?:sum )?sub-?array\b|maximum sub-?array sum|max(?:imum)? contiguous sum", 's'),
    ('DS-05.01', 'data structures|dp', '', r'2d prefix sums?|two[- ]dimensional prefix', ''),
    ('DS-03.01', 'data structures', 'stack|queue', r'\bstacks?\b|\bqueue\b|\bdeque\b', ''),
    ('DS-03.02', 'data structures|strings', '', r'\bbalanced (?:brackets?|parenthes)|\bbracket sequence|\bparenthes[ei]s\b|\bbrackets?\b|括弧', 's'),
    ('DS-12.01', 'data structures', 'monotonic stack', r'\bmonoton(?:ic|e|ous) stack|next (?:greater|smaller)', ''),
    ('DS-12.03', 'data structures|two pointers', 'monotonic queue', r'\bmonoton(?:ic|e|ous) (?:queue|deque)|sliding window (?:minimum|maximum)', 's'),
    ('DS-12.02', 'data structures|dp', '', r'largest rectangle|histogram', 's'),
    ('GRD-02.03', 'greedy|data structures', 'heap (priority queue)|heap', r'\bpriority[_ ]queue|\bheaps?\b|優先度付きキュー', ''),
    ('GRD-02.04', 'greedy', '', r'\bhuffman', 's'),
    ('GRD-02.01', 'greedy|sortings', '', r'activity selection|interval scheduling|区間スケジューリング', ''),
    ('GRD-02.02', 'greedy', '', r'exchange argument', ''),
    ('DS-04.05', 'data structures', 'linked list', r'\blinked[- ]list', 's'),
    ('DS-04.03', 'data structures|trees', 'binary search tree', r'\bbinary search tree|\bbst\b', 's'),
    ('DS-15.03', 'data structures', 'ordered set', r'\border(?:ed)? statistics? tree|\bpb_ds|\bordered[_ ]set', ''),
    ('DS-15.02', 'data structures', 'treap', r'\btreaps?\b|\bsplay\b|implicit key', ''),
    ('DS-06.01', 'dsu|graphs', '', r'\bdsu\b|\bdisjoint[- ]set|\bunion[- ]?find', ''),
    ('DS-14.03', 'dsu|data structures|graphs', '', r'offline dynamic connectivity|\bdynamic connectivity', 's'),
    ('DS-14.04', 'binary search|data structures', '', r'parallel binary search', ''),
    ('DS-07.02', 'data structures', 'binary indexed tree', r'\bfenwick|\bbinary indexed tree', ''),
    ('DS-07.01', 'data structures', '', r'\bsparse table|\brange minimum quer|\brmq\b|static range', ''),
    ('DS-07.03', 'data structures|sortings', '', r'\binversions?\b|転倒数', 's'),
    ('DS-08.01', 'data structures', 'segment tree', r'\bsegment tree|point (?:add|set|update) range|range sum quer', ''),
    ('DS-09.02', 'data structures', '', r'\blazy (?:propagation|segment)|range (?:add|affine|update)', ''),
    ('DS-17.01', 'data structures', '', r'segment tree beats|range chmin', ''),
    ('DS-17.05', 'data structures|trees', '', r'merging segment trees|segment tree merg|small to large segment', ''),
    ('DS-11.01', 'data structures', '', r'\bsqrt[- ]?decomposition|\bsquare[- ]root decomposition|\bsqrt[- ]decomp', ''),
    ('DS-11.04', 'data structures', '', r"\bmo['’]?s? algorithm", ''),
    ('DS-13.01', 'data structures', '', r'\bpersistent\b', ''),
    ('DS-13.02', 'data structures', '', r'k-?th smallest (?:in|number in) (?:a |the )?(?:range|segment|subarray)|range k-?th', 's'),
    ('DS-16.03', 'dp|data structures|bitmasks', '', r'\bbitsets?\b', ''),
    ('SRC-02.01', 'two pointers', '', r'\btwo[- ]pointers?\b|尺取り|しゃくとり', ''),
    ('SRC-02.02', 'two pointers', 'sliding window', r'\bsliding window', ''),
    ('SRC-05.01', 'binary search', '', r'\bbinary search (?:on|over|for|by) (?:the )?answer|\bbinsearch|\bbinary search\b|二分探索', ''),
    ('SRC-05.02', 'binary search|greedy', '', r'\b(?:minimi[sz]e the (?:maximum|largest)|maximi[sz]e the (?:minimum|smallest)|(?:minimum|smallest) possible (?:maximum|largest)|(?:maximum|largest) possible (?:minimum|smallest))\b', 's'),
    ('SRC-08.02', 'ternary search', '', r'\bternary search', ''),
    ('SRC-09.01', 'meet-in-the-middle', '', r'\bmeet[- ]in[- ]the[- ]middle|半分全列挙', ''),
    ('SRC-04.01', 'brute force|recursion', 'backtracking', r'\bbacktracking', ''),
    ('SRC-04.02', 'brute force', '', r'\bn[- ]?queens?\b|\beight queens|\bsudoku', 's'),
    ('SRC-10.02', 'divide and conquer|data structures', '', r'\bcdq\b', ''),
    ('SRC-07.03', 'brute force', '', r'\bprun(?:e|ing)\b.{0,40}\bsearch|\bword search', ''),
    ('GR-02.03', 'dfs and similar|graphs', '', r'\bflood ?fill|\bnumber of islands|\bcounting rooms|塗りつぶし', 's'),
    ('GR-02.02', 'dfs and similar|graphs', '', r'\bconnected components?\b|連結成分', 's'),
    ('GR-02.04', 'graphs|shortest paths|dfs and similar', 'breadth-first search', r'\bbfs\b|\bbreadth[- ]first|幅優先', ''),
    ('GR-02.01', 'graphs|dfs and similar', '', r'\bdepth[- ]first|深さ優先', ''),
    ('GR-02.06', 'graphs|dfs and similar', 'bipartite graph', r'\bbipartite\b|二部グラフ', 's'),
    ('GR-03.02', 'graphs|shortest paths', '', r'\b0-?1[- ]bfs', ''),
    ('GR-03.01', 'graphs|shortest paths', '', r'\bmulti[- ]?source bfs', ''),
    ('GR-04.01', 'graphs|shortest paths', "dijkstra's algorithm", r"\bdijkstra|ダイクストラ", ''),
    ('GR-04.02', 'graphs|shortest paths', '', r'\bshortest (?:path|route|distance)s?\b|最短経路|最短路', 's'),
    ('GR-04.03', 'graphs|shortest paths', '', r'\bbellman|\bnegative cycles?\b', 's'),
    ('GR-04.04', 'graphs|shortest paths', '', r'\bfloyd[- –]?(?:warshall)?\b|\ball[- ]pairs shortest|\bspfa\b', ''),
    ('GR-05.01', 'graphs|greedy|dsu', 'minimum spanning tree', r'\b(?:minimum|minimal|maximum|cheapest) spanning tree|\bmst\b|\bkruskal|全域木', 's'),
    ('GR-06.01', 'graphs|dfs and similar', 'topological sort', r'\btopological|トポロジカル', 's'),
    ('GR-06.03', 'graphs|dp', 'directed acyclic graph', r'\bdirected acyclic|\bdag\b', 's'),
    ('GR-07.01', 'graphs|dfs and similar', 'strongly connected component', r'\bstrongly[- ]connected|\bscc\b|強連結', 's'),
    ('GR-07.05', 'graphs|dfs and similar', '', r'\bfunctional graph', ''),
    ('GR-08.03', 'graphs|dfs and similar', 'biconnected component', r'\bbridge edges?|\bfind(?:ing)? (?:all )?(?:the )?bridges|2-edge-connected|two-edge-connected|\bbiconnected', 's'),
    ('GR-08.04', 'graphs|dfs and similar', '', r'\barticulation|\bcut[- ]vert(?:ex|ices)|\bblock[- ]cut', 's'),
    ('GR-09.01', 'graphs|dfs and similar', 'eulerian circuit', r'\beuler(?:ian)?[- ](?:path|circuit|cycle|tour of the graph|trail)|\bhierholzer', 's'),
    ('GR-09.05', 'graphs|brute force', '', r"\bknight['’]?s tour", 's'),
    ('GR-10.03', 'flows', '', r'\bmax(?:imum)?[- ]?flow|\bmin(?:imum)?[- ]?cut|\bdinic|最大流|最小カット', 's'),
    ('GR-10.04', 'graph matchings|flows', '', r'\bbipartite matching|\bhopcroft|\bkuhn|\bmaximum matching|二部マッチング', 's'),
    ('GR-10.06', 'graph matchings|flows', '', r"\bhall['’]s (?:marriage )?(?:theorem|lemma)|\bk[oö]nig", ''),
    ('GR-10.05', 'flows|graph matchings', '', r'\bdilworth|\bpath cover|\bantichain', 's'),
    ('GR-13.01', 'flows', '', r'\bmin(?:imum)?[- ]cost[- ](?:max(?:imum)?[- ])?(?:flow|b-flow)|\bmcmf\b|最小費用流', 's'),
    ('GR-13.02', 'graph matchings|flows', '', r'\bassignment problem|\bhungarian', 's'),
    ('RARE-01', 'graph matchings', '', r'\bblossom\b|general (?:weighted )?matching', ''),
    ('GR-11.04', '2-sat', '', r'\b2-?sat\b', ''),
    ('GR-12.07', 'shortest paths|graphs', '', r'\bdifference constraints', ''),
    ('GR-12.02', 'shortest paths|graphs', '', r'\bk(?:-th|th)? shortest (?:path|walk)', 's'),
    ('TR-01.06', 'trees', 'binary tree', r'\bbinary tree|\b(?:in|pre|post)-?order traversal', 's'),
    ('TR-01.04', 'trees', '', r'\bsubtree sizes?', ''),
    ('TR-02.01', 'trees', '', r'\bdiameter of (?:a|the|this) tree|\btree diameter|\bdiameter\b|木の直径', ''),
    ('TR-02.03', 'trees|dp', 'dp on trees', r'\btree dp|\bdp on (?:a |the )?trees?|\bindependent set|木dp', 's'),
    ('TR-03.03', 'trees', '', r'\blca\b|\blowest common ancestor|\bleast common ancestor|共通祖先', 's'),
    ('TR-03.01', 'trees', '', r'\bbinary lifting|\bk-?th ancestor|ダブリング', 's'),
    ('TR-04.02', 'trees|data structures', '', r'\beuler(?:ian)? tour|\bin-?time|\btin\b', ''),
    ('TR-05.01', 'trees|dp', '', r'\breroot|全方位木', ''),
    ('TR-06.01', 'trees|data structures', '', r'\bsmall[- ]to[- ]large|\bdsu on (?:a |the )?tree', ''),
    ('TR-07.01', 'trees|data structures', '', r'\bheavy[- ]light|\bhld\b', ''),
    ('TR-08.01', 'trees|divide and conquer', '', r'\bcentroid', ''),
    ('TR-09.01', 'trees', '', r'\bvirtual tree|\bauxiliary tree', ''),
    ('TR-09.04', 'trees|hashing', '', r'\btree isomorphism|\bisomorphic trees?|\btree hash', 's'),
    ('CMB-05.04', 'combinatorics|trees', '', r'\bpr[uü]fer|\bcayley', 's'),
    ('DS-18.02', 'trees|data structures', '', r'\blink[- ]?cut|\bdynamic tree', ''),
    ('ALG-06.06', 'matrices|graphs', '', r'\bkirchhoff|\bmatrix[- ]tree|(?:counting|number of) spanning trees', 's'),
    ('DP-02.01', 'dp', 'knapsack', r'\bknapsack|ナップ', 's'),
    ('DP-02.02', 'dp', '', r'\bsubset[- ]sums?|部分和', 's'),
    ('DP-02.03', 'dp|strings', '', r'\bedit distance|\blevenshtein|\blongest common subsequence|\blcs\b|\blongest (?:strictly )?(?:increasing|non-?decreasing) subsequence|\blis\b|最長増加部分列|最長共通部分列', 's'),
    ('DP-01.07', 'dp', '', r'\bgrid paths?|\bunique paths|\bcherry pickup|minimum path sum', ''),
    ('DP-01.04', 'dp', '', r'\bcoin change|\bfewest coins|\bminimi[sz]ing coins|\bfrog jump|climbing stairs', 's'),
    ('DP-03.01', 'dp', '', r'\binterval dp|\bdp\[l\]\[r\]|\bdp over (?:intervals|segments)|区間dp', ''),
    ('DP-03.05', 'dp', '', r'\bmatrix[- ]chain', 's'),
    ('DP-04.01', 'dp|bitmasks', '', r'\bbitmask dp|\bdp (?:on|over|with) (?:the )?(?:bit)?masks?|\bsubset dp|\bdp\[mask\]|ビットdp', ''),
    ('DP-04.02', 'dp|bitmasks|graphs', '', r'\btravell?ing salesman|\btsp\b|巡回セールスマン', 's'),
    ('DP-04.05', 'dp|bitmasks|graphs', '', r'\bhamiltonian', 's'),
    ('DP-05.01', 'dp', '', r'\bdigit[- ]dp|桁dp', ''),
    ('DP-08.01', 'dp', '', r'\bconvex hull trick|\bcht\b|\bli[- ]?chao|line add get min', ''),
    ('DP-09.01', 'dp|divide and conquer', '', r'\bdivide[- ]and[- ]conquer optimi[sz]ation|\bknuth(?:[-’\' ]s)? optimi[sz]ation|\bquadrangle inequality|\bmonge\b', ''),
    ('DP-10.01', 'dp', '', r"\balien['’]?s trick|\bwqs\b|\blagrang(?:e|ian) (?:relaxation|optimi[sz]ation|multiplier)|\blambda optimi[sz]ation", ''),
    ('DP-10.02', 'dp|greedy', '', r'\bslope trick', ''),
    ('DP-10.03', 'dp', '', r'\bbroken[- ]profile|\bprofile dp|\bdomino til|\btilings?\b', 's'),
    ('ALG-03.05', 'dp|bitmasks', '', r'\bsos[- ]dp|\bsum over subsets|\bsubset sum convolution|\bzeta transform', ''),
    ('ALG-03.01', 'bitmasks|matrices|math', '', r'\blinear basis|\bxor[- ]basis', ''),
    ('ALG-03.08', 'fft|bitmasks', '', r'\bwalsh|\bfwht|\b(?:xor|or|and) convolution|bitwise (?:xor|and|or) convolution', ''),
    ('BITS-01.05', 'bitmasks', 'bit manipulation', r'\bxor\b|\bbitwise\b|排他的論理和', 's'),
    ('BITS-02.05', 'bitmasks', '', r'\bxor (?:sum )?of (?:a |the |all )?(?:sub-?arrays?|segments?|sub-?segments?)|sub-?array xor', 's'),
    ('MTH-01.04', 'number theory|math', '', r'\bprime (?:test|check|numbers? test)|\bis (?:it )?prime\b|素数判定', ''),
    ('NT-02.01', 'number theory', '', r'\bsieve|\beratosthenes|\bcount(?:ing)? primes|\bprime numbers?\b|\bprimes?\b|素数', 's'),
    ('NT-02.03', 'number theory', '', r'\bprime factor|\bfactori[sz](?:e|ation)|素因数', 's'),
    ('NT-01.05', 'number theory|math', '', r'\bdivisors?\b|約数', 's'),
    ('NT-01.04', 'number theory|math', 'greatest common divisor', r'\bgcd\b|\blcm\b|\bgreatest common divisor|\bleast common multiple|最大公約数|最小公倍数', 's'),
    ('NT-04.01', 'number theory', 'euclidean algorithm', r'\bextended (?:gcd|euclid)|\beuclidean algorithm|\bdiophantine', 's'),
    ('NT-04.05', 'number theory', '', r"\btotient|\beuler['’]?s? phi|\bphi function", 's'),
    ('NT-03.04', 'number theory|math', '', r'\bbinary exponentiation|\bfast (?:exponentiation|power)|\bmodular exponentiation|\bpow(?:er)? mod|繰り返し二乗', ''),
    ('NT-03.05', 'number theory|combinatorics', '', r'\bmodular (?:multiplicative )?inverse|\bfermat', 's'),
    ('NT-05.01', 'number theory|chinese remainder theorem', '', r'\bchinese remainder|\bcrt\b|中国剰余', ''),
    ('NT-05.02', 'number theory|combinatorics', '', r'\blucas', ''),
    ('NT-05.04', 'number theory', '', r'\bm[oö]bius', ''),
    ('NT-05.06', 'math|number theory', '', r'\bjosephus', 's'),
    ('NT-06.05', 'number theory', '', r'\bdiscrete log|\bbaby[- ]step', 's'),
    ('NT-06.06', 'number theory|math', '', r'\bfloor sums?\b', ''),
    ('NT-07.01', 'number theory', '', r'\bmiller[- –]rabin|\bprimality test', ''),
    ('NT-07.02', 'number theory', '', r'\bpollard', ''),
    ('NT-07.03', 'number theory', '', r'\bprimitive roots?', 's'),
    ('CMB-01.03', 'combinatorics', 'combinatorics', r'\bbinomial coefficients?|\bpascal[’\']?s triangle|組み合わせ', ''),
    ('CMB-02.01', 'combinatorics', '', r'\bstars and bars', ''),
    ('CMB-02.02', 'combinatorics', '', r'\bcatalan', 's'),
    ('CMB-02.04', 'combinatorics', '', r'\binclusion[-–— ]+(?:and[- ])?exclusion|包除', ''),
    ('CMB-02.05', 'combinatorics', '', r'\bderangements?', 's'),
    ('CMB-04.02', 'combinatorics', '', r'\bburnside|\bp[oó]lya|\bnecklaces?\b', ''),
    ('CMB-05.06', 'combinatorics', '', r'\bstirling', 's'),
    ('CMB-05.07', 'combinatorics', '', r'\bbell numbers?', 's'),
    ('CMB-07.06', 'combinatorics|math', '', r'\binteger partitions?|\bpartition function', ''),
    ('CMB-03.01', 'combinatorics', '', r'\bk-?th (?:lexicographic(?:al)?(?:ly)? )?(?:smallest )?permutation|\bpermutation (?:rank|index)', 's'),
    ('SRC-01.05', 'brute force|combinatorics', '', r'\bnext_permutation|\ball permutations|順列全探索', ''),
    ('PRB-01.06', 'probabilities', '', r'\bexpected (?:value|number|sum|time|score|length|cost)|\bexpectation|期待値', 's'),
    ('PRB-01.01', 'probabilities', 'probability', r'\bprobabilit(?:y|ies)\b|確率', 's'),
    ('PRB-03.01', 'hashing|probabilities', 'randomized', r'\brandom(?:ized|ised)? (?:hash|algorithm|values)|\bzobrist', ''),
    ('GAM-01.01', 'games', '', r'\bwinning (?:and losing )?(?:position|state|strategy)|\bboth (?:players )?play optimally|\bplays? optimally|\boptimal(?:ly)? play|最適に行動', 's'),
    ('GAM-01.04', 'games', '', r'\bnim\b', 's'),
    ('GAM-02.01', 'games', '', r'\bgrundy|\bsprague', ''),
    ('GAM-01.03', 'games|dp', '', r'\bminimax|\btic[- ]?tac[- ]?toe', 's'),
    ('STR-01.03', 'strings', '', r'\bpalindrom', 's'),
    ('STR-01.02', 'strings', '', r'\banagrams?\b', 's'),
    ('STR-02.03', 'strings', 'string matching', r'\bkmp\b|\bknuth[- –]morris|\bprefix[- ]function|\bstring matching|\bpattern matching', ''),
    ('STR-02.04', 'strings', '', r'\bz[- ]?(?:function|algorithm|array)\b', ''),
    ('STR-02.01', 'strings|hashing', 'rolling hash', r'\bpolynomial hash|\brolling hash|\bstring hash|ローリングハッシュ', ''),
    ('STR-03.01', 'strings|trees|data structures', 'trie', r'\btries?\b|\bprefix tree', ''),
    ('STR-03.02', 'bitmasks|strings|data structures', '', r'\b(?:xor|binary|bitwise) trie|\bmaximum xor|\bset xor[- ]min', 's'),
    ('STR-03.03', 'strings', '', r"\bmanacher|\blongest palindrom(?:e|ic substring)|enumerate palindromes", 's'),
    ('STR-04.01', 'string suffix structures|strings', 'suffix array', r'\bsuffix array', ''),
    ('STR-04.03', 'string suffix structures|strings', '', r'\bdistinct substrings', 's'),
    ('STR-04.07', 'string suffix structures|strings', '', r'\baho[- –]?corasick', ''),
    ('STR-05.01', 'string suffix structures|strings', '', r'\bsuffix automat|\bsuffix tree', ''),
    ('STR-05.02', 'strings', '', r'\beertree|\bpalindromic tree', ''),
    ('STR-05.03', 'strings', '', r'\blyndon|\bduval|\bminimal rotation|smallest cyclic shift', 's'),
    ('STR-01.04', 'strings', '', r'\bsubsequences?\b', ''),
    ('GEO-01.05', 'geometry', '', r'\barea of (?:a |the |this )?(?:simple )?polygon|\bpolygon area|\bpoint in (?:a )?polygon|\bshoelace|\bpolygons?\b|多角形', 's'),
    ('GEO-01.04', 'geometry', '', r'\bsegments? intersect|\bline segment intersection|\bintersection of (?:two )?(?:line )?segments', 's'),
    ('GEO-01.01', 'geometry', 'geometry', r'\bcartesian|\beuclidean distance|\bcollinear', 's'),
    ('GEO-01.06', 'geometry', '', r"\bpick['’]s theorem|\blattice points?|\bmanhattan distance", 's'),
    ('GEO-02.01', 'geometry', 'convex hull', r'\bconvex hull|凸包', 's'),
    ('GEO-02.02', 'geometry', '', r'\bclosest pair', 's'),
    ('GEO-02.04', 'geometry|data structures', '', r'\bunion of (?:the )?rectangles|\barea of rectangles|\brectangle union', 's'),
    ('GEO-02.05', 'geometry', '', r'\brotating calipers|\bfurthest pair|\bfarthest pair', ''),
    ('GEO-02.07', 'geometry', '', r'\bcircles?\b.{0,60}\b(?:intersect|radius|radii)|\bradius\b', 's'),
    ('GEO-03.01', 'geometry', '', r'\bhalf-?planes?', ''),
    ('GEO-03.03', 'geometry', '', r'\bminkowski', ''),
    ('GEO-03.05', 'geometry', '', r'\b(?:minimum|smallest) enclosing circle', 's'),
    ('ALG-01.02', 'matrices|math', '', r'\bmatrix (?:exponentiation|power|multiplication|product)|\blinear recurrence|行列累乗', ''),
    ('ALG-02.01', 'math|implementation', '', r'\bbig ?(?:int(?:eger)?s?|num(?:ber)?s?)\b|\barbitrary[- ]precision|\bvery large numbers|多倍長', 's'),
    ('ALG-04.05', 'fft', '', r'\bfft\b|\bntt\b|\bnumber[- ]theoretic transform|\bconvolution|畳み込み', ''),
    ('ALG-05.01', 'fft|combinatorics', '', r'\bgenerating functions?|\bformal power series|形式的冪級数', ''),
    ('ALG-05.04', 'math|fft', '', r'\blagrange interpolation|\bberlekamp|polynomial interpolation', ''),
    ('ALG-06.01', 'matrices', '', r'\bgauss(?:ian)?(?:[- –]jordan)? elimination|\bsystem of linear equations|掃き出し', 's'),
    ('ALG-06.03', 'matrices', '', r'\bdeterminants?\b|行列式', 's'),
    ('ADH-05.01', 'interactive', '', r'\bthis is an interactive (?:problem|task)|\binteractor\b|\bflush the output|インタラクティブ', 's'),
    ('ADH-07.01', 'expression parsing|strings', '', r'\bpars(?:e|ing) (?:an? |the )?expression|\bevaluat(?:e|ing) (?:an? |the )?expression|\barithmetic expression|\bbasic calculator|構文解析', 's'),
    ('ADH-07.02', 'expression parsing|data structures', '', r'\bpostfix|\binfix|\breverse polish|\bshunting', 's'),
    ('ADH-04.02', 'constructive algorithms|math', '', r'\binvariants?\b|不変量', ''),
    ('ADH-03.05', 'constructive algorithms', '', r'\b(?:construct|find|print|output|restore) (?:any|a|such|the) (?:\w+ )?permutation', 's'),
    ('MTH-03.01', 'math', '', r'\barithmetic (?:progression|sequence|series)|\bgeometric (?:progression|sequence|series)|等差', 's'),
    ('LNG-12.06', 'implementation', 'matrix', r'\bspiral|\brotate (?:the )?(?:image|matrix)|\bgame of life', 's'),
    ('LNG-13.07', '', 'smart pointers', r'\bshared_ptr', ''),
    ('OS-01', '', 'concurrency', r'\bthreads?\b.{0,40}\b(?:mutex|concurren)', ''),
    ('RARE-10', 'dp|bitmasks|graphs', '', r'\bsteiner tree', 's'),
    ('RARE-13', '*special', 'heuristic', r'\bsimulated annealing|\bheuristic contest|\bbeam search|\bhill[- ]climbing|焼きなまし', ''),
    ('RARE-14', 'graph matchings', '', r'\bstable (?:marriage|matching)|\bgale', 's'),
    ('RARE-23', 'recursion|constructive algorithms', '', r'\btowers? of hanoi|\bhanoi|\bpancake sort|\begg drop|ハノイ', 's'),
    ('RARE-17', 'brute force|graphs', '', r'\bida\*|\ba\*(?: search)?|\b(?:8|15|fifteen|eight)[- ]puzzle', 's'),
    ('RARE-16', 'graphs', '', r'\bdirected mst|\barborescence|\bchu[- –]liu', ''),
    ('RARE-15', 'flows|graphs', '', r'\bglobal min(?:imum)? cut|\bstoer|\bkarger', ''),
    ('RARE-18', 'math', '', r'\blinear program(?:ming)?|\bsimplex', ''),
    ('CRY-02', 'strings|implementation', '', r'\bc(?:a|ae)esar(?:[ \'’]s)? cipher|\bvigen[eè]re|\bcipher\b|\bdecrypt|\bencrypt(?!ed (?:input|quer))', 's'),
]


def level_of(p):
    """Learn level of a problem, 1 to 8. CodeChef guesses 2800 when few people solved a problem, so that says nothing."""
    if p['platform'] == 'CodeChef' and p['rating_num'] is None and p['difficulty_score'] > 1700:
        return 3
    d = p['difficulty_score']
    return next((i + 1 for i, top in enumerate([1000, 1200, 1400, 1700, 2000, 2200, 2500]) if d < top), 8)


def plain(text):
    return re.sub(r'\s+', ' ', html.unescape(re.sub(r'<[^>]+>', ' ', text.replace('$$$', ' $ ')))).strip()


def read_page(path):
    """{anchor: text} of one library page."""
    page = path.read_text(encoding='utf8', errors='replace')
    return {m[1]: plain(re.sub(r'<small>.*?</small>', ' ', m[2], flags=re.S)) for m in
            re.finditer(r'<article id="([^"]+)"[^>]*>(.*?)(?=<article id=|\Z)', page, re.S)}


def read_pdf(path):
    from pypdf import PdfReader
    logging.disable(logging.WARNING)
    try:
        return ' '.join((page.extract_text() or '') for page in PdfReader(str(path)).pages[:4])
    except Exception:
        return ''


RULES = [(i, re.compile(rx, re.I), 's' in where) for i, (_, _, _, rx, where) in enumerate(FINE)]


def phrases(job):
    """Which techniques the title, the editorial and the statement name: {rule: (score, basis)}."""
    title, statement, editorial = job
    found = {}
    for i, rx, in_statement in RULES:
        if rx.search(title):
            found[i] = (0.9, 'title')
        n = len(rx.findall(editorial)) if editorial else 0
        if n and found.get(i, (0,))[0] < 0.88:
            found[i] = (0.88 if n > 1 else 0.7, 'editorial')
        elif in_statement and i not in found and statement and rx.search(statement):
            found[i] = (0.66, 'statement')
    return found


def main():
    warnings.filterwarnings('ignore')
    import numpy as np
    from scipy.sparse import hstack, csr_matrix
    from sklearn.feature_extraction.text import TfidfVectorizer
    from sklearn.linear_model import SGDClassifier
    from sklearn.multiclass import OneVsRestClassifier

    say = lambda *a: print(*a, flush=True)
    cat = sqlite3.connect(f'file:{(ROOT / "data/catalog.db").as_posix()}?mode=ro', uri=True)
    cat.row_factory = sqlite3.Row
    learn = sqlite3.connect(f'file:{(ROOT / "data/learn.db").as_posix()}?mode=ro', uri=True)
    span = {i: (lo, hi) for i, lo, hi in learn.execute('SELECT id, level_min, level_max FROM articles')}
    known = set(span) | {r[0] for r in learn.execute('SELECT id FROM sections')}
    by_hand = {}
    for line in (ROOT / 'scripts' / 'cses-links.txt').read_text(encoding='utf8').splitlines():
        for entry in ([] if line.startswith('#') else line.split('|')):
            number, *targets = entry.split()
            by_hand[f'CSES:{number}'] = targets
    missing = {t for f in FINE for t in [f[0]] if t not in known} | {a for _, arts in BROAD.values() for a in arts.split() if a not in known}
    missing |= {t for targets in by_hand.values() for t in targets if t not in known}
    if missing:
        sys.exit(f'Unknown Learn targets: {sorted(missing)}')
    ladder = defaultdict(list)
    for a, p in learn.execute('SELECT article_id, problem_id FROM practice ORDER BY article_id, ord'):
        ladder[p].append(a)

    problems = [dict(r) for r in cat.execute('SELECT id, platform, title, series, tags, rating_num, difficulty_score, local_path, review_path, is_interactive FROM problems')]
    say(len(problems), 'problems')

    # ---------- texts ----------
    statements = {pid: re.sub(r'src="data:[^"]*"', '', text) for pid, text in cat.execute(
        "SELECT problem_id, content_text FROM extra_statements WHERE format NOT IN ('PDF', 'Same problem')")}
    for pid, other in cat.execute("SELECT problem_id, content_text FROM extra_statements WHERE format = 'Same problem'"):
        if other in statements:
            statements[pid] = statements[other]
    extra = ROOT / 'data' / 'extra-statements.db'
    if extra.exists():
        for pid, text in sqlite3.connect(f'file:{extra.as_posix()}?mode=ro', uri=True).execute('SELECT problem_id, content_text FROM extra_statements'):
            statements.setdefault(pid, text)
    pages = sorted({q.split('#')[0] for p in problems for q in (p['local_path'], p['review_path']) if '#' in q and not q.startswith('http')})
    pages = [q for q in pages if (LIBRARY / q).exists()]
    pdfs = sorted({p['local_path'] for p in problems if p['local_path'].endswith('.pdf') and (LIBRARY / p['local_path']).exists()})
    with ProcessPoolExecutor(max_workers=6) as pool:
        page_text = dict(zip(pages, pool.map(read_page, [LIBRARY / q for q in pages], chunksize=8)))
        pdf_text = dict(zip(pdfs, pool.map(read_pdf, [LIBRARY / q for q in pdfs], chunksize=4)))

        def anchored(q):
            page, _, anchor = q.partition('#')
            return page_text.get(page, {}).get(anchor, '')

        for p in problems:
            own = pdf_text.get(p['local_path']) or anchored(p['local_path'])
            p['statement'] = (own or plain(statements.get(p['id']) or ''))[:7000]
            p['editorial'] = anchored(p['review_path'])[:9000]
            p['level'] = level_of(p)
            tags = [t.strip().lower() for t in p['tags'].split('|') if t.strip()]
            p['fine_tags'] = set(tags)
            p['broad'] = {SAME.get(t, t) for t in tags} & set(BROAD)
            series = SERIES.get((p['platform'], p['series']))
            if series:
                p['broad'].add(series)
            if p['is_interactive']:
                p['broad'].add('interactive')
        found = list(pool.map(phrases, [(p['title'], p['statement'], p['editorial']) for p in problems], chunksize=400))
    say(sum(len(p['statement']) > 150 for p in problems), 'statements,', sum(bool(p['editorial']) for p in problems), 'editorials')

    # The same problem on another site lends its tags. Only for problems with no words of their own, and only
    # when the title has two words or more and belongs to one tagged problem.
    plain_title = lambda p: re.sub(r'[^\w]+', ' ', p['title'].lower()).strip()
    twins = defaultdict(list)
    for p in problems:
        if p['fine_tags']:
            twins[plain_title(p)].append(p)
    lent = 0
    for p in problems:
        name = plain_title(p)
        if not p['broad'] and len(p['statement']) <= 150 and ' ' in name and len(name) > 7 and len(twins[name]) == 1:
            p['fine_tags'], p['broad'], p['twin'] = twins[name][0]['fine_tags'], twins[name][0]['broad'], True
            lent += 1
    say(lent, 'problems use the tags of the same title on another site')

    # ---------- models: broad topics from a statement, and from a title alone ----------
    names = [t for t in BROAD if t != 'matroids']

    def fit(rows, text, vectors, alpha):
        X = hstack([v.fit_transform([text(p) for p in rows]) for v in vectors] + [levels(rows)]).tocsr()
        Y = np.array([[t in p['broad'] for t in names] for p in rows], dtype=int)
        model = OneVsRestClassifier(SGDClassifier(loss='log_loss', alpha=alpha, max_iter=25, random_state=1), n_jobs=6)
        return model.fit(X, Y)

    def levels(rows):
        out = np.zeros((len(rows), 9))
        out[np.arange(len(rows)), [p['level'] for p in rows]] = 0.35
        return csr_matrix(out)

    def predict(model, rows, text, vectors):
        return model.predict_proba(hstack([v.transform([text(p) for p in rows]) for v in vectors] + [levels(rows)]).tocsr())

    words = lambda: TfidfVectorizer(sublinear_tf=True, min_df=3, max_df=0.5, ngram_range=(1, 2), max_features=250_000, token_pattern=r'(?u)\b\w[\w^]*\b')
    by_text = lambda p: f"{p['title']} {p['title']} {p['statement']}"
    by_title = lambda p: p['title']
    title_vectors = lambda: [TfidfVectorizer(sublinear_tf=True, min_df=2), TfidfVectorizer(sublinear_tf=True, analyzer='char_wb', ngram_range=(3, 5), min_df=4, max_features=120_000)]

    tagged = [p for p in problems if p['platform'] in ('Codeforces', 'Problem set') and p['broad'] and len(p['statement']) > 150 and 'twin' not in p]
    titled = [p for p in problems if p['broad'] and 'twin' not in p and p['platform'] in ('Codeforces', 'DMOJ', 'LeetCode')]

    # How good is it? Learn from four fifths, then look at the rest as if they had no tags.
    def quality(name, rows, text, make, alpha):
        held = [p for i, p in enumerate(rows) if i % 5 == 0]
        vec = make()
        prob = predict(fit([p for i, p in enumerate(rows) if i % 5], text, vec, alpha), held, text, vec)
        top = prob.argmax(1)
        right = np.array([names[t] in p['broad'] for t, p in zip(top, held)])
        two = np.array([any(names[t] in p['broad'] for t in row) for row, p in zip(np.argsort(-prob, 1)[:, :3], held)])
        say(f'{name}: first topic right {right.mean():.0%}, one of three right {two.mean():.0%} ({len(held)} held-out problems)')
        for lo, hi in [(0, .3), (.3, .5), (.5, .7), (.7, 1.01)]:
            m = (prob.max(1) >= lo) & (prob.max(1) < hi)
            if m.sum():
                say(f'   confidence {lo:.1f} to {min(hi, 1):.1f}: {right[m].mean():.0%} right, {m.mean():.0%} of problems')

    quality('Statement model', tagged, by_text, lambda: [words()], 1.5e-5)
    quality('Title model', titled, by_title, title_vectors, 3e-5)

    guesses = {}
    for rows, train, text, make, alpha in [
        ([p for p in problems if not p['broad'] and len(p['statement']) > 150], tagged, by_text, lambda: [words()], 1.5e-5),
        ([p for p in problems if not p['broad'] and len(p['statement']) <= 150], titled, by_title, title_vectors, 3e-5),
    ]:
        vec = make()
        for p, row in zip(rows, predict(fit(train, text, vec, alpha), rows, text, vec)):
            guesses[p['id']] = [(names[t], float(row[t])) for t in np.argsort(-row)[:4]]

    # ---------- the links ----------
    def nearest(arts, level):
        def off(a):
            lo, hi = span[a]
            return (lo - level) * 1.5 if lo > level else max(0, level - hi)
        return min(arts.split(), key=off)

    fine_tag = defaultdict(list)
    for i, (_, _, tags, _, _) in enumerate(FINE):
        for t in filter(None, tags.split('|')):
            fine_tag[t].append(i)

    rows, basis_of, per = [], Counter(), defaultdict(Counter)
    for p, named in zip(problems, found):
        has_text = len(p['statement']) > 150
        broad = p['broad']
        guess = dict(guesses.get(p['id'], []))
        options = []  # (score, target, basis, broad topics it covers)
        for i in {j for t in p['fine_tags'] for j in fine_tag[t]}:
            named[i] = max(named.get(i, (0,)), (0.93, 'tags'))
        for i, (score, basis) in named.items():
            target, parents, *_ = FINE[i]
            parents = set(filter(None, parents.split('|')))
            if broad and parents and basis != 'tags':
                score = score + 0.08 if parents & broad else score * 0.45
            elif not broad and parents:
                score += 0.25 * max((guess.get(t, 0) for t in parents), default=0) - 0.08
            lo = span[target.split('.')[0]][0]
            if basis != 'tags' and lo > p['level'] + 2:
                score -= 0.15  # an easy problem rarely needs a hard tool
            options.append((score, target, basis, parents))
        for t in broad:
            options.append((BROAD[t][0], nearest(BROAD[t][1], p['level']), 'tags', {t}))
        for t, prob in guess.items():
            if prob >= 0.22:
                options.append((min(0.8, prob) * (0.4 + 0.6 * BROAD[t][0]), nearest(BROAD[t][1], p['level']), 'statement' if has_text else 'guess', {t}))
        if 'twin' in p:
            options = [(s, t, 'twin' if b == 'tags' else b, c) for s, t, b, c in options]
        links, articles, covered = [(t, 'known') for t in by_hand.get(p['id'], [])], set(), set()
        if links:
            options = []
        for a in ladder.get(p['id'], [])[:0 if links else 2]:
            links.append((a, 'known'))
            articles.add(a)
        for score, target, basis, parents in sorted(options, key=lambda o: (-o[0], o[1])):
            art = target.split('.')[0]
            if len(links) == MOST or score < (0.26 if links else 0.2):
                break
            if art in articles or (links and '.' not in target and parents & covered and len(links) > 1):
                continue
            links.append((target, basis))
            articles.add(art)
            covered |= parents
        if not links:  # nothing to go on: the most likely topic, then how to find the type yourself
            t = next(iter(guess), 'implementation')
            links = [(nearest(BROAD[t][1], p['level']), 'guess')]
        if len(links) < MOST and all(basis == 'guess' for _, basis in links):
            links.append(('CON-04', 'guess'))  # and how to find the type yourself
        rows += [(p['id'], k, target, basis) for k, (target, basis) in enumerate(links)]
        basis_of[links[0][1]] += 1
        per[p['platform']][links[0][1]] += 1

    OUT.unlink(missing_ok=True)
    out = sqlite3.connect(OUT)
    out.execute('CREATE TABLE links (problem_id TEXT NOT NULL, ord INTEGER NOT NULL, target_id TEXT NOT NULL, basis TEXT NOT NULL, PRIMARY KEY (problem_id, ord)) WITHOUT ROWID')
    out.executemany('INSERT INTO links VALUES (?, ?, ?, ?)', rows)
    out.commit()
    out.execute('VACUUM')
    say(f'{len(rows)} links for {len({r[0] for r in rows})} of {len(problems)} problems, {OUT.stat().st_size / 1e6:.1f} MB')
    say('First link based on:', dict(basis_of.most_common()))
    for pf, c in per.items():
        say(f'  {pf}: {dict(c.most_common())}')


if __name__ == '__main__':
    main()
