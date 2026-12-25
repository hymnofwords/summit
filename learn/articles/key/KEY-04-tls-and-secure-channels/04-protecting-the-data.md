---
id: KEY-04.04
title: "Protecting the data"
level: L5
hard: false
prereqs: [KEY-04.03]
cues: ["TLS key schedule", "record layer", "key update", "0-RTT replay"]
---

From the shared secret a **key schedule** (built on HKDF) derives separate keys for each direction and stage. Data is cut into **records**, each sealed with an AEAD whose nonce is built from a counter, so reordering and deletion are noticed. **Key update** moves to a new key on long connections.

**Early data (0-RTT):** a returning client may send data with its first message. It is fast and it **can be replayed**. Use it only for requests that are harmless twice.

#### Example: the replay risk

```python
stock = {'kettle': 5}
seen = set()
def buy(request, check):
    ident, item = request
    if check and ident in seen:
        return
    seen.add(ident)
    stock[item] -= 1

early = ('req-1', 'kettle')
for _ in range(3):
    buy(early, False)
print(stock['kettle'])
stock['kettle'], seen = 5, set()
for _ in range(3):
    buy(early, True)
print(stock['kettle'])
```

```output
2
4
```

> [!watch] Purchases or payments in early data
> Send them after the handshake.

### Check yourself

<details class="answer">
<summary>Why separate keys per direction?</summary>

So a message cannot be reflected back as if from the other side.
</details>

<details class="answer">
<summary>What is safe in early data?</summary>

Requests that change nothing.
</details>
