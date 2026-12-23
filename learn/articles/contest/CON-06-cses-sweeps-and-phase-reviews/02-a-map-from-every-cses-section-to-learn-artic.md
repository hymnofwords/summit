---
id: CON-06.02
title: "A map from every CSES section to Learn articles"
level: L3
hard: false
prereqs: [CON-06.01]
cues: ["a map from every CSES section to Learn articles", "which article teaches this CSES section", "where do I read about this topic", "CSES section list", "18 CSES sections", "which section is this problem in", "symptom to article", "what to read when stuck on a graph problem", "what to read when stuck on a range query problem", "additional problems sections", "section first appears on the Ladder", "read after the time box", "stuck on a topic not taught yet", "return day for a parked problem", "problem set page"]
---

> [!story] Day 296 and a wall
> Jonas has started the Graph Algorithms section. The Ladder first names a problem from it on day 296, and by day 300 he has hit a statement about towns joined by roads with different lengths, asking for the cheapest way to get from the first town to the last, with nonnegative road lengths. There are 100,000 towns.
>
> He knows this is "a graph problem". He does not know where to read. He opens a general article on graphs and spends two evenings on definitions he already knows (nodes, edges, degree). He never reaches the part that matters. On the third evening he reads the editorial, understands none of it, and moves on.
>
> A map would have taken him from "Graph Algorithms, cheapest way, many towns" to one article and one section in half a minute. The article is the one on shortest paths. It is taught from day 361, so on day 300 the right move is to park the problem with a note and a return day, not to read for two evenings.

This section is that map. It covers all **18 sections in Summit’s local CSES catalog snapshot**, says how many problems each holds and when the Ladder first names one of them, and points to the Learn articles that teach what the section asks for.

### The picture: a lobby directory

> [!picture] A lobby directory
> In the lobby of a big office building there is a board: *Accounting, floor 2, room 204. Legal, floor 3, room 310. Design, floor 5, room 501.* You do not walk the whole building knocking on doors. You know which company you want, you find its line, and you go straight to the right floor and room. The board does not do the visit for you, and it does not explain what the companies do. It only says where.
>
> | In the lobby | In the map |
> |---|---|
> | the board | the table of sections below |
> | a company name | a CSES section, like Range Queries |
> | the floor | the Learn article |
> | the room | the section of the article, for example the second section of one article |
> | "since when has this company been here?" | the first Ladder day that names a problem of the section |
> | a company that opens later | a topic taught in a later phase, so the problem is parked |
> | asking at the desk | the symptom check below |

![Six directory rows showing the CSES section, a relevant Learn article and its teaching days. Five rows have dashed outlines because their teaching dates follow day 300.](img/directory.svg)

### The idea in plain words

You have three pieces of information when you stand in front of a CSES problem:

1. **The section.** It is written on the problem set page above the list you took the problem from. A problem number does not tell you the section, but the page you came from does.
2. **The symptom.** What went wrong in the box: *no idea at all*, *an idea that is too slow*, *Wrong Answer on large tests*, *an idea I cannot code*.
3. **The day.** Where you are on the Ladder, because an article may depend on techniques you have not met yet.

The map turns the first piece into a short list of articles. The symptom picks the article. The day tells you whether to read it now or to park the problem.

**When to open the map.** After the time box, never during it ([[CON-02.01]]). The box is for thinking. If you look at the map in the first minute, you will read before you have tried, and the topic will not stick.

**What the map is not.** It is not a list of which problem needs which technique. Problems are not in the map, only sections. Learning that a problem is a shortest-path problem is part of the skill you are training ([[CON-04]] helps with that), so the map stops at the level of "this section tends to need these articles".

### The map: sections of the early and middle Ladder

For each section the table lists: how many problems the CSES page holds; the first Ladder day that names one of them; the articles to read **first** (with the days the Ladder teaches them); and the articles to go **deeper** with when the first ones are not enough.

