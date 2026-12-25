---
id: SEC-09.04
title: "Intrusion detection and prevention"
level: L4
hard: false
prereqs: [SEC-09.03]
cues: ["IDS", "IPS", "signature detection", "anomaly detection", "false positive", "Snort", "Suricata"]
---

An **IDS** alerts; an **IPS** sits in the path and blocks. **Network** or **host** based. **Signatures** match known patterns: precise, blind to the new. **Anomaly** detection flags departures from normal: catches novelty, raises more false alarms. Tools include Snort and Suricata.

Attacks are rare among events, so even a good detector can be mostly wrong.

#### Example: the base rate

```python
events, attacks = 1_000_000, 100
caught = attacks * 0.99
false = (events - attacks) * 0.01
print(round(caught), round(false), f'{caught / (caught + false):.1%} of alerts are real')
```

```output
99 9999 1.0% of alerts are real
```

Tune rules to your own traffic and add context.

> [!watch] Alert fatigue
> Ignored alerts are the same as no alerts.

### Check yourself

<details class="answer">
<summary>Which one can block?</summary>

The IPS.
</details>

<details class="answer">
<summary>What do signatures miss?</summary>

Attacks with no known pattern.
</details>
