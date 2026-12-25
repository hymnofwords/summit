## The 60-second version

Networks were built to deliver, not to prove who sent. Local addresses can be **spoofed**, unencrypted traffic can be **read** by anyone on the path, and every open port announces a service. Defenders look at the same things first: know your hosts, close what you do not need, encrypt what you keep.

![Look at the network, find what answers, identify it, and the defender watches each step.](img/idea.svg)

## Use this when

You read a packet capture, check which services a machine offers, or wonder who can see your traffic.

**Not this topic:** how layers work is in [[NET-01]]. Scan only machines you own or have written permission to test.

### Where should a guest connection end?

A visitor needs internet access in a school lobby. The office printer and the attendance server also use the school network. Which destinations belong in the visitor's normal day?

Draw the path from the guest device to the services it needs, including address assignment and name resolution. The attendance server has no role on that path. A separate guest network with enforced boundaries lets the school provide useful connectivity while keeping internal services outside the visitor's reach.

## When you're stuck on a problem like this

Ask at which layer the problem sits, who is on the same segment, and whether the content is encrypted and the other end authenticated.

## Cheat card

| layer | address | typical abuse |
|---|---|---|
| link | MAC | ARP spoofing |
| network | IP | forged source |
| transport | port | scanning, floods |
| application | name | fake service |
