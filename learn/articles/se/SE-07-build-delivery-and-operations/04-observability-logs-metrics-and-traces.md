---
id: SE-07.04
title: "Observability: logs, metrics and traces"
level: L3
hard: false
prereqs: ["SE-07.02"]
cues: ["observability", "structured logging", "metrics", "RED metrics", "USE metrics", "histogram", "cardinality explosion", "distributed tracing", "OpenTelemetry", "trace_id", "span", "correlation ID"]
---

**Monitoring** answers *"is the system broken right now?"* (known failure modes). **Observability** lets you ask *arbitrary new questions* about internal state from the outside—so you can debug brand-new failure modes without redeploying debug prints!

### The three core signals (and how they connect via `trace_id`)

#### 1. Metrics (fast numeric time series)
Cheap aggregated numbers sampled over time—ideal for dashboards and alerting!
- **Counter:** only goes up (`http_requests_total`, `payments_failed_total`).
- **Gauge:** goes up and down (`active_db_connections`, `queue_depth`).
- **Histogram:** distribution buckets letting you compute **p50, p95, p99** latency! *(Never rely on averages!)*

Use two proven frameworks:
- **RED (for services/APIs):** **R**ate (req/s), **E**rrors (failure %), **D**uration (latency histogram).
- **USE (for resources—CPU, RAM, disk, pools):** **U**tilization, **S**aturation (queue waiting), **E**rrors.

> [!watch] High-cardinality metric label explosion!
> Putting **`user_id`**, **`order_id`**, or raw URL paths with IDs (`/users/48291/orders`) as metric labels creates **millions of separate time series** and crashes your Prometheus/metrics backend! Keep metric labels strictly **bounded** (`method`, `route_template="/users/:id"`, `status_class="5xx"`). Put high-cardinality IDs inside **logs and traces** instead!

#### 2. Structured Logging (rich event records)
Replace free-form strings (`"Error charging user 42"`) with **structured JSON lines** written to `stdout` so log aggregators can query exact fields cleanly:

```text
{"ts":"2026-12-25T10:15:02Z","level":"error","event":"payment_failed","trace_id":"4bf92f35...","order_id":"ord_901","provider":"stripe","reason":"timeout","duration_ms":3004}
```

**Never log secrets, passwords, raw credit cards, session tokens, or unredacted PII!**

#### 3. Distributed Tracing (connecting the dots across hops)
When one checkout request hops `Gateway -> OrderService -> Postgres -> InventoryService -> Stripe`, a single **`trace_id`** propagates automatically via HTTP header (`traceparent` — **W3C Trace Context / OpenTelemetry**). Each hop emits a **span** (`start_time, duration, parent_span_id, tags`).

Opening that one trace renders a waterfall timeline instantly revealing *which exact downstream call or SQL query ate 2.8 seconds out of 3.0 seconds*!

### How the three work together during debugging
1. **Metric alert fires:** *"Checkout p99 spiked from 200 ms to 2.5 s."*
2. **Trace exemplar:** click one slow sample trace from the histogram $\to$ waterfall shows `inventory_db_lock_wait` took 2.3 s!
3. **Correlated logs:** filter logs by that `trace_id` $\to$ read exact error context, lock query, and retries!

> [!pause] Pause and check
> Why should an HTTP service emit metric label `route="/orders/:id"` instead of `route="/orders/10294"`, while still including `"order_id": "10294"` inside structured logs and trace spans?
> <details class="answer">
> <summary>Reveal answer</summary>
> Time-series metrics backends create a separate indexed series for *every unique label combination*—millions of order IDs cause an **out-of-memory cardinality explosion**. Log search engines (inverted indexes, [[DB-09]]) and sampled trace stores are built specifically for high-cardinality filtering on `order_id` and `trace_id`!
> </details>
