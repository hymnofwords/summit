/**
 * Learn sections for each Ladder day.
 *
 * The Learn library links days 1 to 31 by hand. For every other study day the block of that day
 * names its topics here, and the day's own text picks the sections.
 */
const BLOCK_TOPICS = {
  'Set up and learn how to practice': ['LNG-01', 'CON-01', 'CON-02'],
  'Output and input': ['LNG-03'],
  'Variables and types': ['LNG-04'],
  Operators: ['LNG-05'],
  'Conditions (if / else)': ['LNG-06'],
  Loops: ['LNG-07'],
  'Nested loops and simulation': ['LNG-08'],
  Functions: ['LNG-09'],
  'Arrays and vectors': ['LNG-10'],
  Strings: ['LNG-11'],
  '2D arrays and grids': ['LNG-12'],
  'Maths in code': ['MTH-01'],
  'Pointers, references and memory': ['LNG-13'],
  'Structs, pairs and sorting': ['LNG-14', 'LNG-15'],
  'Recursion basics': ['LNG-16'],
  'The STL toolbox': ['LNG-17'],
  'Time complexity': ['CPX-01'],
  'Debugging and testing': ['CON-03'],
  'How to attack a problem': ['ADH-01'],
  'Implementation and simulation': ['ADH-02'],
  'Complete search (brute force)': ['SRC-01'],
  'Sorting and simple greedy': ['SRT-01', 'GRD-01'],
  'Strings in problems': ['STR-01'],
  'Counting with arrays and maps': ['DS-01'],
  'Prefix sums': ['DS-02'],
  'Two pointers and sliding windows': ['SRC-02'],
  'Binary search': ['SRC-03'],
  'Binary and bit operations': ['BITS-01'],
  'Constructive problems: first steps': ['ADH-03'],
  'Stacks and queues in problems': ['DS-03'],
  'Recursion and backtracking': ['SRC-04'],
  'CSES Introductory sweep': ['CON-06'],
  'Mixed practice for Div. 4 and ABC': ['CON-05'],
  'STL mastery': ['LNG-18'],
  'Sorting deeper and sweep line': ['SRT-02', 'SRT-03'],
  'Greedy algorithms': ['GRD-02'],
  'Binary search on the answer': ['SRC-05'],
  'Two pointers deeper': ['SRC-06'],
  'Prefix sums 2.0': ['DS-05'],
  'Number basics for contests': ['NT-01'],
  'Number theory I': ['NT-01', 'NT-02'],
  'Modular arithmetic': ['NT-03'],
  'Basic combinatorics': ['CMB-01'],
  'Bitmasks deeper': ['BITS-02'],
  'Backtracking deeper': ['SRC-07'],
  'Graphs I: DFS and BFS': ['GR-01', 'GR-02'],
  'Trees I': ['TR-01'],
  'Dynamic programming I': ['DP-01'],
  'CSES Sorting and Searching, part 1': ['CON-06'],
  'Constructive and ad-hoc': ['ADH-04'],
  'Interactive problems': ['ADH-05'],
  'Phase 3 mixed review': ['CON-06'],
  'Graphs II: BFS variants and cycles': ['GR-03'],
  'Shortest paths': ['GR-04'],
  'Disjoint set union (DSU)': ['DS-06'],
  'Minimum spanning trees': ['GR-05'],
  'DAGs and topological sort': ['GR-06'],
  'Trees II': ['TR-02'],
  'Dynamic programming II': ['DP-02'],
  'Interval DP': ['DP-03'],
  'Number theory II': ['NT-04'],
  'Combinatorics II': ['CMB-02', 'CMB-03'],
  'Probability and expected value': ['PRB-01'],
  'Range queries I': ['DS-07'],
  'Segment tree I': ['DS-08'],
  'Strings I': ['STR-02'],
  'Bits II': ['BITS-03'],
  'Game theory I': ['GAM-01'],
  'Constructive and greedy at 1400-1700': ['ADH-06'],
  'CSES Sorting and Searching, part 2': ['CON-06'],
  'Mixed practice 1500-1700': ['CON-07'],
  'Lazy segment tree': ['DS-09'],
  'Segment tree tricks': ['DS-10'],
  'Binary lifting and LCA': ['TR-03'],
  'Euler tour on trees': ['TR-04'],
  'Tree DP II and rerooting': ['TR-05'],
  'Bitmask DP': ['DP-04'],
  'Digit DP': ['DP-05'],
  'DP: probabilities and counting': ['DP-06'],
  'DP with data structures': ['DP-07'],
  'Graphs III: SCC and functional graphs': ['GR-07'],
  'Bridges and articulation points': ['GR-08'],
  'Euler paths and circuits': ['GR-09'],
  'Number theory III': ['NT-05'],
  'Combinatorics III': ['CMB-04'],
  'Probability II': ['PRB-02'],
  'Matrix exponentiation': ['ALG-01'],
  'Game theory II': ['GAM-02'],
  'Strings II': ['STR-03'],
  "Square-root decomposition and Mo's algorithm": ['DS-11'],
  'Constructive and ad-hoc at 1700-2000': ['ADH-08'],
  'Interactive problems II': ['ADH-09'],
  'Meet in the middle': ['SRC-09'],
  'Monotonic stack and queue': ['DS-12'],
  'Geometry I': ['GEO-01'],
  'Stress testing': ['CON-08'],
  'CSES sweep: graphs, trees and range queries': ['CON-09'],
  'Mixed practice 1700-1900': ['CON-09'],
  'Convex hull trick and Li Chao tree': ['DP-08'],
  'Divide-and-conquer and Knuth optimisation': ['DP-09'],
  'Small-to-large and tree DP III': ['TR-06'],
  'Heavy-light decomposition': ['TR-07'],
  'Centroid decomposition': ['TR-08'],
  'Persistent data structures': ['DS-13'],
  'Offline techniques': ['DS-14'],
  'Flows and matchings I': ['GR-10'],
  '2-SAT': ['GR-11'],
  'Suffix array and Aho-Corasick': ['STR-04'],
  'Number theory IV': ['NT-06'],
  'Combinatorics IV': ['CMB-05'],
  'Linear basis and SOS DP': ['ALG-03'],
  'Treaps and ordered sets': ['DS-15'],
  'Sqrt tricks and bitsets': ['DS-16'],
  'Shortest paths II': ['GR-12'],
  'Geometry II': ['GEO-02'],
  'Randomised techniques': ['PRB-03'],
  'Hard constructive and ad-hoc (2000-2200)': ['ADH-10'],
  'Proof skills': ['MTH-04'],
  'CSES sweep: advanced techniques, strings and maths': ['CON-10'],
  'Mixed practice 2000-2200': ['CON-10'],
  'FFT and NTT': ['ALG-04'],
  'Polynomials and generating functions': ['ALG-05'],
  'Advanced flows': ['GR-13'],
  'Advanced segment trees': ['DS-17'],
  'Dynamic trees and connectivity': ['DS-18'],
  'Advanced DP': ['DP-10'],
  'Advanced trees': ['TR-09'],
  'Strings IV': ['STR-05'],
  'Number theory V': ['NT-07'],
  'Linear algebra': ['ALG-06'],
  'Probability and games III': ['PRB-04'],
  'Geometry III': ['GEO-03'],
  'Divide and conquer, advanced': ['SRC-10'],
  'CSES Advanced Graph Problems': ['CON-11'],
  'CSES Additional Problems I and II': ['CON-11'],
  'Hard constructive and ad-hoc (2200-2500)': ['ADH-11'],
  'Mixed practice 2200-2400 and Div. 1 virtuals': ['CON-11'],
  'Hard DP': ['DP-11'],
  'Hard data structures': ['DS-19'],
  'Hard graphs': ['GR-14'],
  'Hard number theory': ['NT-08'],
  'Hard combinatorics and counting': ['CMB-07'],
  'Hard strings': ['STR-06'],
  'Hard constructive': ['ADH-12'],
  'Hard interactive': ['ADH-13'],
  'Hard geometry': ['GEO-04'],
  'Hard greedy and exchange arguments': ['GRD-03'],
  'Hard games and probability': ['PRB-05'],
  'Hard trees': ['TR-10'],
  'AtCoder ARC and AGC study': ['CON-12'],
  'Rare topics': Array.from({ length: 25 }, (_, i) => `RARE-${String(i + 1).padStart(2, '0')}`),
  'Speed training': ['CON-13'],
  'Teach to learn': ['CON-13'],
  'Mixed practice 2400-2700': ['CON-13']
};

