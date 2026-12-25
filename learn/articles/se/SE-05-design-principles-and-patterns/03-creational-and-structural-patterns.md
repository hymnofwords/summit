---
id: SE-05.03
title: "Creational and structural patterns"
level: L3
hard: false
prereqs: ["SE-05.02"]
cues: ["creational patterns", "structural patterns", "Factory", "Builder", "Singleton", "Adapter", "Decorator", "Facade", "Proxy", "Gang of Four"]
---

Design patterns give teams a **shared vocabulary**: saying *"wrap Stripe behind an Adapter"* communicates an entire structure in four words. Here are the high-value **creational** (how objects are built) and **structural** (how objects are wired) patterns you will actually use in real codebases.

### Creational patterns

| pattern | problem it solves | real-world example |
|---|---|---|
| **Factory / Factory Method** | hide messy conditional construction or subtype choice behind one clean constructor function | `create_storage_backend(config)` returning S3, GCS, or local disk backend |
| **Builder** | construct an object with many optional/ordered parameters safely without telescoping constructors | building complex HTTP requests, SQL queries, or test fixtures (`OrderBuilder().with_item(...).paid().build()`) |
| **Singleton** | *(use very sparingly!)* guarantee exactly one instance | config snapshot or connection pool—**never** sneak it in as hidden global state! Inject it instead so tests stay isolated |

*(In Python/JS/Rust, keyword defaults, dataclasses, and functional options often replace formal GoF Builder boilerplate cleanly!)*

### Structural patterns

- **Adapter (wrapper):** translates an awkward external interface into the exact clean interface *your* domain expects. Essential for isolating vendor SDKs (Stripe, AWS, Twilio) so switching providers or testing with fakes touches **one file**!
  ```python
  class StripeAdapter:
      def __init__(self, sdk_client):
          self._sdk = sdk_client

      def charge(self, amount_cents, currency, card_token):
          res = self._sdk.charges.create(amount=amount_cents, currency=currency, source=card_token)
          return Receipt(id=res.id, ok=(res.status == "succeeded"))
  ```
- **Decorator:** wraps an object implementing the *same* interface to layer cross-cutting behaviour (caching, logging, retries, metrics, rate limiting) **dynamically** without subclass explosion (`RetryingClient(LoggingClient(HttpClient()))`)!
- **Facade:** offers one calm, simple entry point over a noisy subsystem of 10 cooperating classes (e.g., `MediaConverter.to_mp4(path)` coordinating demuxer, codec, scaler, and muxer).
- **Proxy:** shares the same interface as the real subject to control access, enforce permissions, lazy-load heavy data, or forward transparently over RPC/network (e.g., ORM lazy relation proxies, reverse proxies).

> [!why] Adapter vs Facade vs Decorator vs Proxy (never confuse them!)
> - **Adapter** *changes* the interface (vendor shape $\to$ your shape).
> - **Facade** *simplifies* a whole group of interfaces into one convenient entry.
> - **Decorator** *keeps* the same interface and **adds layered behaviour**.
> - **Proxy** *keeps* the same interface and **gates/defers access** to the real object.

> [!pause] Pause and check
> You need to support retry-on-503, request-duration logging, AND optional response caching around an HTTP API client—in any combination—without writing `RetryingCachedLoggingHttpClient` subclasses. Which pattern fits cleanly?
> <details class="answer">
> <summary>Reveal answer</summary>
> **Decorator!** Wrap a shared `HttpClient` interface with small composable wrappers (`RetryDecorator`, `LoggingDecorator`, `CacheDecorator`) that can be stacked in any order—even testing each one independently!
> </details>