| Section | Problems | First named | Read first | Go deeper |
|---|---:|---:|---|---|
| Introductory Problems | 24 | day 3 | [[LNG-07]] loops, [[LNG-08]] nested loops, [[MTH-01]] (50–52), [[ADH-02]] (89–96), [[SRC-01]] (99–103) | [[SRC-04]] (170–173), [[BITS-01]] (152–157), [[ADH-03]] (158–164), [[CMB-01]] (274–281) |
| Sorting and Searching | 35 | day 65 | [[LNG-15]] sorting with the STL, [[LNG-17]] STL toolbox, [[GRD-01]] (106–113), [[SRT-01]], [[DS-01]] (129–134) | [[SRC-02]] (141–144), [[SRC-03]] (145–151), [[SRT-02]] (205–211), [[SRC-05]] (222–233), [[SRC-06]] (234–241), [[DS-02]], [[DS-03]], [[DS-12]], [[LNG-18]], [[DS-15]] (1010–1030) |
| Range Queries | 25 | day 135 | [[DS-02]] prefix sums (135–138), [[DS-05]] (242–248) | [[DS-07]] Fenwick (472–480), [[DS-08]] segment tree (481–492), [[DS-09]] lazy (561–576), [[DS-10]], [[DS-11]] (743–757), [[DS-13]], [[DS-14]], [[DS-17]] |
| Sliding Window Problems | 11 | day 142 | [[SRC-02]] two pointers and windows (141–144) | [[DS-12]] monotonic queue (785–789), [[SRC-06]], [[DS-15]], [[DS-11]] |
| Bitwise Operations | 11 | day 152 | [[BITS-01]] (152–157) | [[BITS-02]] (282–288), [[BITS-03]] (505–508), [[ALG-03]] (999–1009), [[RARE-11]], [[RARE-22]] |
| Mathematics | 37 | day 253 | [[NT-01]] (121–128), [[NT-02]] (249–257), [[NT-03]] (260–264) | [[NT-04]] (438–446), [[NT-05]] (687–696), [[NT-06]], [[CMB-01]], [[CMB-02]], [[CMB-04]], [[CMB-05]], [[PRB-01]] (465–471), [[PRB-02]], [[ALG-01]] (717–723), [[GAM-01]], [[GAM-02]] |
| Advanced Techniques | 25 | day 291 | [[SRC-07]] (289–292) | [[SRC-09]] (780–782), [[BITS-03]], [[DS-15]], [[DS-16]] (1031–1039), [[DP-08]] (855–864), [[DP-09]], [[GR-13]], [[ALG-04]], [[SRC-10]] |
| Graph Algorithms | 36 | day 296 | [[GR-01]], [[GR-02]] (295–304), [[GR-03]] (351–360) | [[GR-04]] (361–373), [[GR-05]] (383–388), [[GR-06]] (389–395), [[GR-07]] (661–673), [[GR-08]], [[GR-09]] (682–684), [[GR-10]] (940–953), [[GR-11]], [[GR-12]] |
| Tree Algorithms | 16 | day 305 | [[TR-01]] (305–310), [[TR-02]] (396–404) | [[TR-03]] (589–598), [[TR-04]] (599–606), [[TR-05]] (607–618), [[TR-06]], [[TR-07]] (887–898), [[TR-08]], [[TR-09]] |
| Dynamic Programming | 23 | day 312 | [[DP-01]] (311–320), [[DP-02]] (407–430) | [[DP-03]] (431–437), [[DP-04]] (619–628), [[DP-05]] (631–635), [[DP-07]] (647–660), [[DP-10]] |

### The map: sections of the later Ladder

| Section | Problems | First named | Read first | Go deeper |
|---|---:|---:|---|---|
| Construction Problems | 8 | day 331 | [[ADH-03]] (158–164), [[ADH-04]] (331–338) | [[ADH-06]] (515–526), [[ADH-08]] (758–773), [[ADH-10]] (1062–1089), [[ADH-11]], [[ADH-12]] |
| Interactive Problems | 6 | day 339 | [[ADH-05]] (339–340) | [[ADH-09]] (774–779), [[ADH-13]] |
| Advanced Graph Problems | 28 | day 359 | [[GR-06]], [[GR-07]], [[GR-09]], [[GR-11]] (954–957) | [[GR-08]], [[GR-10]], [[GR-12]] (1040–1046), [[GR-13]] (1215–1228), [[GR-14]], [[RARE-01]], [[RARE-02]], [[RARE-03]] |
| String Algorithms | 21 | day 495 | [[STR-01]] (114–120), [[STR-02]] (493–502) | [[STR-03]] (731–740), [[STR-04]] (960–975), [[STR-05]] (1296–1307), [[STR-06]] |
| Counting Problems | 18 | day 642 | [[CMB-01]], [[CMB-02]] (456–464), [[NT-03]] | [[CMB-04]] (697–708), [[CMB-05]] (988–998), [[DP-06]] (638–646), [[CMB-07]], [[ALG-05]] |
| Additional Problems I | 30 | day 786 | [[CON-04]], then the row of the section the problem looks like | any of the above |
| Geometry | 16 | day 793 | [[GEO-01]] (792–801) | [[GEO-02]] (1047–1058), [[GEO-03]] (1340–1347), [[GEO-04]] |
| Additional Problems II | 30 | day 1269 | [[CON-04]], then the row of the section the problem looks like | any of the above |

