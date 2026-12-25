---
id: NET-01.02
title: "Layers and protocols"
level: L0
hard: false
prereqs: [NET-01.01]
cues: ["protocol stack", "TCP IP model", "OSI seven layers", "encapsulation", "packet header", "what is a protocol", "TCP versus UDP", "link layer", "transport layer", "application layer", "reliable delivery", "acknowledgement", "retransmission", "MAC address"]
---

> [!story] Envelopes inside envelopes
> A manager in Delhi writes a note to a manager in Lisbon. She hands it to her secretary, who puts it in an envelope marked with the Lisbon manager's name and department. The mail room puts that envelope in a larger one with the Lisbon office address. The courier company puts that in a sack labelled for the Lisbon airport. At each end of the journey someone opens exactly one layer and passes the rest on. Neither manager knows which aeroplane was used, and the courier never reads the note.

Sending data across the world involves many separate problems. What should the message say? How do we know it all arrived? Which machine is it for? How do we push bits down this particular wire or through this particular radio?

Trying to solve all of them in one piece of software would be hopeless. Instead the problems are stacked in **layers**, and each layer uses the one beneath it without caring how it works.

### The picture: nested envelopes

> [!picture] One envelope per layer
> Sending adds wrappers; receiving removes them.
>
> | In the office | On the network |
> |---|---|
> | the note itself | **application** data, such as a web request |
> | name and department on the envelope | **transport** layer: which program, and in what order |
> | the office address | **internet** layer: which machine |
> | the courier's sack and label | **link** layer: the next hop on this wire or radio |
> | agreed wording for each label | a **protocol** |
> | opening one envelope | removing one **header** |
>
> **Where the picture breaks.** In an office each envelope is opened once. On the internet every router opens the outer sack, reads the address inside, and puts the packet in a new sack for the next hop.

![Application data gains a transport header, then an internet header, then a link header and trailer on the way down; the receiver removes them in reverse.](img/layers.svg)

### What a protocol is

A **protocol** is an agreement about a conversation: what messages look like, what order they come in, and what to do when something goes wrong. A telephone call has one too. You say hello, the other person says hello, and someone says goodbye before hanging up.

Computers cannot improvise, so their protocols are exact. The label that a protocol puts on the front of a packet is called a **header**, a fixed arrangement of fields that the other side knows how to read.

### The four layers in use

The internet is usually described with four layers.

| layer | the question it answers | examples |
|---|---|---|
| application | what are we saying? | HTTP, DNS, SMTP for mail |
| transport | which program, and did it all arrive? | TCP, UDP |
| internet | which machine, and which way? | IP |
| link | how do bits cross this one hop? | Ethernet, Wi-Fi, mobile radio |

You will also meet a seven layer description called the **OSI model**. It splits the top and bottom more finely. It is useful vocabulary, and "layer 2" or "layer 7" in conversation refers to it, but the internet itself was built around the simpler four.

> [!why] Why layering is worth its cost
> Each header takes space and each layer takes time. What you gain is independence. Wi-Fi replaced cables in millions of homes without a single web browser being rewritten, because browsers never knew about cables. A new application needs no change to routers, because routers read only as far as the internet layer.

### The link layer

The link layer moves a unit called a **frame** between two devices that are directly connected, by cable or radio. Each network interface has a hardware address, often called a **MAC address**, used only on that local stretch.

At every hop the frame is thrown away and a new one is made. The packet inside stays much the same. A frame also carries a check value, so a damaged one is detected and discarded.

A frame on Ethernet can carry about 1500 bytes. This limit, the **maximum transmission unit**, is why data is cut into pieces of roughly that size.

### The internet layer

**IP**, the Internet Protocol, gives every machine an address and moves packets towards it. Its header holds the source address, the destination address, the time to live and a few other fields.

IP is deliberately modest. It does not promise delivery or order. Keeping it simple means routers can be fast, and every smarter feature can live in the two end machines.

### The transport layer: TCP and UDP

Above IP sit two very different services.

**UDP**, the User Datagram Protocol, adds little more than **port numbers**, which say which program on the machine should receive the data. It sends a message and forgets it. Lost messages stay lost.

**TCP**, the Transmission Control Protocol, builds a reliable, ordered stream of bytes on top of unreliable packets. It does this with a few ideas:

1. Both sides first agree to talk, which is called opening a **connection**.
2. Every byte sent has a **sequence number**.
3. The receiver returns **acknowledgements** saying how far it has received.
4. Anything not acknowledged in time is **sent again**.
5. The receiver reorders pieces that arrive out of order and drops duplicates.
6. The sender slows down when loss suggests the network is full.

#### Example: a lost packet

A sender transmits pieces numbered 1 to 5. Piece 3 is dropped by a busy router.

| event | what the receiver has | what it says |
|---|---|---|
| 1 and 2 arrive | 1, 2 | "I have everything up to 2" |
| 4 arrives | 1, 2, and 4 held aside | "I have everything up to 2" |
| 5 arrives | 1, 2, and 4, 5 held aside | "I have everything up to 2" |
| sender notices the repeats | | sends 3 again |
| 3 arrives | 1 to 5 | "I have everything up to 5" |

The application at the receiving end sees only 1, 2, 3, 4, 5, in order. It never learns that anything went wrong, apart from a short pause.

| | TCP | UDP |
|---|---|---|
| reliable and ordered | yes | no |
| set-up before sending | yes | no |
| extra delay on loss | yes, waits for the resend | none |
| typical uses | web pages, mail, file transfer | live calls, games, simple lookups |