/** The first Learn article of a Ladder block, or null. */
export const blockTopic = (blockName) => BLOCK_TOPICS[blockName]?.[0] || null;

const FILLER = new Set('a an and are as at by do for from how in into is it its of on one or the to what when which why with your you'.split(' '));
const words = (text) => new Set(String(text).toLowerCase().normalize('NFKD').match(/[a-z0-9]+/g)?.filter((w) => !FILLER.has(w)) || []);
const share = (title, dayWords) => {
  const own = [...words(title)];
  return own.length ? own.filter((w) => dayWords.has(w)).length / own.length : 0;
};

function sectionsForStudyDay(day, learn, options) {
  const topics = BLOCK_TOPICS[day.blockName];
  if (!topics) return [];
  const sections = learn.sectionsOf(topics, options);
  if (!sections.length) return [];
  const dayWords = words(day.learn.split(/\bRead:/)[0]);
  const matched = sections
    .map((s) => ({ s, score: Math.max(share(s.title, dayWords), topics.length > 2 ? share(s.articleTitle, dayWords) : 0) }))
    .filter((x) => x.score >= 0.5)
    .sort((a, b) => b.score - a.score)
    .slice(0, 3);
  if (matched.length) return matched.map((x) => x.s);
  // No title fits, for example on a practice day: share the block's sections out over its days.
  const [step, steps] = (day.blockStep.match(/\d+/g) || [1, 1]).map(Number);
  const from = Math.floor(((step - 1) * sections.length) / steps);
  return sections.slice(from, Math.max(from + 1, Math.floor((step * sections.length) / steps))).slice(0, 3);
}

