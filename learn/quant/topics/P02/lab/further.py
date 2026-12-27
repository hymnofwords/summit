"""One order sequence, one extra order of ours: how the place in the queue decides what we get."""
from collections import deque

TAPE = [("add", "bid", 100, 500, "A"), ("add", "ask", 101, 300, "B"), ("add", "bid", 100, 200, "C"),
        ("cancel", "A", 200), ("sell", 350), ("add", "bid", 100, 400, "D"), ("cancel", "C", 200),
        ("sell", 300), ("buy", 100), ("sell", 250), ("add", "ask", 100, 200, "E"), ("add", "bid", 99, 600, "F")]


def replay(our_step=None, qty=200, talk=False):
    """Our bid at 100 enters before message number our_step. Returns our fills as (message, quantity)."""
    bid, fills = deque(), []

    def hit(n, amount):
        while amount and bid:
            who, q = bid[0]
            k = min(q, amount)
            amount -= k
            bid[0] = (who, q - k)
            if who == "US":
                fills.append((n, k))
            if q == k:
                bid.popleft()
        return amount

    for n, m in enumerate(TAPE, 1):
        if n == our_step:
            bid.append(("US", qty))
        if m[0] == "add" and m[1] == "bid" and m[2] == 100:
            bid.append((m[4], m[3]))
        elif m[0] == "cancel":
            for i, (who, q) in enumerate(bid):
                if who == m[1]:
                    bid[i] = (who, q - m[2])
            bid = deque((w, q) for w, q in bid if q > 0)
        elif m[0] == "sell":
            hit(n, m[1])
        elif m[:3] == ("add", "ask", 100):                  # a seller joins at our price: trades with the bids
            hit(n, m[3])
        if talk:
            print(f"{n:3} {' '.join(map(str, m)):22} queue at 100: {' '.join(f'{w}:{q}' for w, q in bid) or 'empty'}")
    return fills, dict(bid).get("US", 0)


print("the recording, without us")
replay(talk=True)
print("\nour order: buy 200 at 100, entered just before message ...")
for step in (1, 2, 4, 6, 7, 9):
    f, left = replay(step)
    print(f"  {step}: fills {f}, open at the end {left}")
