# Security Policy

## Supported Versions

| Version | Supported |
|---|---|
| `2.2.x` | Yes |
| `< 2.2.0` | No |

## Security Model

Summit 2.0 is designed as a **local, single-user desktop application** bound to `127.0.0.1`:

1. **Unsandboxed Local Code Execution (IDE & Judge):**
   - The built-in judge compiles and executes C++20, C17, Java, Python 3, and JavaScript directly on your Windows machine using local toolchains.
   - Execution is **not sandboxed** at the OS or container level. Time and output limits protect against accidental infinite loops, not malicious code.
   - **Only run solutions and test scripts you wrote or explicitly trust.**

2. **Local Network Binding:**
   - The Node.js server listens on loopback (`127.0.0.1:4780` by default, or an ephemeral loopback port when launched by `Summit.exe`). Do not expose the server directly to untrusted networks.

3. **Filesystem Containment:**
   - Book readers (`src/core/book-reader.js`, `src/core/quant.js`) enforce strict `path.relative` and `realpathSync` containment checks so requests cannot traverse outside configured book directories.
   - Statement HTML, SVGs, and EPUB chapters are sanitized before rendering (`src/core/statement-html.js`, `scripts/lib/svg-sanitize.js`, `scripts/lib/epub-read.js`).

4. **Unsigned Windows Executable & Checksums:**
   - `Summit.exe` is not code-signed, so Windows SmartScreen may show a warning on first launch.
   - Always verify downloaded release files against `SHA256SUMS.txt` published with each GitHub Release.

5. **Build-Time Privacy Gate:**
   - `scripts/build-exe.js` runs `checkPrivate()` on every staged artifact prior to creating `Summit.exe` and aborts the build if personal user directory paths or private book filenames are detected.

## Reporting a Vulnerability

If you discover a security vulnerability (such as path traversal, XSS in statement rendering, or privilege/data leakage):

1. **Do not** open a public issue with exploit details.
2. Open a private report via GitHub Security Advisories (if enabled) or contact the repository owner (`@hymnofwords`) directly with:
   - Affected component and version
   - Steps to reproduce or minimal proof of concept
   - Expected vs. actual security impact

You can expect an acknowledgement and remediation plan as quickly as possible.
