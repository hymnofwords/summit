## The 60-second version

Most systems fail at **key management**, not mathematics. Make keys at random, deliver them safely, give each one job, store them away from the data, replace them on a schedule, and destroy them when done. Plan for the day one leaks, because a plan written during the emergency is always worse than one written before it.

![A key is made, delivered, used, replaced and destroyed.](img/idea.svg)

## Use this when

A design says "we encrypt it" and you need to know where the keys are.

**Not this topic:** certificates in detail are [[KEY-03]].

### Which key opens last year's backup?

A club changes its storage key every January. In March someone needs a photo from December. The new key works for today's photos. Why might the old photo still need special handling?

Rotation changes which key protects new data. Older copies may still need their original key until they have been migrated. A key identifier tells the recovery service which protected key to request. Before retiring a key, account for backups as well as live files. A successful recovery test is stronger evidence than a list of filenames.

## When you're stuck on a problem like this

Make a table with one row per key: who creates it, where it lives, who can use it, how long it lasts, and what happens if it leaks.

<details class="answer">
<summary>An old key is marked inactive. Does that mean it can safely be erased?</summary>

Inactive may mean that new writes have stopped using it. Check whether old records, backups or pending migrations still depend on it. The answer comes from the data inventory and recovery tests.
</details>

## Cheat card

| stage | question |
|---|---|
| make | is it really random? |
| move | who could copy it? |
| use | one purpose only? |
| change | can it rotate without downtime? |
| end | are all copies gone? |
