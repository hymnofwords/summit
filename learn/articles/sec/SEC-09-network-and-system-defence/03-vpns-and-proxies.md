---
id: SEC-09.03
title: "VPNs and proxies"
level: L3
hard: false
prereqs: [SEC-09.02]
cues: ["virtual private network", "IPsec", "WireGuard", "OpenVPN", "forward proxy", "reverse proxy"]
---

A **VPN** encrypts a tunnel between you and a gateway. Kinds: remote access and site to site; protocols: IPsec, WireGuard, OpenVPN. Past the gateway, the tunnel ends. A commercial VPN moves trust from your network to its operator; it does not make you anonymous.

A **forward proxy** acts for clients (filtering, logging). A **reverse proxy** stands before servers (TLS, load sharing, web filtering). Protect VPN gateways: patch quickly and require several factors.

#### Example: who sees what

| observer | without VPN | with VPN |
|---|---|---|
| café Wi-Fi | sites you contact | one gateway address |
| VPN operator | nothing | sites you contact |
| the website | your address | the gateway's address |

> [!watch] "I use a VPN, so I am safe"
> Phishing and malware travel through the tunnel fine.

### Check yourself

<details class="answer">
<summary>Who learns your destinations when a VPN is on?</summary>

The VPN operator.
</details>

<details class="answer">
<summary>Which proxy protects servers?</summary>

The reverse proxy.
</details>
