---
id: SEC-08.02
title: "Overflows and use after free"
level: L5
hard: false
prereqs: [SEC-08.01]
cues: ["buffer overflow", "heap overflow", "use after free", "double free", "integer overflow", "Heartbleed"]
---

An **overflow** writes too much. On the stack it can replace the return address; on the heap, a neighbouring object. An **over-read** leaks secrets (Heartbleed). After **use after free**, the program trusts memory that now holds something else, perhaps chosen by the attacker. An **integer overflow** in a size calculation allocates too little.

#### Example: simulate both

```python
frame = bytearray(8) + bytearray((0x1140).to_bytes(4, 'little'))
def copy(data):
    for i, b in enumerate(data):
        frame[i] = b

copy(b'AAAAAAAA' + b'BBBB')
print(hex(int.from_bytes(frame[8:], 'little')))

heap, free_slots = {0: 'user: ann, admin: no'}, []
handle = 0
free_slots.append(handle)
heap[free_slots.pop()] = 'user: eve, admin: yes'
print(heap[handle])

count, size = 0x40000001, 4
print((count * size) % 2**32)
```

```output
0x42424242
user: eve, admin: yes
4
```

The return address became `0x42424242`, the stale handle reads another object, and a huge request became 4 bytes.

> [!watch] Trusting a length field from the network
> Check it against what actually arrived.

### Check yourself

<details class="answer">
<summary>What did Heartbleed leak?</summary>

Server memory, including secrets.
</details>

<details class="answer">
<summary>Why is a stale pointer dangerous?</summary>

The memory may now belong to something else.
</details>