These tables are a map, not a ranking. The numbers in brackets are the Ladder days on which the article's block is taught, taken from the plan. For an article without days in brackets, check its own Ladder block or the table of contents. Supplemental Learn topics may also have no fixed Ladder dates.

**The totals.** In the local catalog, the 18 sections hold 400 problems. The three largest are Mathematics (37), Graph Algorithms (36) and Sorting and Searching (35). The two Additional Problems sets together hold 60 problems, fifteen percent of the local catalog, and they have no topic of their own. Treat them as mixed practice and classify each problem first.

### What each section tends to ask

A row of articles is easier to trust when you know what the section is about. In a sentence each:

- **Introductory Problems:** loops, counting, simulation, small constructions, brute force and simple maths. Many build on careful reading and basic arithmetic. Choose the integer type from the actual bounds.
- **Sorting and Searching:** sorting can reveal useful order: pairs, intervals, greedy choices, binary search and two pointers.
- **Dynamic Programming:** count or optimise over sequences, grids and sets of items, by defining a state and its transitions.
- **Graph Algorithms:** search, shortest paths, components, cycles, order and flows on roads and links.
- **Range Queries:** many questions on a row of numbers, with or without updates, answered by prefix sums or trees.
- **Tree Algorithms:** questions on a tree: depths, ancestors, distances, subtree values and paths.
- **Mathematics:** number theory, combinatorics, probability and modular arithmetic.
- **String Algorithms:** matching, borders, hashing, suffix structures and automata.
- **Geometry:** points, lines and polygons with integer coordinates and exact tests.
- **Advanced Techniques:** square-root tricks, bitsets, meet in the middle, convex hull tricks and other special tools.
- **Sliding Window Problems:** a window that moves along an array, with a statistic kept up to date.
- **Interactive Problems:** a conversation with the judge, where the number of questions is limited.
- **Bitwise Operations:** masks, xor, subsets as bits and linear bases.
- **Construction Problems:** you must build an answer, not count it, and any valid one is accepted.
- **Advanced Graph Problems:** strongly connected parts, matchings, flows, Euler tours and satisfiability.
- **Counting Problems:** large counts, often modulo a specified integer, by combinatorics or dynamic programming.
- **Additional Problems I and II:** a mix of everything, usually harder than the sections above.

Keep this list next to the table. When a problem sits in a section whose sentence does not fit it, trust the statement, not the section.

> [!booknote] Recognising a technique is a separate skill
> Competitive Programming 4 distinguishes familiar methods you can recall quickly from familiar methods you cannot yet implement, and from unfamiliar problems. Its categories can overlap. During a sweep, try to name two plausible approaches before using this map, then cross out one that fails the limits or a tiny example. See [[book:CP4-1:38|printed p. 8]] and [[book:CP4-1:39|printed p. 9]].

### Reading the "First named" column

The column gives the first Ladder day on which a problem of that section appears. It is **not** the day you must start the section, and it is not when the section is complete. It tells you how early the plan expects to meet the section. Introductory problems start on day 3, because they need only the basics. Dynamic Programming starts on day 312, after its first article. The two Additional sets start on days 786 and 1269, when you have already met many techniques. The first date describes Summit’s schedule. It cannot tell you the difficulty of every problem in that section.

### How to use the map, step by step

