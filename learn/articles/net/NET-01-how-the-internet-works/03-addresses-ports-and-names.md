---
id: NET-01.03
title: "Addresses, ports and names"
level: L1
hard: false
prereqs: [NET-01.02]
cues: ["IP address", "IPv4 and IPv6", "what is a port", "DNS", "domain name lookup", "subnet", "CIDR notation", "private address", "NAT", "DHCP", "localhost", "127.0.0.1", "why can't others reach my server", "firewall", "routing table", "longest prefix match"]
---

> [!story] The hotel switchboard
> A hotel has one telephone number printed on its card. A caller dials it and asks for room 212. The number found the building; the room number found the person. A guest ringing out appears to the world as the hotel's number, and when someone calls back, the switchboard must remember which room rang them. And nobody dials numbers from memory: they look up the hotel by its name in a directory.

The internet needs the same three things. An **IP address** finds the machine. A **port number** finds the program on that machine. A **name** such as `example.org` is what people remember, and a directory service turns it into an address.

This lesson goes through each, and explains why the computer on your desk usually cannot be reached from outside your home even though it can reach everything.

### The picture: building, door and directory

> [!picture] Finding one program among billions
> Three lookups, each narrowing the search.
>
> | At the hotel | On the network |
> |---|---|
> | the street address | **IP address** |
> | the room number | **port number** |
> | the printed directory | **DNS**, the Domain Name System |
> | the switchboard | **NAT** in your home router |
> | the postcode district | a **subnet**: addresses with a common beginning |
> | a new guest being given a room | **DHCP** handing out an address |
>
> **Where the picture breaks.** A hotel room belongs to one guest. A machine's address can change from day to day, and one name can point to many machines in different countries.

![A packet addressed to 203.0.113.7 port 443 reaches the web server program, while ports 25 and 22 lead to other programs.](img/ports.svg)

### IP addresses

An **IPv4** address is 32 bits, written as four numbers from 0 to 255, such as `192.168.1.20`. Each number is one byte. There are about 4.3 billion possible addresses, which once seemed plenty.

It was not enough. **IPv6** uses 128 bits, written as groups of hexadecimal digits, such as `2001:db8::1`. The double colon stands for a run of zeros. The number of addresses is so large that running out is not a practical concern. Both versions are in use today, and most systems can speak either.

One address is special: `127.0.0.1`, also known as **localhost**, always means "this machine". In IPv6 it is `::1`. A server listening only there can be reached by programs on the same computer and by nothing else.

### Subnets: addresses with a shared beginning

Addresses are handed out in blocks that share their first bits. The notation `192.168.1.0/24` means that the first 24 bits are fixed, so the block holds the 256 addresses from `192.168.1.0` to `192.168.1.255`. The number after the slash is called the prefix length, and the style is called **CIDR**.

Blocks make routing possible. A router need not list four billion machines. It lists blocks: "everything starting like this goes out of that connection".

#### Example: longest prefix match

A router has this table.

| destination block | send to |
|---|---|
| 10.0.0.0/8 | connection A |
| 10.5.0.0/16 | connection B |
| 0.0.0.0/0 | connection C |

A packet for `10.5.9.1` matches all three lines. The router chooses the **most specific**, the one with the longest prefix, so it goes to B. A packet for `10.7.0.1` matches the first and third, and goes to A. A packet for `8.8.8.8` matches only the last, the **default route**, and goes to C.

> [!why] Why the most specific rule wins
> It lets a general rule have exceptions. A provider can announce one large block, while a customer within it announces a smaller block that goes somewhere else. No existing entry has to be split or rewritten.

### Ports

A machine runs many programs at once. A **port** is a number from 0 to 65 535 that tells the operating system which one should receive the data.

| port | usual service |
|--:|---|
| 22 | secure remote login (SSH) |
| 25 | mail transfer |
| 53 | domain name lookups |
| 80 | web, unencrypted (HTTP) |
| 443 | web, encrypted (HTTPS) |
| 5432 | the PostgreSQL database |

A **server** program waits, or *listens*, on a known port. A **client** connecting to it is given a temporary port of its own by the system. A connection is identified by four things together: client address, client port, server address, server port. That is why one server on port 443 can hold thousands of conversations at once without mixing them up.

### DNS: names to addresses

People type names. Machines need addresses. The **Domain Name System** translates, and it is one of the largest distributed databases in existence.

A name is read from the right. In `www.example.org`, `org` is the top-level domain, `example` is registered under it, and `www` is a name chosen by its owner.

![Your computer asks a resolver, which asks a root server, then a server for .org, then the server for example.org, and returns the address.](img/dns.svg)

No single machine holds every name. Each level knows only who is responsible for the level below. Your computer asks a **resolver**, usually run by your provider or a public service, which does the walking.

Every answer comes with a **time to live** saying how long it may be remembered. Caching means most lookups are answered immediately. It also explains a common puzzle: after a website moves, some people still reach the old machine until their cached answer expires.

#### Example: asking yourself

```bash
nslookup example.org
```

The command prints the address or addresses for the name, and which server answered. A large site may return several, or a different one depending on where you are, so that you reach a nearby copy.

