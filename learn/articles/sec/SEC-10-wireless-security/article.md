## The 60-second version

Radio goes through walls, so anyone nearby can listen. **WEP** is broken. **WPA2** is sound only with a long random passphrase, because a recorded handshake can be guessed offline. **WPA3** removes that offline guessing. Turn off WPS, update the router and keep guests and gadgets apart.

![The network announces itself, the two sides prove they know the secret, then frames are encrypted.](img/idea.svg)

## Use this when

You set up a home or office network, or judge the risk of a public one.

**Not this topic:** the ciphers themselves are in [[SYM-01]]. Testing tools may be used only on networks you own or may test in writing.

### Why the signal crosses the wall

A cable ends at a socket. A radio signal can reach a corridor outside the classroom. What does that change about deciding who belongs on the network?

Being near the access point is weak evidence of membership. Joining the network needs an authentication decision, and reaching a private school service needs its own access decision. Picture two circles, one showing radio coverage and another showing authorised users. The circles need not line up with each other or the walls.

## When you're stuck on a problem like this

Ask which protection is in use, how strong the passphrase is, what a stranger in the car park can see and whether applications encrypt on their own.

## Cheat card

| standard | status |
|---|---|
| WEP | broken, never use |
| WPA (TKIP) | retired |
| WPA2 (AES) | fine with a strong passphrase |
| WPA3 | preferred |
