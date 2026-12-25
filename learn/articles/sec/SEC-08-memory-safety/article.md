## The 60-second version

In C and C++ nothing stops a program writing outside an array or using memory after freeing it. An attacker who controls the data can turn such a mistake into control of the program. Compilers and operating systems make this harder; **memory-safe languages** remove most of the class.

![Data written past the end of a buffer lands on whatever sits next.](img/idea.svg)

## Use this when

You write or choose code that parses untrusted data, or read a security advisory.

**Not this topic:** the memory hierarchy is in [[ARC-01]].

### Why four seats end at three

Draw four boxes and label them 0, 1, 2 and 3. A program receives a requested position of 4. There are four boxes, so why should it refuse?

The position counts how many steps to move from the start. Moving zero steps reaches the first box and three reaches the fourth. Four steps takes you past the end. For a signed index, check both ends of the range. A bounds-checked collection can enforce that rule whenever the program reads or writes.

## When you're stuck on a problem like this

For each buffer ask: who decides the length, where is it checked, who owns this memory and when does it die?

## Cheat card

| bug | meaning |
|---|---|
| overflow | write past the end |
| over-read | read past the end |
| use after free | stale pointer |
| integer overflow | size wraps to a small number |
