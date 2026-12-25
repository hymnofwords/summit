# Lab solution

```python
class Matcher:
    """Price-time matching. Every change to the book leaves as a numbered message."""
    def __init__(self):
        self.orders, self.fills, self.messages, self.arrival = {}, [], [], 0

    def tell(self, kind, *data):
        self.messages.append((len(self.messages) + 1, kind, *data))

    def new(self, side, name, qty, price):
        while qty:
            rivals = [(p if side == "buy" else -p, when, n) for n, (s, q, p, when) in self.orders.items()
                      if s != side and (p <= price if side == "buy" else p >= price)]
            if not rivals:
                break
            best = min(rivals)[2]                       # best price first, then oldest
            s, q, p, when = self.orders[best]
            traded = min(qty, q)
            qty -= traded
            self.fills.append((name, best, traded, p))
            self.reduce(best, traded)
        if qty:
            self.arrival += 1
            self.orders[name] = (side, qty, price, self.arrival)
            self.tell("add", name, side, qty, price)

    def reduce(self, name, by):
        s, q, p, when = self.orders[name]
        if q > by:
            self.orders[name] = (s, q - by, p, when)
        else:
            del self.orders[name]
        self.tell("reduce", name, by)

    def replace(self, old, name, qty, price):
        side, q, *_ = self.orders[old]
        self.reduce(old, q)
        self.new(side, name, qty, price)

class Reader:
    def __init__(self):
        self.book, self.last = {}, 0

    def apply(self, message):
        number, kind, name, *data = message
        if number != self.last + 1:
            raise ValueError(f"expected message {self.last + 1}, got {number}: stop and rebuild the book")
        self.last = number
        if kind == "add":
            self.book[name] = tuple(data)
        else:
            side, q, p = self.book.pop(name)
            if q > data[0]:
                self.book[name] = (side, q - data[0], p)

m, reader = Matcher(), Reader()
steps = [lambda: m.new("buy", "b1", 100, 99), lambda: m.new("buy", "b2", 200, 99), lambda: m.new("sell", "s1", 150, 101),
         lambda: m.new("sell", "s9", 150, 99), lambda: m.reduce("b2", 50), lambda: m.replace("s1", "s2", 80, 100),
         lambda: m.new("buy", "b3", 100, 100), lambda: m.new("sell", "s3", 60, 102)]
for number, step in enumerate(steps, 1):
    done, sent = len(m.fills), len(m.messages)
    step()
    for message in m.messages[sent:]:
        reader.apply(message)
    assert reader.book == {n: (s, q, p) for n, (s, q, p, _) in m.orders.items()}, number
    for new, resting, qty, price in m.fills[done:]:
        print(f"instruction {number}: {new} trades {qty} with {resting} at {price}")
print("final book:", reader.book)
print("messages sent:", len(m.messages))

broken = Reader()
try:
    for message in m.messages[:4] + m.messages[5:]:     # message 5 is lost
        broken.apply(message)
except ValueError as e:
    print("one message lost:", e)
```

```text
instruction 4: s9 trades 100 with b1 at 99
instruction 4: s9 trades 50 with b2 at 99
instruction 7: b3 trades 80 with s2 at 100
final book: {'b2': ('buy', 100, 99), 'b3': ('buy', 20, 100), 's3': ('sell', 60, 102)}
messages sent: 11
one message lost: expected message 5, got 6: stop and rebuild the book
```

### By hand

| Instruction | What happens |
|---|---|
| 4 | the sell at 99 meets b1 first (it came first), 100, then b2, 50 |
| 5 | b2 has 150 left and loses 50: 100 |
| 6 | s1 disappears, s2 joins at 100 as a **new** order |
| 7 | the buy at 100 takes all 80 of s2; the other 20 wait at 100 |
| 8 | the best buy is 100, below 102, so s3 waits |

| Final book | Price | Size |
|---|---|---|
| sell s3 | 102 | 60 |
| buy b3 | 100 | 20 |
| buy b2 | 99 | 100 |

The reader never sees the instructions, only the messages, and its book is compared after every step. If the two agree only at the end, two mistakes may have cancelled each other.

### The lost message

Message 5 goes missing, number 6 arrives, and the reader **stops**. That is right. A reader that carries on has a wrong book from then on, and the book looks completely normal.

One loss cannot be seen this way: the very **last** message. Nothing comes after it, so no number is skipped. That is why feeds send a small sign of life when nothing happens.
