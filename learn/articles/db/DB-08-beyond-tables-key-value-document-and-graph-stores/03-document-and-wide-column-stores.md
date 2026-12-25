---
id: DB-08.03
title: "Document and wide-column stores"
level: L3
hard: false
prereqs: ["DB-08.01"]
cues: ["document database", "MongoDB", "BSON", "JSONB", "embedding vs referencing", "wide-column store", "column family", "partition key", "clustering key", "Cassandra", "Bigtable", "hot partition"]
---

Between tiny opaque key-value blobs and full normalized relational tables sit two enormously popular NoSQL families: **document stores** and **wide-column stores**.

### Document databases (MongoDB, CouchDB, Firestore)

A **document database** organizes records into **collections** of self-describing nested documents (JSON, BSON, or similar):

```text
{
  "_id": "ord_901",
  "customer_id": "cust_42",
  "status": "paid",
  "items": [
    { "sku": "BK-10", "title": "River Maps", "qty": 1, "price": 350 },
    { "sku": "BK-22", "title": "Cold Harbour", "qty": 2, "price": 500 }
  ],
  "shipping": { "city": "Pune", "pin": "411001" }
}
```

#### The central design choice: embed versus reference

| strategy | best when | downside |
|---|---|---|
| **Embed** nested sub-document | $1:1$ or bounded $1:$few owned data always read together (order items, address) | unbounded arrays bloat documents (MongoDB caps at 16 MiB!); updating shared info touches many docs |
| **Reference** by ID (like a FK) | $N:M$ relationships, frequently changing shared entities (author bio, user profile) | requires extra round-trips or `$lookup` (server-side join) |

Because single-document updates are atomic in MongoDB (and newer versions add multi-document ACID transactions at higher coordination cost), modeling **aggregates that fit inside one document** unlocks fast reads with strong local atomicity.

*(Note: Document stores use B-tree/WiredTiger indexes for secondary queries on nested fields like `shipping.city`—exactly the same index trade-offs as [[DB-04]]!)*

### Wide-column (column-family) stores (Cassandra, ScyllaDB, Bigtable)

Do **not** confuse **wide-column stores** (Cassandra/Bigtable) with **columnar OLAP warehouses** (ClickHouse/Parquet)! Wide-column stores are distributed **row-oriented** key-value databases with a two-part primary key:

`PRIMARY KEY ((partition_key), clustering_key_1, clustering_key_2)`

- **Partition key:** hashed to pick *which node/shard* owns the row (for horizontal scale).
- **Clustering keys:** determine the **sorted order of rows inside that partition** (backed by LSM-tree SSTables!).

```sql
-- Cassandra CQL: time-ordered messages per chat room
CREATE TABLE messages_by_room (
    room_id    TEXT,
    sent_at    TIMESTAMP,
    msg_id     UUID,
    author_id  TEXT,
    body       TEXT,
    PRIMARY KEY ((room_id), sent_at, msg_id)
) WITH CLUSTERING ORDER BY (sent_at DESC);
```

Fetching the 50 newest messages in `room_42` hits **one single node** and performs **one contiguous SSTable range read**—no matter whether the database holds 100 billion total messages!

> [!watch] Two deadly wide-column mistakes
> 1. **Querying without the partition key:** triggers a slow cluster-wide scatter-gather scan (often rejected outright!). To query messages *by author*, create a **second denormalized table** `messages_by_author` and write to both!
> 2. **Hot / unbounded partitions:** putting `date` alone as a partition key funnels *today's entire global write traffic* onto one single server, and letting a viral room accumulate millions of rows inside one partition breaks compaction and memory. Add a bucket suffix like `(room_id, year_month)`!

> [!pause] Pause and check
> In a document store holding a social network's `users` and `posts`, should a user's posts be **embedded** inside the `user` document or stored in a separate `posts` collection referencing `author_id`?
> <details class="answer">
> <summary>Reveal answer</summary>
> Store `posts` in a **separate collection** referencing `author_id`. A user can write tens of thousands of posts (unbounded growth hitting document size limits and constant rewrites of the huge user document on every new post), and posts are queried/paginated independently of the user profile.
> </details>
