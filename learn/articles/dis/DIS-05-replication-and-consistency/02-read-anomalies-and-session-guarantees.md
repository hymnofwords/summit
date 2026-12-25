---
id: DIS-05.02
title: "Replication lag anomalies and session guarantees"
level: L2
hard: false
prereqs: ["DIS-05.01"]
cues: ["replication lag", "eventual consistency", "read-your-writes", "monotonic reads", "monotonic writes", "writes-follow-reads"]
---

Adding async read followers scales read throughput effortlessly — until replication lag jumps from 5 ms to 10 seconds during a batch import or traffic spike. Under **eventual consistency**, followers merely promise to converge *eventually* once writes stop. Between now and then, users witness bizarre anomalies.

### The four classic session guarantees (Terry et al., 1994)

| Guarantee | Anomaly prevented | How to implement cleanly |
|---|---|---|
| **Read-your-writes** (Read-after-write) | User submits a comment, reloads, and **their own comment disappears** | Route reads of *user-editable* data to leader; OR keep a client `last_write_ts/LSN` for 1 min and only read followers with `follower_lsn >= last_write_lsn` |
| **Monotonic reads** | User refreshes twice: first hits fresh Follower A (sees comment), second hits lagging Follower B (**comment vanishes — time runs backward!**) | Pin each user session to one replica (sticky routing / hash of `user_id`), or advance a session `min_lsn` watermark |
| **Monotonic writes** | Write 1 ("create post") goes to Replica A; Write 2 ("add tag") hits Replica B first and fails / applies out of order | Route all writes from one session to the same leader (or attach causal sequence tokens) |
| **Writes-follow-reads** (Consistent prefix) | Observer sees an **answer before the question** because two sharded logs replicated at different speeds | Write causal partitions sequentially or attach causal metadata/vector tokens (`read_lsn`) before accepting dependent replies |

### Concrete pattern: LSN-pinned read-your-writes

Every write to the primary returns a monotonic **Log Sequence Number (`lsn`)** to the client (e.g., stored in an HTTP cookie or response header). On the next read:

```python
def read_with_ryow(key: str, min_lsn: int, primary, replicas):
    for r in replicas:
        if r.applied_lsn >= min_lsn:
            return r.get(key)
    # Fallback: replicas are lagging behind this user's own write
    return primary.get(key)
```

Most reads still offload safely to nearby read replicas; only the tiny window right after a user's *own* mutation falls back to the primary (or waits a few ms for catch-up).

> [!watch] Cross-device read-your-writes
> Storing `last_write_lsn` solely in browser `localStorage` fails when a user edits a setting on their phone and immediately refreshes their laptop! Cross-device consistency requires storing the watermark server-side (keyed by `user_id`) or routing reads to the home-region primary.

<details class="answer">
<summary>Check: A user reloads a social feed and sees a post, reloads 1 second later and the post is gone, then reloads again and it reappears. Which guarantee was violated, and what is a one-line fix?</summary>

**Monotonic reads** were violated (the load balancer bounced reads between a fresh replica and a lagging replica). Fix by **sticky session routing** (hash `user_id` to a consistent healthy replica) or enforcing a monotonically advancing `seen_lsn` cursor.
</details>
