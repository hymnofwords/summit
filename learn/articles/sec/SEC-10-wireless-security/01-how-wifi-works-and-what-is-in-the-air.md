---
id: SEC-10.01
title: "How Wi-Fi works and what is in the air"
level: L2
hard: false
prereqs: []
cues: ["SSID", "BSSID", "beacon", "channel", "2.4 GHz 5 GHz", "monitor mode"]
---

An access point sends **beacons** with its name (**SSID**) and hardware address. Bands: 2.4 GHz (farther, crowded), 5 and 6 GHz (faster, shorter). A card in **monitor mode** hears every frame in range, including from networks it never joined. Payloads may be encrypted; addresses and timing are visible. Hiding the name or filtering addresses does not help, since both appear in the frames. The **Aircrack-ng** suite bundles capture and testing tools for auditors.

#### Example: what a listener learns without any key

| seen | means |
|---|---|
| beacons | network names and protection type |
| client addresses | which devices are present |
| frame sizes and times | when people are active |

> [!watch] Trusting a hidden network name
> Devices then call for it everywhere they go.

### Check yourself

<details class="answer">
<summary>Does an attacker need to join to listen?</summary>

No.
</details>

<details class="answer">
<summary>Which band reaches farther?</summary>

2.4 GHz.
</details>
