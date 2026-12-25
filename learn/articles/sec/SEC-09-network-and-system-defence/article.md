## The 60-second version

Assume any single barrier can fail. Split the network into parts, allow only needed traffic, keep machines patched and minimal, record what happens and have someone read it. This is **defence in depth**.

![An attack meets a filter, then a segment boundary, then a hardened host, and logs record it.](img/idea.svg)

## Use this when

You design a network or a server, write firewall rules, or decide what to log.

**Not this topic:** how attackers observe and probe is in [[SEC-06]].

### What would a useful alert say?

A backup job usually finishes at midnight. Today it reports success after copying zero files. Should the green status be enough to reassure the team?

The job may have completed every operation it attempted while looking at an empty folder. Compare the number of files and bytes with a normal run, and check that a sample can be restored. A useful alert states what changed, which system is affected and who can investigate. Success needs a definition tied to the outcome.

## When you're stuck on a problem like this

Suppose one machine is already taken over. What can it reach, and who would notice? Then ask what you would use to rebuild it, and whether that copy is safe from the same intruder.

## Cheat card

| tool | job |
|---|---|
| firewall | allow only listed traffic |
| VPN | private tunnel over a public network |
| IDS, IPS | detect, detect and block |
| SIEM | gather logs and alert |
| patching | remove known holes |
