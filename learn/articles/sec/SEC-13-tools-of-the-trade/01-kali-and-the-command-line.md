---
id: SEC-13.01
title: "Kali and the command line"
level: L2
hard: false
prereqs: []
cues: ["Kali Linux", "Linux commands", "permissions", "grep", "processes"]
---

**Kali** bundles testing tools; use it in a virtual machine. Core commands: `ls`, `cd`, `cat`, `grep`, `find`, `ps`, `ss` (sockets), `ip`, `chmod`, `sudo`, `man`. Permissions are read, write, execute for owner, group, others. Use `sudo` for single commands.

#### Example: read a permission number

```python
def show(mode):
    return ''.join(c if mode & (1 << (8 - i)) else '-' for i, c in enumerate('rwxrwxrwx'))

for m in (0o640, 0o755, 0o777):
    print(oct(m)[2:], show(m), 'world-writable' if m & 0o002 else '')
```

```output
640 rw-r----- 
755 rwxr-xr-x 
777 rwxrwxrwx world-writable
```

> [!watch] `chmod 777` to make an error go away
> Everyone can then change the file.

### Check yourself

<details class="answer">
<summary>What does 640 allow the group?</summary>

Reading only.
</details>

<details class="answer">
<summary>Which command shows listening sockets?</summary>

`ss`.
</details>
