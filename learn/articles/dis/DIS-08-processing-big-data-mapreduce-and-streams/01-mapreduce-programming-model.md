---
id: DIS-08.01
title: "The MapReduce programming model, combiners and skew"
level: L1
hard: false
prereqs: ["DIS-02.01 (forward)", "DIS-07.01"]
cues: ["MapReduce", "map", "reduce", "shuffle and sort", "combiner", "straggler", "speculative execution", "data skew", "salted reduce"]
---

Google's **MapReduce** paper (Dean & Ghemawat, 2004) popularized a simple functional contract that lets engineers process petabytes across thousands of commodity machines without ever writing socket, retry, or scheduling code.

![MapReduce pipeline from HDFS input splits through Map, Shuffle and Sort, Reduce, and Output](img/overview.svg)

### The four stages: Map → Combine → Shuffle/Sort → Reduce

Users write only two pure functions:
- **`map(in_key, in_val) -> list[(k, v)]`**
- **`reduce(k, iter[v]) -> list[(k, out_v)]`**

```text
Input splits       Map phase         (Combiner)    Shuffle & Sort        Reduce phase
"a b a"     --->  (a,1)(b,1)(a,1) -> (a,2)(b,1) \   (a, [2, 1])  --->   (a, 3)
"a c c"     --->  (a,1)(c,1)(c,1) -> (a,1)(c,2) /   (b, [1])     --->   (b, 1)
                                                    (c, [2])     --->   (c, 2)
```

Between Map and Reduce sits the heavy **Shuffle & Sort**: each mapper partitions its outputs by `hash(k) % R`, and every reducer pulls its slice over the network from *all* mappers, externally sorting/grouping identical keys together!

### Combiners and algebraic safety

A **combiner** runs the reduce logic locally on each mapper's output *before* the network shuffle — slashing network bytes dramatically for Zipfian data (like word count where `"the"` appears millions of times!).

**Safety rule:** A combiner may run **zero, one, or many times**. Therefore, it is valid **only** when the operation is **associative, commutative, and type-preserving**:
- **Valid:** `sum`, `count`, `min`, `max`, set union.
- **Invalid:** raw `mean(values)`! (`mean(mean(1,2), 3) = 2.25 ≠ 2.0`). **Fix:** emit **`(sum, count)` pairs** (`(3, 2) + (3, 1) = (6, 3) → 2.0`)!

```python
from collections import defaultdict

def mapreduce(docs, mapper, reducer, combiner=None):
    shuffled = defaultdict(list)
    for doc_id, text in docs:
        local = defaultdict(list)
        for k, v in mapper(doc_id, text):
            local[k].append(v)
        for k, vals in local.items():
            emitted = combiner(k, vals) if combiner else [(k, v) for v in vals]
            for ek, ev in emitted:
                shuffled[ek].append(ev)
    out = {}
    for k in sorted(shuffled):
        for ok, ov in reducer(k, shuffled[k]):
            out[ok] = ov
    return out

res = mapreduce(
    [(1, "to be or not to be"), (2, "to be")],
    lambda _, t: [(w, 1) for w in t.split()],
    lambda w, vs: [(w, sum(vs))],
    combiner=lambda w, vs: [(w, sum(vs))],
)
print(res)  # {'be': 3, 'not': 1, 'or': 1, 'to': 3}
```

### Stragglers, speculative execution and skew

Because a job cannot finish until its **very last task** completes, one sluggish machine (failing disk, noisy neighbor, thermal throttling — a **straggler**) drags down the entire cluster.
- **Speculative execution (backup tasks):** Once ~95% of tasks finish, the coordinator launches duplicate copies of the remaining slow tasks on idle machines and takes whichever finishes **first**!
- **Skew (hot keys):** Speculative execution *cannot* fix a reducer stuck on 10 GB of key `NULL` or a bot user! **Fix with two-stage salted aggregation:** append random salt `0..S-1` to hot keys in round 1 (spreading load across `S` reducers), then sum the `S` partial aggregates in round 2.

<details class="answer">
<summary>Check: Can you safely use `combiner = mean` when computing average latency per endpoint in MapReduce? Why or why not?</summary>

**No.** Arithmetic mean is neither associative nor distributive over arbitrary partition sizes (`mean([10, 20, 30]) = 20`, whereas `mean([mean([10, 20]), 30]) = 22.5`). Emit `(sum_latency, count)` tuples instead, combine by component-wise addition, and divide `sum / count` strictly inside the final reducer.
</details>
