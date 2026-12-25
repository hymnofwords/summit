---
id: SEC-08.01
title: "How memory is laid out"
level: L3
hard: false
prereqs: []
cues: ["stack", "heap", "code segment", "return address", "pointer"]
---

A process has **code**, fixed **data**, a **heap** for objects made while running and a **stack** of frames, one per call. A frame holds local variables and the **return address**: where to continue. Addresses are numbers, and in C a pointer can hold any of them.

#### Example: a frame as bytes

```python
frame = bytearray(8) + bytearray(b'\x40\x11\x00\x00')
buffer, ret = frame[0:8], frame[8:12]
print(len(frame), hex(int.from_bytes(ret, 'little')))
```

```output
12 0x1140
```

Eight bytes of buffer, then the return address, with nothing in between.

> [!watch] Thinking variables are separate boxes
> They are neighbouring bytes.

### Check yourself

<details class="answer">
<summary>Where do local variables live?</summary>

In the stack frame.
</details>

<details class="answer">
<summary>What is a return address for?</summary>

Telling the processor where to resume.
</details>
