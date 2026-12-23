---
id: REF-15.011
title: "Interviews beyond algorithms: several threads, system design, patterns and tools"
level: L8
book: EPI
pages: [1, 1]
---

> [!pause] Not needed for contests
> In a job interview, algorithm problems are only one part. The second half is often a talk without a right answer.

*Elements of Programming Interviews* closes with chapters on threads, on design, on object patterns and on tools. For each we take one question and show what a good answer contains.

> [!picture] Planning a wedding for 200
> No formula tells you the right menu. A good planner is recognised by the questions.
>
> | Wedding | System design |
> |---|---|
> | "How many guests? Any children?" | "How many users? How many at once?" |
> | A sketch of the hall before the flowers | A rough picture before the details |
> | What if it rains? | What if a machine fails? |
> | More money or a smaller hall | Trade-offs, said aloud |

### Threads: a timer

**Question.** Build a class that runs tasks at given times. A task can be cancelled as long as it has not started.

**Answer in two parts.** First the data: a heap ordered by time gives the next task; a hash table leads from the name to the place in the heap, so that cancelling is quick. Then the threads: one thread sleeps until the time of the topmost task. If someone inserts an earlier one, he must be **woken**, otherwise he sleeps too long. A single lock guards both structures.

The general advice in the book: begin with a version that locks too much and is surely right. Then allow more to happen at once, step by step. And always assume that the scheduler is your enemy: it interrupts you at the worst moment.

**Worked example.** At time 0 tasks A (at 10) and B (at 20) are inserted. The thread sleeps until 10. At time 3 comes C for time 5. It is the new top, so wake the thread; it now sleeps until 5. At time 4, C is cancelled: remove it from the heap, wake the thread, it sleeps until 10. At 10, A runs. Without waking at time 3, C would have started 5 too late.

### Design: finding copied videos

**Question.** A site has millions of videos. A studio sends in its own films. Which uploads are copies?

**First thoughts.** Comparing files byte by byte fails: a copy has another size, another format, perhaps a border. So one compares not files but **fingerprints** that survive such changes.

1. **Bring to a common form:** same size, same number of frames per second.
2. **Signature:** for each frame a few bits, such as "brighter than the last one?" or the brightness of nine fields.
3. **Search:** cut the bit sequences into pieces of, say, ten seconds. Store each piece in a hash table with the video and the time. A new video looks up its pieces. Many hits with the same shift in time mean a copy.
4. **Tolerance:** a few wrong bits must not matter. So use several signatures, or look up neighbours as well.
5. **People:** let users report, check doubtful cases by hand, let owners object.

A rough count belongs to it: 10 million videos of 5 minutes are 30 pieces each, together 300 million entries. With 16 bytes each that is about 5 GB: it fits in the memory of one computer. Such a sentence is worth more in an interview than any buzzword.

### A checklist for design questions

- **Requirements:** What must it do, and what not? Who uses it?
- **Amounts:** requests per second, storage per year. Round generously.
- **Rough picture:** three to five boxes with arrows.
- **Data:** What is stored, and by which key is it looked up?
- **Bottleneck:** What breaks first at ten times the load?
- **Means against it:** copies for reading (replicas), splitting by key (sharding), short memory for frequent things (cache), a queue in front of slow work.
- **Failure:** What do users see if one box is down?

**Splitting by key.** With `hash(key) mod 10` on ten machines, nearly everything moves if an eleventh is added: about 10 of 11 keys. **Consistent hashing** places machines and keys on a ring; each key belongs to the next machine clockwise. A new machine takes over only a part of one neighbour's keys: on average 1 of 11.

### Patterns for objects

A pattern is a proven answer to a frequent question about **structure**. Four that create objects:

- **Builder:** an object with many settings is put together step by step and checked at the end. Otherwise you have constructors with eight numbers in which nobody knows what the fifth means.
- **Static factory:** a function with a speaking name creates it: `Colour::from_hex("#ff0000")`. It may also return an object that exists already.
- **Factory method:** the base class describes the procedure and leaves one step open. A maze game builds rooms with `make_room()`; the subclass "magic maze" makes magic rooms.
- **Abstract factory:** creates whole families that belong together, such as window, button and menu in one style.

Three more that you meet every day: **Observer** (whoever signs up is told about changes), **Strategy** (the changing part is passed in: that is what your comparator for `sort` does), **Decorator** (wraps an object and adds something, such as buffering around a file).

A pattern without a problem is ballast. If you name one, say which change it makes easier.

### Pointers and references, a favourite question

- A pointer is a variable with an address. It can be changed, can be `nullptr`, and has an address itself.
- A reference is a second name. It is bound once; an assignment changes the object behind it.
- So: a reference if there is always an object, a pointer if there may be none. For ownership, a smart pointer. Details in [[LNG-13.02]].

### Tools

**Merging in version control.** Two people change the same file. A three-way merge compares both versions with their common ancestor. If only one changed a line, that change wins. If both did, there is a conflict.

It works on **lines** and knows nothing of meaning. Ancestor: `if (n % 2 == 0) m = n / 2;`. One person adds `else m = (n − 1) / 2;`, the other writes `m = n / 2;` for all cases. Both are right, since whole division rounds down. Merged by lines, nonsense can come out. Worse is a merge **without** a conflict: Anna renames a function, Ben adds a new call with the old name elsewhere. No line is shared, but the program does not compile. So after each merge: build and test.

**Other questions of this kind:** What does a build tool do? It knows which file depends on which, and builds only what has changed: a topological order ([[GR-06.01]]). What happens when you type an address in a browser? Name look-up, connection, request, answer, display: tell it in one minute and offer to go deeper at any point.

**1. Understanding.** Why does the timer thread have to be woken when an earlier task is inserted?

<details class="answer">
<summary>Answer</summary>

It sleeps until the time that was the earliest when it fell asleep. It does not see the heap while sleeping.

</details>

**2. Transfer.** A site shows the ten most-read articles. A million readers at once. What do you store and where?

<details class="answer">
<summary>Answer</summary>

The list need not be exact to the second. Count in several places, add up every ten seconds, keep the finished list in a cache, and let all readers read only that. A trade-off: slightly old for very fast.

</details>

> [!watch] Drawing boxes before asking
> Whoever starts with "I take Kafka and five services" has not understood what the site shall do. Three questions first.