#### Example: choosing between them

A file transfer must deliver every byte, so TCP is right. A live voice call is different. If 20 milliseconds of sound go missing, sending them again a quarter of a second later is useless, because the conversation has moved on. UDP lets the program skip the gap and carry on.

Some newer protocols build their own reliability on top of UDP. **QUIC**, used by the newest version of the web protocol, is one. It can set up faster and keeps one lost packet from delaying unrelated streams.

### The application layer

This is where the meaning lives. A web request in HTTP is readable text in its classic form:

```text
GET /index.html HTTP/1.1
Host: example.org
```

The reply begins with a status line such as `HTTP/1.1 200 OK`, then headers, a blank line and the content.

Your program hands this text to TCP through a **socket**, the operating system's name for one end of a connection. Everything below, the sequence numbers, addresses and frames, is added without your program writing a line.

### Congestion control

If every sender pushed data as fast as possible, queues would overflow, packets would be resent, and the resends would add to the load. Early in the internet's history this did happen, and useful traffic collapsed.

TCP now behaves politely. It starts slowly, increases its rate while acknowledgements keep coming, and cuts it sharply when loss appears. Millions of independent machines following this rule share the links tolerably well without any central controller.

This is also why a single large download does not reach full speed at once, and why a connection over a lossy wireless link can crawl even though the signal seems strong: TCP reads loss as congestion and backs off.

#### Example: what the headers cost

Each TCP/IP packet carries at least 40 bytes of headers: 20 for IP and 20 for TCP. With 1460 bytes of data that is under 3 per cent overhead. A game that sends 20 bytes per message has headers twice the size of its content. Small messages are expensive, which is why protocols often gather several into one packet.

### Flow control: not drowning the receiver

Congestion control protects the network. A second mechanism protects the other end. With each acknowledgement the receiver states how much room it still has, called its **window**. The sender may have only that much unacknowledged data on the way. If the receiving program stops reading, the window shrinks to zero and the sender waits.

This explains something you may see in practice. A program that sends a large amount of data to a slow reader appears to freeze inside a send call. Nothing is broken. TCP is refusing to pile up data the other side cannot take.

#### Example: the speed limit set by the window

Suppose the window is 65 535 bytes and the round trip takes 100 ms. The sender can send one window, then must wait for an acknowledgement. That is at most about 655 000 bytes a second, roughly 5 megabits, however fast the line is.

| round trip | most with a 65 535 byte window |
|--:|--:|
| 10 ms | about 52 Mb/s |
| 100 ms | about 5 Mb/s |
| 300 ms | about 1.7 Mb/s |

Modern systems therefore use an extension that allows much larger windows. The general rule survives: the amount in flight must be at least bandwidth multiplied by round trip time, or the link stands idle.

### Marking where a message ends

Because TCP delivers bytes with no boundaries, every protocol built on it needs a way to say where one message stops. There are two common ways. One is a **delimiter**: a line ending, or a blank line, as in HTTP headers. The other is a **length**: send the number of bytes first, then the bytes, as HTTP does for a body with `Content-Length`. Programs that skip this step often pass every test on one machine, where the pieces happen to arrive whole, and fail over a real network.

### Common mistakes

> [!watch] Thinking TCP sends messages
> It sends a stream of bytes. One write of 1000 bytes may arrive as three reads. Your protocol must mark where each message ends.

> [!watch] Believing UDP is always faster
> It has less machinery, but if you need every byte you will rebuild that machinery yourself, usually worse.

> [!watch] Confusing IP address with MAC address
> The IP address travels end to end. The hardware address changes at every hop.

> [!watch] Expecting "sent" to mean "received"
> A successful send only means your system accepted the data. Only a reply from the other side proves it arrived.

> [!watch] Mixing up the layers when debugging
> A wrong password is not a network fault. Check from the bottom: is there a link, can the address be reached, is the program listening, then what did it answer?

### Check yourself

<details class="answer">
<summary>Which layer do ports belong to?</summary>

The transport layer. Both TCP and UDP use them.
</details>

<details class="answer">
<summary>What does a router read and what does it ignore?</summary>

It reads the frame and the IP header. It does not need to look at the transport data or the application message to forward the packet.
</details>

<details class="answer">
<summary>Why can a browser work equally over cable and Wi-Fi?</summary>

The difference is confined to the link layer, which the browser never deals with.
</details>

<details class="answer">
<summary>Name two things TCP adds to IP.</summary>

Any two of: reliability, ordering, port numbers, removal of duplicates, flow and congestion control.
</details>

<details class="answer">
<summary>For a multiplayer game sending positions 30 times a second, why might UDP be chosen?</summary>

A lost position is soon replaced by a newer one. Waiting for a resend would freeze the newer data behind the old.
</details>

<details class="answer">
<summary>What is encapsulation?</summary>

Each layer wrapping the data from the layer above inside its own header, to be removed by the matching layer at the other end.
</details>

### Change one thing

In the lost packet table, lose piece 5 instead of piece 3. Predict what changes. No later pieces arrive to trigger repeated acknowledgements, so the sender must wait for a **timer** to run out before it realises. Losing the last piece costs much more time than losing one in the middle.

Real systems soften the problem by sending a small probe when the last acknowledgement is overdue, without waiting for the full timer.

This is why short transfers are so sensitive to loss, and why protocol designers spend effort on exactly that corner case. The same reasoning applies to any protocol you write yourself.
