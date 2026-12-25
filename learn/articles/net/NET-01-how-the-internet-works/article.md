## The 60-second version

The internet moves data in small labelled pieces called **packets**. Machines called **routers** pass each one a step closer to its destination. Nothing inside the network promises that a packet arrives, so the two end machines take care of that.

The work is split into layers, and each wraps the data in its own header.

- **Link:** across one cable or radio hop.
- **Internet (IP):** from one machine to another, by address ([[NET-01.02]]).
- **Transport (TCP or UDP):** to the right program, by port. TCP also makes delivery reliable and ordered.
- **Application:** what is actually being said, such as a web request.

People use names, and **DNS** turns a name into an address ([[NET-01.03]]). Opening a secure web page is then: look up the name, open a TCP connection, set up TLS encryption, send an HTTP request, read the response ([[NET-01.04]]).

Two numbers describe a connection. **Latency** is how long a message takes. **Bandwidth** is how much fits through per second. Slow pages are more often a latency problem than a bandwidth one ([[NET-01.01]]).

## Use this when

**A page or program cannot connect.** Work up the layers to find which stage fails ([[NET-01.04]]).

**Something is slow.** Decide whether it is waiting for round trips or moving a lot of data ([[NET-01.01]]).

**You are writing a client or server.** You must choose TCP or UDP, a port and a message format ([[NET-01.02]]).

**A friend cannot reach a server on your machine.** Addresses, private networks and firewalls are involved ([[NET-01.03]]).

**A site behaves differently for different people after a change.** Suspect caching, either in DNS or in the browser ([[NET-01.03]], [[NET-01.04]]).

**A browser shows a warning about a certificate.** The secure channel could not be verified ([[NET-01.04]]).

**Not this topic:** how routers build their tables and how encryption works each have their own topic. What a socket is from the operating system's side is in [[OS-01]].

### What changes on the next hop?

Draw a laptop, a router and a server on a second network. The laptop wants the server, yet its first Ethernet frame names the router as the destination. Did it choose the wrong address?

The frame answers who should receive the message on this link. The IP packet inside answers where the journey should end. The router opens the frame and sends the packet onward in a new one. In ordinary forwarding without address translation the destination IP stays the same throughout.

## When you're stuck on a problem like this

Test one layer at a time, from the bottom.

1. **Is there a link?** Are you connected to the network at all?
2. **Do you have an address?** Without one, DHCP has failed ([[NET-01.03]]).
3. **Can you reach something by number?** If so, the route out works.
4. **Can you reach it by name?** If numbers work and names do not, the fault is DNS.
5. **Is anything listening on the port?** "Refused" means no; silence suggests a firewall.
6. **What did the application answer?** A status code means the network did its job ([[NET-01.04]]).
7. **Is it merely slow?** Measure the round trip time and the transfer rate separately ([[NET-01.01]]).

### Three small cases

**The website works by address but not by name.** The connection is fine. The resolver is failing or holding a stale answer. Try another resolver, or wait for the cached entry to expire.

**A file copy over a distant link is far slower than the line allows.** Each acknowledgement takes a long time to return, so the sender spends much of its time waiting. Sending more before waiting, or moving the data closer, helps. A faster plan may not.

**A program receives half a message.** It assumed one send arrives as one receive. TCP delivers a stream, so the program must say where each message ends, for example by sending its length first.

**Everything is slow for everyone at home at once.** One device is probably filling the line, for instance with a large upload. Queues at the router grow, and every other message waits behind it.

### Choosing for your own program

When you write something that talks over a network, settle these points first.

| question | usual answer |
|---|---|
| Must every byte arrive in order? | TCP |
| Is fresh data worth more than complete data? | UDP |
| Do browsers need to reach it? | HTTP over TLS |
| How will a message end? | a length prefix or a delimiter |
| What if the other side never answers? | a time limit, then a retry with a pause |

A time limit is the item most often forgotten. Without one, a program can wait for ever for a reply that was lost along with the other machine. Retries need care as well: if the request was "take payment", sending it twice must not take the money twice. Give such a request an identifier, so the server can recognise the repeat.

**How to remember the layers.** Ask what changes if you replace one. Change the cable for Wi-Fi and only the link layer notices. Move to a new address and the internet layer notices, while your program's messages are unchanged. Change what the program says and only the application layer is affected.

**How to read a failure report.** Ask the person three things: what they typed, what they saw, and whether anything else works. The exact words of the error usually name the stage, and whether other sites load tells you if the fault is near them or near the server.

### A short glossary for errors

| message | plain meaning |
|---|---|
| host unreachable | no route to that address |
| name not resolved | DNS gave no answer |
| timed out | nothing came back at all |
| refused | something answered: not here |
| reset | the other end dropped the connection abruptly |

## Cheat card

| word | meaning |
|---|---|
| packet | a labelled piece of data |
| router | forwards packets towards their destination |
| protocol | the agreed rules of a conversation |
| header | the label a layer adds |
| IP address | identifies a machine on a network |
| port | identifies a program on that machine |
| TCP | reliable, ordered stream |
| UDP | single messages, no guarantees |
| DNS | names to addresses |
| NAT | many private machines behind one public address |
| TLS | privacy, integrity and proof of the server's name |
| HTTP | requests and responses of the web |

**Numbers worth remembering.**

- Ports 22 login, 53 names, 80 web, 443 secure web.
- IPv4 has 32 bits, IPv6 has 128.
- A frame carries about 1500 bytes.
- Light in fibre travels about 200 km per millisecond.
- Divide megabits per second by 8 to get megabytes per second.

**Status codes.** 200 fine, 301 moved, 304 unchanged, 401 who are you, 403 no, 404 missing, 500 server broke, 503 busy.

**Commands worth knowing.**

| command | tells you |
|---|---|
| `ping` | whether a machine answers, and the round trip time |
| `traceroute` or `tracert` | the routers on the way |
| `nslookup` | what address a name has |
| `curl -v` | the whole HTTP conversation |

**Check you have it.** You should be able to say why packets are used, what TCP adds to IP, why a home computer cannot be reached from outside without extra setup, and what happens before the first byte of a web page arrives.

### Questions people often ask

**Is the web the same as the internet?** No. The internet is the network that carries packets. The web is one application on it, made of pages fetched with HTTP. Mail, games and calls use the same network without being the web.

**Does a private browsing window hide me from the network?** No. It avoids keeping history and cookies on your device. The sites you visit and your provider see the same connections.

**What does a virtual private network do?** It wraps your packets in an encrypted tunnel to another machine, which sends them on. The local network sees only the tunnel. The machine at the other end of the tunnel now sees what the local network used to.

**Why do addresses sometimes show a country?** Blocks of addresses are allocated to organisations, and databases record roughly where each block is used. The guess is often right about the country and often wrong about the street.

**Is a faster plan worth paying for?** It helps with large downloads and several heavy users. It does little for how quickly a page from a distant server begins to appear.

**What happens if two machines get the same address?** Replies go to whichever answered last, so both connections behave erratically. Automatic address assignment exists largely to prevent this.

**Who decides these rules?** Open groups, above all the Internet Engineering Task Force, publish them after public discussion. Anyone can read them and anyone can take part.

### A route through the topic

Read the four lessons in order. Packets come first, because every later idea is a label on a packet or a rule about packets. Layers explain who reads which label. Addresses and names explain how the right machine is found. The last lesson puts them in motion. After that, the later network topics open up one layer at a time, from the bottom to the top.
