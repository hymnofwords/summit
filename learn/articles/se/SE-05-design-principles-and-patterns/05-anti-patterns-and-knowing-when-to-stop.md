---
id: SE-05.05
title: "Anti-patterns and knowing when to stop"
level: L4
hard: false
prereqs: ["SE-05.04"]
cues: ["anti-pattern", "God object", "over-engineering", "YAGNI", "KISS", "speculative generality", "lasagna architecture", "singleton abuse", "pattern fever"]
---

Every novice learns design patterns and wants to use **all twenty-three** inside a 200-line CRUD app. Senior engineers know that **every pattern carries indirection cost**—extra files, extra types, extra jumps to debug—so they apply patterns strictly to cure *real, observed pain*.

### Six common anti-patterns to spot early

| anti-pattern | symptom | healthier alternative |
|---|---|---|
| **God Object / Blob** | one 3,000-line `AppManager` knowing DB, auth, billing, emails, and formatting | split along cohesive domain boundaries ([[SE-05.01]]) |
| **Speculative Generality** | `AbstractEventBusFactoryProvider` built for "someday maybe we'll switch clouds" | build the simplest concrete version (**YAGNI**); refactor when requirement #2 arrives |
| **Lasagna Architecture** | 7 thin pass-through layers (`Controller -> Facade -> Service -> Handler -> Manager -> Repo -> DAO`) changing one field requires editing all 7! | keep layers **deep** and few (usually 2–3!) |
| **Singleton / Global State Abuse** | hidden mutable globals making tests bleed into each other and blocking concurrency | construct once at app startup (`main`) and pass explicitly |
| **Anemic / Stringly-Typed Data** | passing raw `dict[str, Any]` and status strings `"pnding"` everywhere | use typed structs/dataclasses/enums with invariants |
| **Golden Hammer** | using one favourite tool/pattern (microservices, event sourcing, Singleton) for every problem | pick simplest design matching actual constraints |

### KISS, YAGNI, and the Rule of Three

- **KISS (Keep It Simple, Stupid):** the cleanest solution is the simplest one that meets current requirements reliably and clearly. Cleverness is a liability at 3 AM.
- **YAGNI (You Aren't Gonna Need It):** don't build flexibility for hypothetical future requirements—you usually guess the axis of change wrong, and the unused abstraction slows down *today's* features!
- **Rule of Three:** tolerate a small snippet of duplication once or twice. On the **third** real occurrence, you finally see *what varies and what stays constant*—extract the clean abstraction then!

> [!why] Design evolves best *reactively* on small seams
> You rarely know the perfect abstraction on day 1. Write clear, well-tested, flat code first; keep external I/O behind tiny seams; and **refactor into a pattern the moment real duplication or rigidity appears**. Simple code is far easier to turn into a pattern later than an over-engineered pattern is to untangle!

> [!pause] Pause and check
> A developer creates `IUserService`, `UserServiceImpl`, `IUserRepository`, and `UserRepositoryImpl` for a small microservice that will only ever have one implementation of each—just "because clean architecture says to use interfaces everywhere." What is the downside?
> <details class="answer">
> <summary>Reveal answer</summary>
> **Unnecessary shallow indirection:** doubling files and boilerplate, breaking "Go to Definition" navigation (lands on the interface instead of code), and violating **YAGNI**. Define interfaces where **multiple real implementations or meaningful boundary seams** exist (e.g., an external payment gateway or repo seam if unit-tested with a fake)—and skip pointless 1:1 `IFoo`/`FooImpl` pairs!
> </details>