1. **Find the section** on the problem set page you took the problem from.
2. **Find its row.** Note the "First named" day and the two groups of articles.
3. **Compare with today's day.** Choose the candidate technique, then check its teaching day. A later article is a reason to defer if the missing prerequisite blocks progress. Other articles in the same row may be useful today.
4. **Pick by symptom**, not by the whole row:
   - *No idea at all:* read the "Read first" article from its beginning, and stop at the first idea that matches the statement.
   - *An idea, but too slow:* read the article on the right data structure or technique under "Go deeper".
   - *Wrong Answer on big tests:* read the debugging section first ([[CON-03.01]], [[CON-03.06]]), and then the "limits" part of the article.
   - *An idea I cannot code:* open the article's code part and re-type its smallest example before touching the problem again.
5. **Read after the box**, and close the article before you re-attempt the problem. The aim is to understand the technique, not to copy the code.
6. **Write the article in the log row** ([[CON-06.03]]).

### Example problem E1: Jonas on day 300

The statement: towns joined by roads with nonnegative lengths, *n* up to 100,000, find the cheapest way from the first town to the last.

- **Section:** Graph Algorithms. Row: first named day 296. Read first: GR-01, GR-02, GR-03. Go deeper: GR-04 and others.
- **Symptom:** no idea that fits the limits. A search over all trips is far too slow.
- **Day check:** the shortest-paths article is taught on days 361 to 373. It is day 300, so the article is not reached yet.
- **Decision:** park. Log row: outcome S, missing topic *shortest paths with weights*, article GR-04, return day 361. GR-02 is worth recalling now for unweighted graphs. GR-03 is scheduled after day 300 too, so save its extra search variants for later.

Two evenings of general reading are replaced by a half-minute lookup and a log row.

### Example 2: a statement about many range questions

The statement: a row of *n* warehouse shelves (up to 200,000) and *q* questions of the kind "how many boxes are on shelves a to b?", with some updates in between that change the count on one shelf.

- **Section:** Range Queries. First named day 135. Read first: DS-02 prefix sums.
- **Symptom:** the idea (prefix sums) is right when there are no updates, but is too slow with updates: each update breaks the table.
- **Day check:** Fenwick trees are on days 472 to 480 and the segment tree on days 481 to 492. If you are on day 300, those are later.
- **Decision:** solve the version without updates with DS-02 (if the problem is made of two versions, do the easy one first), and park the version with updates: *missing topic: a structure that supports update and query, article DS-07 or DS-08, return day 472*.

### Example 3: a problem in an Additional Problems set

The statement does not say what it is. That is normal in the Additional sets. Use the classification table first ([[CON-04.01]]): look at the limits ([[CON-04.02]]), find two or three candidate tags, and pick the section whose row matches best. Then use the row as in the steps above.

> [!why] Why the map goes by section and not by problem
> A list that says "problem 1234 needs Dijkstra" would turn the practice into a lookup. You would never learn to *see* the technique in a statement, and that is exactly the skill that decides contests. A map by section keeps one step for you: deciding which of the section's techniques fits. It also stays correct when a problem is replaced or the numbering changes, though the count and topic links may need updating when the catalog changes. The map is small enough to remember, and in a few weeks you will not need it for the early sections at all.

### Keeping the map honest

The map will drift out of date in small ways, and you can keep it useful with two habits. First, when you read an article because of a problem, write the article's ID in your log row. After a few weeks the rows show which articles you really use, and those are the ones to read twice. Second, when a section turns out to need an article that the map does not list, add it to your own copy of the row. Nothing is lost by writing in the margin, and the next sweep of the same section starts from a better table.

### What it costs

| Item | Amount |
|---|---|
| using the map | about 30 seconds to find the row, 2 minutes to pick the article |
| reading the article | 20 to 45 minutes for one section of an article |
| the first time through | each article is read once, in its place in the Ladder, so the map mostly points at articles you have already met |
| parking | a log row (about 1 minute) and a return day |

### Where the picture breaks

