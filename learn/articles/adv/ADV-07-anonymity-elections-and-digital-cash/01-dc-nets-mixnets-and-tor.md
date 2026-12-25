---
id: ADV-07.01
title: "Speaking without being known: DC-nets, mixnets and onion routing"
level: L4
hard: false
prereqs: []
cues: ["dining cryptographers", "DC-net", "mixnet", "onion routing", "Tor", "traffic analysis", "unconditional anonymity"]
---

### 1. The Dining Cryptographers (`DC-net`, David Chaum, 1988)

![Mixnet onion-encryption diagram showing a user message peeled, batched, and shuffled across three mixes to a bulletin board](img/overview.svg)

Three cryptographers finish dinner; the waiter says the bill is already paid—either by one of them, or by the **NSA**. They want to learn **which** (NSA vs one of them) *without revealing which cryptographer paid*!

- Each pair of neighbors flips a **secret fair coin** shared only between those two.
- Every cryptographer announces:
  - `(left_coin XOR right_coin)` if they **did NOT pay**.
  - `(left_coin XOR right_coin XOR 1)` if they **DID pay**!
- **Sum (XOR) all 3 announcements:** Every secret coin appears **twice** and cancels out (`c ^ c = 0`)!
  - Result **`0`** $\implies$ **NSA paid!**
  - Result **`1`** $\implies$ **One of the three paid** (completely **information-theoretically anonymous**!).

*Drawbacks:* Two people transmitting at once **collide**, and one malicious troll can flip a bit silently to jam the whole table (fixed by blame protocols at extra cost).

### 2. Mixnets (Chaum, 1981) vs Onion Routing (`Tor`)

- **Mixnet:** Alice wraps message in layered public-key encryption for mixes $M_1 \to M_2 \to M_3$. Each mix **decrypts 1 layer**, **batches** hundreds of messages together, **shuffles their order randomly**, pads them to equal length, and forwards! Even a **global passive adversary** watching every cable loses track—*as long as at least 1 mix is honest*! *(Used in **Nym**, anonymous email, and verifiable **voting shuffles**; higher latency!)*
- **Onion Routing (`Tor`):** Same 3-hop layered encryption (Entry Guard → Middle → Exit), using **fast ephemeral symmetric session keys** (established via telescoping DH) for **low-latency web browsing**. Tradeoff: Tor does **NOT** batch/reorder packets for long—so an adversary controlling **both** the Entry and Exit nodes can correlate packet timing! *(See [[SEC-18]] for Tor operational defense!)*

### Running the Dining Cryptographers protocol in Python

```python
import secrets

def run_dc_net(payer: str | None):
    # Shared secret coins between each pair of 3 cryptographers
    c_ab, c_bc, c_ca = [secrets.randbelow(2) for _ in range(3)]
    ann_a = c_ab ^ c_ca ^ (1 if payer == "Alice" else 0)
    ann_b = c_ab ^ c_bc ^ (1 if payer == "Bob" else 0)
    ann_c = c_bc ^ c_ca ^ (1 if payer == "Carol" else 0)
    total = ann_a ^ ann_b ^ ann_c
    return total

print("NSA paid (result should be 0):  ", run_dc_net(None))
print("Bob paid (result should be 1):  ", run_dc_net("Bob"))
print("Alice paid (result should be 1):", run_dc_net("Alice"))
```

```output
NSA paid (result should be 0):   0
Bob paid (result should be 1):   1
Alice paid (result should be 1): 1
```

### Check yourself

<details class="answer">
<summary>In a DC-net, why do all pairwise random coins vanish from the final XOR sum?</summary>

Each secret coin bit is shared by **exactly two** neighbors and XORed into **both** of their public announcements. In the total XOR across everyone, every coin appears twice and cancels (`c XOR c = 0`), leaving only the payer's flipped bit!
</details>

<details class="answer">
<summary>Why is a high-latency Mixnet stronger against global timing correlation than Tor?</summary>

Mixnets hold messages in **batches, add dummy padding, and randomly shuffle order** at every hop before forwarding, whereas low-latency Tor forwards streams in near real time (allowing entry+exit timing correlation).
</details>
