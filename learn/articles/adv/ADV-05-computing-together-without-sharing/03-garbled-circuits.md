---
id: ADV-05.03
title: "Yao's garbled circuits (free-XOR and half-gates)"
level: L7
hard: true
prereqs: []
cues: ["garbled circuit", "Yao", "free-XOR", "half-gates", "point-and-permute", "label", "AND gate"]
---

To securely evaluate **ANY** Boolean circuit $C(x, y)$ between **Garbler (Alice)** and **Evaluator (Bob)** in **constant rounds**:

### 1. Basic Garbling (for one AND gate)
- For every wire $w$, Alice generates **two random 128-bit wire labels**: $L_w^0$ (representing bit `0`) and $L_w^1$ (representing bit `1`).
- For each gate (`z = x AND y`), Alice builds a **4-row truth table** encrypting the output wire label using **both** input wire labels as symmetric keys:
  - `Enc(L_x^0, L_y^0 -> L_z^0)`
  - `Enc(L_x^0, L_y^1 -> L_z^0)`
  - `Enc(L_x^1, L_y^0 -> L_z^0)`
  - `Enc(L_x^1, L_y^1 -> L_z^1)`
- Alice **randomly shuffles** those 4 ciphertexts and sends them to Bob!
- **Inputs:** Alice sends *her* active wire labels directly (`L_x^x`). For *Bob's* input bits, they run **1-out-of-2 Oblivious Transfer** so Bob receives $L_y^y$ without Alice learning $y$!
- **Evaluation:** Bob decrypts **only the 1 matching row** per gate (via AEAD/tag or **point-and-permute** color bit), propagates labels through the entire circuit, and sends the final output labels to Alice to map back to `0` or `1`!

### 2. Modern Supercharges: Free-XOR & Half-Gates!
- **Free-XOR (Kolesnikov & Schneider, 2008):** Pick **one global secret offset $\Delta \in \{0,1\}^{128}$** (with LSB = 1) and enforce $L_w^1 = L_w^0 \oplus \Delta$ on **every wire**! Then an **XOR gate** needs **ZERO ciphertexts and ZERO communication**—Bob simply XORs the two wire labels locally: $L_a^{b_a} \oplus L_b^{b_b} = L_c^{b_a \oplus b_b}$!
- **Half-Gates (Zahur, Rosulek & Evans, 2015):** Shrinks every **AND gate** from 4 ciphertexts down to **just 2 ciphertexts** (32 bytes per AND gate!)—proving optimal for linear garbling!

### Working Garbled AND Gate in Python

```python
# For learning only: tiny Yao garbled AND gate using SHA-256 symmetric masking!
import hashlib, random, secrets

def hash_keys(la, lb, gate_id):
    return hashlib.sha256(la + lb + gate_id.to_bytes(4, "big")).digest()[:20]

def xor(a, b):
    return bytes(x ^ y for x, y in zip(a, b))

# Alice garbles z = x AND y
def new_labels():
    return secrets.token_bytes(16), secrets.token_bytes(16)

Lx0, Lx1 = new_labels()
Ly0, Ly1 = new_labels()
Lz0, Lz1 = new_labels()
PAD = b"\x00" * 4

table = []
for bx, lx in [(0, Lx0), (1, Lx1)]:
    for by, ly in [(0, Ly0), (1, Ly1)]:
        out_label = Lz1 if (bx & by) else Lz0
        key = hash_keys(lx, ly, gate_id=1)
        table.append(xor(out_label + PAD, key))
random.shuffle(table)

def eval_garbled_gate(table, lx, ly, gate_id=1):
    key = hash_keys(lx, ly, gate_id)
    for row in table:
        dec = xor(row, key)
        if dec[16:] == PAD:
            return dec[:16]
    raise ValueError("No valid row")

# Test all 4 input pairs (Bob only sees ONE pair of labels!)
for bx, lx in [(0, Lx0), (1, Lx1)]:
    for by, ly in [(0, Ly0), (1, Ly1)]:
        res_lbl = eval_garbled_gate(table, lx, ly)
        bit = 1 if res_lbl == Lz1 else 0
        print(f"{bx} AND {by} -> decoded bit {bit} (expected {bx & by})")
```

```output
0 AND 0 -> decoded bit 0 (expected 0)
0 AND 1 -> decoded bit 0 (expected 0)
1 AND 0 -> decoded bit 0 (expected 0)
1 AND 1 -> decoded bit 1 (expected 1)
```

### Check yourself

<details class="answer">
<summary>How does the "free-XOR" optimization make XOR gates cost zero bytes in Yao's garbled circuits?</summary>

The garbler picks one global secret offset $\Delta$ and sets $L_w^1 = L_w^0 \oplus \Delta$ for every wire $w$. Because $\Delta \oplus \Delta = 0$, the evaluator simply XORs the two input labels locally—no garbled table needs to be built or sent!
</details>

<details class="answer">
<summary>Why are "half-gates" famous in garbled circuits?</summary>

They cut every AND gate's garbled table from **4 ciphertexts down to just 2 ciphertexts**, dramatically shrinking network bandwidth while remaining compatible with free-XOR.
</details>
