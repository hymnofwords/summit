---
id: ADV-08.02
title: "UTXO vs account model and Bitcoin transactions"
level: L4
hard: false
prereqs: []
cues: ["UTXO", "account model", "Bitcoin script", "Taproot", "Schnorr", "change output", "double spend"]
---

Cryptocurrencies represent *"who owns how much"* in two fundamentally different ways:

| Model | Example | How balances work | Pros | Cons |
|---|---|---|---|---|
| **UTXO** (*Unspent Transaction Output*) | **Bitcoin**, Cardano, Zcash | Like **physical cash bills**! Each transaction destroys input UTXOs and mints new output UTXOs (including **change back to yourself**; `inputs - outputs = miner fee`!) | Easy parallel validation; great privacy (fresh addresses per tx); simple double-spend check | Harder for complex global shared smart-contract state |
| **Account model** | **Ethereum**, Solana | Like a **bank ledger table**: `{address -> balance, nonce, code, storage}`! | Simple smart-contract programming (**EVM**); smaller tx size | Must track per-account **nonces** (prevent replay); global state contention |

### Bitcoin Script & Taproot (2021)
Every Bitcoin UTXO is locked by a small non-Turing-complete **locking script** (commonly paying a public-key hash or **Pay-to-Taproot `P2TR`**). In **November 2021**, Bitcoin activated **Taproot (`BIP-340/341/342`)**, adding **Schnorr signatures** (making `MuSig2` multisigs look identical to ordinary single-user spends—saving bytes AND boosting privacy!).

### Toy UTXO Transaction Validator in Python

```python
# For learning only: tiny UTXO balance & fee validator (no real signatures shown).
utxo_set = {
    "tx0:0": ("Alice", 50),
    "tx0:1": ("Bob", 20),
}

def apply_tx(tx_id, inputs, outputs):
    total_in = 0
    for ref in inputs:
        if ref not in utxo_set:
            raise ValueError(f"Double-spend or unknown UTXO: {ref}")
        total_in += utxo_set[ref][1]
    total_out = sum(amt for _, amt in outputs)
    if total_out > total_in or any(amt < 0 for _, amt in outputs):
        raise ValueError("Invalid amounts (printing money!)")
    # Consume inputs & create new UTXOs
    for ref in inputs:
        del utxo_set[ref]
    for idx, out in enumerate(outputs):
        utxo_set[f"{tx_id}:{idx}"] = out
    return total_in - total_out  # miner fee

fee = apply_tx("tx1", ["tx0:0"], [("Carol", 30), ("Alice", 19)])
print(f"tx1 accepted! Miner fee = {fee} | New UTXOs: {utxo_set}")
try:
    apply_tx("tx2_evil", ["tx0:0"], [("Mallory", 50)])
except ValueError as e:
    print("Double-spend blocked:", e)
```

```output
tx1 accepted! Miner fee = 1 | New UTXOs: {'tx0:1': ('Bob', 20), 'tx1:0': ('Carol', 30), 'tx1:1': ('Alice', 19)}
Double-spend blocked: Double-spend or unknown UTXO: tx0:0
```

### Crucial security differences: replay protection & fee mistakes

1. **Replay attacks (solved automatically by UTXOs, needs nonces in accounts!):**
   In an **account model**, a signed transfer `"Alice sends Bob 5 ETH"` could be broadcast **twice** and drain 10 ETH unless the transaction binds a strictly incrementing **per-account nonce** (`nonce = 0, 1, 2, ...`). In a **UTXO model**, every transaction explicitly names the exact input `(tx_id, output_index)` it consumes—once deleted from the UTXO set, replaying that exact transaction is rejected instantly!
2. **The accidental giant miner fee:** In Bitcoin's UTXO model, if you spend a `1.0 BTC` UTXO to pay Carol `0.1 BTC` and **forget the `0.8999 BTC` change output** back to yourself, the protocol treats the entire missing `0.9 BTC` as the **miner fee**! Wallet software must construct and verify change outputs explicitly.
3. **Stateless parallel verification & dust bloat:** Two transactions touching *disjoint* UTXOs never conflict—validators check signatures in parallel effortlessly. Conversely, receiving hundreds of tiny "dust" UTXOs balloons future transaction byte sizes and fees when you later consolidate them.

### Check yourself

<details class="answer">
<summary>In Bitcoin's UTXO model, why do transactions almost always have a "change" output back to the sender?</summary>

UTXOs must be spent **in full** (like breaking a \$50 bill to pay \$30!). Any leftover amount not explicitly sent back to a change address owned by the sender becomes part of the **miner fee**!
</details>

<details class="answer">
<summary>Why does Ethereum require a per-account transaction nonce while Bitcoin's UTXO model does not?</summary>

In an account ledger, the same signed balance transfer could otherwise be replayed repeatedly to drain the account. In a UTXO ledger, each transaction consumes a unique `(tx_id, output_index)` output that can never be spent a second time.
</details>
