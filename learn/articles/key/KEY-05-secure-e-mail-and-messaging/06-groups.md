---
id: KEY-05.06
title: "Groups"
level: L6
hard: false
prereqs: [KEY-05.05]
cues: ["group messaging", "sender keys", "MLS", "TreeKEM", "multiple devices"]
---

- **Fan-out:** encrypt separately to every member. Simple, strong, cost grows with size.
- **Sender keys:** each member has a sending chain shared with the group; one encryption per message, but healing after a leak needs new keys for all.
- **MLS** (RFC 9420): members sit in a tree, and a change updates only one path, about $\log_2 n$ work.

Each extra **device** acts like a member. Reporting abuse without weakening encryption, and hiding who is in a group, are open design problems.

#### Example: cost of adding a member

```python
from math import ceil, log2
for n in (10, 1000, 100000):
    print(n, 'pairwise', n - 1, '| sender keys', n, '| tree', ceil(log2(n)))
```

```output
10 pairwise 9 | sender keys 10 | tree 4
1000 pairwise 999 | sender keys 1000 | tree 10
100000 pairwise 99999 | sender keys 100000 | tree 17
```

> [!watch] Removing a member but keeping the old keys
> They continue to read.

### Check yourself

<details class="answer">
<summary>Why is a tree cheaper?</summary>

Only the keys along one path change.
</details>

<details class="answer">
<summary>What is the drawback of fan-out?</summary>

Work grows with the number of members.
</details>
