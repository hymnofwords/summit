## The 60-second version

Forensics answers what happened from digital traces. Do not alter the original: take a copy, **hash** it, work on the copy and write down every step. Collect the things that vanish first. Report facts separately from interpretation, and work within legal authority.

![Collect carefully, prove nothing changed, analyse a copy and report.](img/idea.svg)

## Use this when

An incident may lead to a dispute or a court, or you need to know exactly what an intruder did.

**Not this topic:** running the incident is in [[SEC-16]]; privacy duties are in [[SEC-03]].

### What does a matching copy prove?

An examiner records a digest when receiving a file and later finds the same digest on a working copy. Can the examiner conclude who created the file?

A match provides evidence that the copied bytes have stayed consistent with the recorded original. Authorship is a different claim. It needs context such as provenance, access records and corroborating evidence. Keep a record of who handled the material and when so another reviewer can follow the path from source to conclusion.

## When you're stuck on a problem like this

Ask: what question am I answering, which source would record it, how quickly will that source disappear, and could someone else repeat my work?

## Cheat card

| principle | practice |
|---|---|
| preserve | write blocker, image |
| prove | hashes before and after |
| record | chain of custody |
| order | most volatile first |