A single name can have several kinds of record. An **A** record gives an IPv4 address, **AAAA** an IPv6 address, **CNAME** says one name is another name for a second, and **MX** names the mail server.

### Private addresses and NAT

Your laptop's address probably begins `192.168.`, `10.` or `172.16.` to `172.31.`. These ranges are **private**: anyone may use them inside their own network, and routers on the public internet will not carry them.

So how does a laptop with a private address fetch a page? Your home router performs **network address translation**. When a packet leaves, the router replaces the private source address and port with its own public address and a port of its choosing, and notes the pair in a table. When the reply arrives, it looks up the port and restores the private address.

This lets a whole household share one public address. It has a side effect: an unexpected packet from outside matches no entry, so it goes nowhere. To run a server at home you must configure **port forwarding**, a permanent entry saying "send port 443 to that machine".

### Getting an address: DHCP

When you join a network, your device has no address. It shouts a request on the local link. A **DHCP** server, usually in the router, replies with an address to borrow, the size of the subnet, the address of the router to use as the way out, and a resolver for names. All of this happens in the second after you connect.

### Firewalls

A **firewall** is a filter with rules about which connections are allowed: by address, port and direction. A typical home rule is "let connections start from inside, refuse connections that start from outside". Operating systems have their own as well, which is why a new server program often triggers a question asking whether to allow it.

#### Example: the friend who cannot connect

You write a small web server, start it on port 3000 and ask a friend to open it. It works on your own machine and not on theirs. Check in this order:

1. Is it listening on `127.0.0.1` only? Then nothing else can ever reach it.
2. Is your system firewall blocking port 3000?
3. Is your friend outside your home network? Then your router must forward the port.
4. Did you give them your private address? It means nothing outside your home.

Each step matches one idea in this lesson.

### From IP address to hardware address

One step is hidden between the internet and link layers. A packet for a neighbour must be put in a frame addressed to a hardware address, but the sender knows only the IP address. It asks the local network, "who has 192.168.1.1?", and the owner replies with its hardware address. This is the **Address Resolution Protocol**, ARP. The answer is remembered for a few minutes. IPv6 does the same job with a method called neighbour discovery.

For a destination outside the subnet, the sender does not look for the far machine at all. It finds the hardware address of its **router** and hands the packet to it. The IP destination still names the far machine; only the frame is addressed to the router.

#### Example: is it local?

Your address is `192.168.1.20/24`. You want to reach `192.168.1.7` and `192.168.2.7`.

The first shares the first 24 bits, so it is on your own link: ask for its hardware address and send directly. The second differs in the third number, so it is elsewhere: send it to the router. The only difference between the two cases is a comparison of leading bits, which is why the prefix length matters as much as the address itself.

### How routers learn the routes

Tables are not typed in by hand on the public internet. Routers talk to their neighbours and share what they can reach. Within one organisation a protocol such as OSPF computes shortest paths across the whole network, using the same shortest path idea as the graph algorithms in the competitive programming track. Between organisations, a protocol called **BGP** exchanges blocks and applies business rules as well as distance. A mistake in BGP announcements can make a large service vanish from the internet for hours, although every one of its machines is running.

### Common mistakes

> [!watch] Treating an IP address as a person
> Many users can share one public address, and one user's address changes over time.

> [!watch] Forgetting the port
> An address alone does not say which program is meant. "Connection refused" often means nothing is listening on that port.

> [!watch] Assuming DNS changes apply instantly
> Old answers live in caches until their time to live expires.

> [!watch] Listening on every address without thinking
> A development server bound to all addresses is visible to everyone on the same network, including in a café.

> [!watch] Believing NAT is a complete security system
> It blocks unsolicited connections by accident of design. It does nothing against something you invite in by clicking.

### Check yourself

<details class="answer">
<summary>How many addresses are in a /24 block?</summary>

256, since 8 bits are free.
</details>

<details class="answer">
<summary>What are the four things that identify a TCP connection?</summary>

Source address, source port, destination address and destination port.
</details>

<details class="answer">
<summary>Using the routing table above, where does a packet for 10.5.200.3 go?</summary>

To connection B. The /16 entry is more specific than the /8 entry.
</details>

<details class="answer">
<summary>Why can a server on 127.0.0.1 not be reached from your phone?</summary>

That address always means the machine itself. Your phone's 127.0.0.1 is the phone.
</details>

<details class="answer">
<summary>Which DNS record gives an IPv6 address?</summary>

AAAA.
</details>

<details class="answer">
<summary>Two laptops at home open the same website. How does the router know which reply is for which?</summary>

It gave each outgoing connection a different port in its translation table.
</details>

### Change one thing

In the routing table, delete the line `0.0.0.0/0`. Predict what happens to a packet for `8.8.8.8`. No entry matches, so the router discards it and reports that the network is unreachable. Inside the `10.` block everything still works.

Now put the line back and delete the `10.5.0.0/16` entry instead. The packet for `10.5.9.1` still travels, but by connection A. Nothing reports an error, although the path is now the wrong one.

That is a familiar fault: the local network is fine but the internet is gone, because the default route is missing.