- **A lobby directory is always right.** The map is a guide. A problem may sit in one section and need the topic of another. The Additional sets do this on purpose, and the Advanced Techniques set borrows from many areas.
- **You can walk to the floor at any time.** An article is only useful once you have the basics before it. The days in brackets show the order, and an article taught later may need articles taught earlier.
- **The board lists companies, not what they do.** The map names articles, but you decide what the statement asks. Reading the statement well comes first ([[CON-01.02]]).
- **Buildings change slowly.** The Ladder may move a block, and new articles may appear. Use the days in the table as a guide and check the plan when a day matters.

### Common mistakes

> [!watch] Opening the map before thinking
> The row says "Shortest paths, GR-04", and the problem is half solved, but not by you. Recognising the method is exactly what you want to practise. Look at the map only when the timer has rung.

> [!watch] Reading the whole article
> You need to know why your search is too slow, and read forty pages. After that the evening is over. Choose one section by the symptom, read it, and go back to the problem with a concrete question.

> [!watch] Ignoring the day check
> Reading an article that is two phases ahead costs hours and teaches little, because it assumes what comes between. Park the problem and return on the day.

> [!watch] Treating the Additional sets as one more topic
> They have no topic. Classify the problem first ([[CON-04.01]]), then use the matching row.

> [!watch] Guessing the section from the title
> Titles can be misleading. Use the page you came from. If you reached the problem by a link, open the problem set and find the section of the problem.

> [!watch] Not writing down the article
> The log says "Range Queries: no idea". In a month you do not know what helped. Write the article, the section and the day of return into the same row: "DS-08.02, again on 14 May".

> [!watch] Following every link of a row
> The row for Graph Algorithms names many articles, and you open all of them. After two hours you have read a lot and solved nothing. The first column says what to read **first**. Take one article, find the section that fits your symptom, and go back to the problem.

### Check yourself

1. **Q1:** How many sections does the CSES problem set have, and how many problems in total?

<details class="answer">
<summary>Show answer</summary>

18 sections with 400 problems, counted in the local copy of the problem set.

</details>

2. **Q2:** Which section holds the most problems, and how many?

<details class="answer">
<summary>Show answer</summary>

Mathematics, with 37. Graph Algorithms has 36 and Sorting and Searching has 35.

</details>

3. **Q3:** You are on day 330 and a Dynamic Programming problem defeats you. The article DP-02 is taught on days 407 to 430. What do you do?

<details class="answer">
<summary>Show answer</summary>

Read DP-01 first (days 311 to 320, already taught), since it covers the basic states and transitions. If the problem needs the classics of DP-02, park it with the article and the return day 407.

</details>

4. **Q4:** Your program for a range problem is right but too slow. Which column of the map do you use, and why?

<details class="answer">
<summary>Show answer</summary>

"Go deeper". The idea is right and the cost is wrong, so you need a more efficient structure or technique, and those articles are listed there.

</details>

5. **Q5:** Why do the Additional Problems sets have no row of their own articles?

<details class="answer">
<summary>Show answer</summary>

They mix problems from all areas. A problem there must be classified first, and then the row of the matching section applies.

</details>

6. **Q6:** You have no idea at all for a problem from the section Sorting and Searching. What do you read, and what do you write down before you open anything?

<details class="answer">
<summary>Answer</summary>

First the time and one sentence on what you tried. Then the first article of that row, and in it only the section that fits. A log row without the attempt tells you nothing later.

</details>

### Variants and extensions

- **A map of your own.** After a sweep, add the problem numbers that gave you trouble to the row of their section. In a few weeks you have a private map.
- **A map by symptom.** Make a one-page table of the symptoms you meet and the article you used each time.
- **Sections in other sets.** USACO and AtCoder have no sections of this kind, but the same method works with tags ([[CON-04.03]]).

### What to practise next

- **Drill 1:** for the three sections you know least, read the row and write the first article you would open.
- **Drill 2:** pick a problem from an older log and find its row and symptom.
- **Drill 3:** write the days at which each Read first article is taught, and mark the ones that are still ahead of you.

### Quick recap

- The local CSES catalog snapshot has 18 sections and 400 problems in the local snapshot.
- The map links a section to the articles that teach what it asks, with the days they are taught.
- Open the map after the time box, choose by symptom, and check the day.
- When a prerequisite blocks you, schedule the deferred problem for its teaching day.
- The Additional Problems sets have no topic; classify first.
- The map points to the article, and you do the seeing.
