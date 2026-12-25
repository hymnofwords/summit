---
id: SEC-17.02
title: "Disks, memory and recovery"
level: L4
hard: false
prereqs: [SEC-17.01]
cues: ["disk forensics", "deleted files", "file carving", "memory forensics", "timeline", "data recovery"]
---

Deleting usually removes the reference and leaves the data until overwritten (solid state drives may erase it soon). **Carving** finds files by their headers. File system times build a **timeline**. **Memory** holds running processes, connections and sometimes keys, including malware that never touches disk. Encrypted disks need the key, often only available while running.

#### Example: carve a picture out of raw bytes

```python
import os
jpg = b'\xff\xd8\xff' + b'PICTURE-DATA' + b'\xff\xd9'
raw = b'\x00' * 50 + jpg + b'\x00' * 50
start = raw.find(b'\xff\xd8\xff')
end = raw.find(b'\xff\xd9', start) + 2
print(start, raw[start:end] == jpg)
```

```output
50 True
```

No file table was used. Real carving must cope with fragments.

> [!watch] Installing a recovery tool on the drive being recovered
> It overwrites what you want.

### Check yourself

<details class="answer">
<summary>Why can deleted files be recovered?</summary>

The data often remains until reused.
</details>

<details class="answer">
<summary>What only memory may show?</summary>

Code and keys that were never saved.
</details>