/** { "42": [{ id, articleId, title, level, comingSoon }] } for study days from..to. */
export function lessonLinks(ladder, learn, from, to, options = {}) {
  const links = learn.ladderLinks(from, to, options);
  if (!ladder || !learn.available) return links;
  const last = Math.min(Number(from) + 30, Number(to));
  for (let n = Math.max(1, Number(from)); n <= last; n++) {
    const day = ladder.daysByNum.get(n);
    if (!day || day.kind !== 'study' || links[n]?.length) continue;
    const found = sectionsForStudyDay(day, learn, options);
    if (found.length) links[n] = found.map(({ articleTitle, ...s }) => s);
  }
  return links;
}

/** Lessons and review topics for one day. Contest, review and rest days return the lessons of the last study day. */
export function lessonsOfDay(ladder, learn, dayNumber, options = {}) {
  const day = ladder?.daysByNum.get(dayNumber);
  if (!day || !learn.maybeReload()) return null;
  const first = Math.max(1, dayNumber - 21);
  const links = lessonLinks(ladder, learn, first, dayNumber, options);
  let from = dayNumber;
  while (from > first && !links[from]?.length) from--;
  const reviews = day.reviews.filter((r) => BLOCK_TOPICS[r.block]).map((r) => ({ title: r.block, articleId: BLOCK_TOPICS[r.block][0] }));
  return { day: dayNumber, kind: day.kind, title: day.blockName || day.title, fromDay: from, lessons: links[from] || [], reviews };
}
