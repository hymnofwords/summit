---
id: DIS-08.03
title: "Stream processing: event time, windows and watermarks"
level: L2
hard: true
prereqs: ["DIS-04.01", "DIS-08.01"]
cues: ["stream processing", "event time", "processing time", "tumbling window", "sliding window", "session window", "watermark", "late data", "allowed lateness"]
---

Batch systems assume input is **bounded** (*"yesterday's logs are complete; start the job"*). Real businesses generate **unbounded streams** (clicks, payments, telemetry) and want answers in **seconds**, not tomorrow morning — while coping with **out-of-order and delayed events**!

### Event time vs processing time (the cardinal distinction)

1. **Event time:** Timestamp recorded when the event **actually occurred** at the source (e.g., phone records swipe at `12:00:05`).
2. **Ingestion time:** When the event entered Kafka/broker.
3. **Processing time:** Local wall clock of the stream worker when processing the record (e.g., phone drove through a tunnel, uploaded at `12:14:22`!).

If you bucket events using **processing time**, offline bursts, GC pauses, and Kafka backfills silently shove events into the **wrong time window**! Correct analytics **always group by event time**.

### Three core window types

| Window | Definition | Example |
|---|---|---|
| **Tumbling** | Fixed-size, **non-overlapping** contiguous buckets | Count requests per 1-minute bucket `[12:00, 12:01)`, `[12:01, 12:02)` |
| **Sliding / Hopping** | Fixed-size, **overlapping** (size $W$, slide step $S < W$) | 5-minute moving average updated every 10 seconds |
| **Session** | Per-key dynamic gap-based bursts (**inactivity gap $G$**) | Group a user's clicks separated by `< 30 min` idle gap |

### Watermarks: deciding when an event-time window is "done"

In an unbounded distributed stream, **you never know for sure that no older event is still in transit**! A **watermark $W(t)$** is a monotonically advancing timestamp token embedded in the stream asserting:
> *"We believe all events with `event_time < t` have arrived — windows ending at or before `t` may now emit!"*

Common heuristic (bounded out-of-orderness):
$$W = \max(\text{seen event\_time}) - \text{max\_delay}$$
Choosing `max_delay` is a direct **latency vs completeness** knob:
- **Too small (0 s):** Fast answers, **drops or misses out-of-order data**.
- **Too large (10 min):** Very accurate, **adds 10 min delay before emitting results**.

### Late data, allowed lateness and triggers

Even with a good watermark, mobile events occasionally arrive *after* `W` passed their window end! Google's **Dataflow model** decouples four orthogonal questions:
1. **What** are you computing? (sum, unique count)
2. **Where** in event time? (tumbling / sliding / session window)
3. **When** in processing time to emit? (early speculative trigger, on-time at watermark, **late retractions/updates** during **`allowed_lateness`**)
4. **How** do refinements relate? (accumulating totals vs discarding deltas)

<details class="answer">
<summary>Check: An operator uses a 1-minute tumbling window (`[12:00, 12:01)`) with watermark lag `max_delay = 15 s`. Events arrive with timestamps `12:00:50`, `12:01:12`, `12:01:18`. When does `[12:00, 12:01)` close and emit?</summary>

- After `12:01:12`: watermark = `12:01:12 - 15 s = 12:00:57 < 12:01:00` (window stays **open**!).
- After **`12:01:18`**: watermark = `12:01:18 - 15 s = 12:01:03 >= 12:01:00` → window `[12:00, 12:01)` **triggers and emits!**
</details>
