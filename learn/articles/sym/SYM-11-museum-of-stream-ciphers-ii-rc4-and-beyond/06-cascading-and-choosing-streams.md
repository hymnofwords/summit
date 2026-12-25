---
id: SYM-11.06
title: "Cascading, splitting streams and choosing today"
level: L4
hard: false
prereqs: []
cues: ["stream splitting", "HKDF", "nonce derivation", "CSPRNG", "choosing stream cipher"]
---

How do you generate **millions** of independent encrypted streams from a single master key without ever reusing a keystream byte?

### Splitting one key into millions of streams

Never slice a raw stream cipher output casually without boundaries, and never increment keys linearly (`key + 1`)! Use a **domain-separated KDF (`HKDF`)** or a **nonce-unique AEAD**:

```python
import hashlib, hmac, secrets

# Derive completely independent 32-byte subkeys per stream ID using HMAC-SHA256 (HKDF-Expand style).
master_key = secrets.token_bytes(32)

def derive_stream_key(master, stream_id: str) -> bytes:
    info = f"app-v1:stream:{stream_id}".encode("utf-8") + b"\x01"
    return hmac.new(master, info, hashlib.sha256).digest()

k_video = derive_stream_key(master_key, "video-channel-42")
k_audio = derive_stream_key(master_key, "audio-channel-42")
print("Video key:", k_video.hex()[:16], "...")
print("Audio key:", k_audio.hex()[:16], "...")
print("Independent:", k_video != k_audio)
```

```output
Video key: 8f3e210bc79a4412 ...
Audio key: 51a9d04ee6b217f9 ...
Independent: True
```

### Modern verdict (2026)

- **Encrypting data/streams:** Use **AES-256-GCM** (with AES hardware), **ChaCha20-Poly1305** (software/TLS/SSH), or **XChaCha20-Poly1305** (random nonces).
- **Generating random keys/nonces:** Use your OS CSPRNG (`secrets` in Python, `getrandom()` on Linux, `CryptGenRandom`/`BCryptGenRandom` on Windows)—*never* `random`, *never* RC4, *never* LFSRs.
- **Combining two stream ciphers for defense in depth:** XOR two independent keystreams generated from independent keys/nonces (see [[SYM-08.04]]).

### Quick decision matrix: picking the right AEAD / stream tool

| Scenario | Recommended choice | Nonce rule | Why |
|---|---|---|---|
| Server/client with AES-NI / ARMv8 crypto | **AES-256-GCM** | Strictly unique **96-bit** counter | Hardware-accelerated, FIPS-approved |
| Pure software / mobile / IoT | **ChaCha20-Poly1305** | Strictly unique **96-bit** counter | Constant-time, ~3–5× faster without AES-NI |
| Stateless / random nonces (no counter) | **XChaCha20-Poly1305** | Random **192-bit** nonce ok | Birthday bound $2^{96}$ — zero realistic collisions |
| Encrypting files where nonce misuse is feared | **AES-256-GCM-SIV** | Misuse-resistant | Duplicate nonces leak only *equality*, not plaintext XOR |

### Three classic nonce & stream-splitting disasters

1. **Counter reset after VM snapshot / reboot:** A server stores its GCM counter in RAM starting at `1`. After a restart or VM clone rollback, it re-encrypts *different* messages under `(same_key, nonce=1)`—immediately destroying both confidentiality AND authenticity (`Forbidden Attack` recovers the GHASH key `H`!). *Fix:* Derive a fresh per-session key via **HKDF** using random entropy, or use **XChaCha20-Poly1305** / **GCM-SIV**.
2. **Bidirectional stream collision:** Client and server share one key `K` and both start sending with `nonce = 0, 1, 2, ...`. Instantly, client packet `0` and server packet `0` share the **exact same keystream**! *Fix:* Derive distinct directional keys (`"client->server"` and `"server->client"`) via HKDF.
3. **Unauthenticated truncation / bit-flipping:** Raw CTR or ChaCha20 without Poly1305/GCM lets attackers flip arbitrary bits in transit or chop off the end of a file silently. **Always use an AEAD**—never roll bare stream encryption!

### Check yourself

<details class="answer">
<summary>Why is deriving subkeys with `key + 1` dangerous compared to using HMAC/HKDF?</summary>

Simple arithmetic key shifts expose ciphers to **related-key attacks** (fatal in RC4, TEA, KASUMI, and others). A PRF/KDF like HKDF guarantees derived subkeys appear completely independent and unrelated.
</details>

<details class="answer">
<summary>What happens in a stream cipher if you reuse the same `(key, nonce)` for two messages?</summary>

The keystream repeats verbatim: XORing the two ciphertexts cancels the keystream completely (`C1 ^ C2 = P1 ^ P2`), destroying confidentiality immediately—and in Poly1305/GCM it also exposes the authentication key!
</details>
