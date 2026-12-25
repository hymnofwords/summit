## The 60-second version

Tools speed up work you already understand. The same ones serve defenders and attackers, so learn what each does and what traces it leaves. Run them only where you have permission.

![Start from the question, pick the tool, read its output and confirm it.](img/idea.svg)

## Use this when

You meet a tool name in a report or alert, or set up a lab.

**Not this topic:** method and permission are in [[SEC-12]].

### Choosing evidence before a tool

A team asks whether yesterday's backup ran and whether it can restore a missing essay. Would a dashboard showing a completed job answer both questions?

The job history is good evidence about the schedule and completion status. A controlled restore of a sample file gives evidence about recovery. Compare the restored content with the expected version and record the result. Choosing the question first helps you notice when a tool produces a convincing answer to a different question.

## When you're stuck on a problem like this

Ask what the tool actually sends or reads. If you cannot say, do not run it yet. Try it on a machine you own first, watch it with a second tool and note what appears in the logs.

## Cheat card

| tool | purpose |
|---|---|
| Kali | Linux with security tools |
| Nmap, Wireshark | scan, capture |
| John, hashcat | password auditing |
| Metasploit | exploit testing framework |
| osquery, Suricata, Wazuh | defence |
