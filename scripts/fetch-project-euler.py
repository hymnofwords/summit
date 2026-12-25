"""
Fetch Project Euler published problem metadata and CC BY-NC-SA problem statements
into data/project-euler.json and data/extra-statements.db.

Polite & resumable:
- Single-threaded with a 0.2s delay between requests.
- Exponential backoff on HTTP 429 / 5xx.
- Skips problem IDs already stored in data/extra-statements.db.
- Fetches ONLY main problem statements (minimal=problems + minimal=<id>);
  no bonus problems, forums, answers, or solutions.
"""
import html as html_mod
import json
import re
import sqlite3
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
META_OUT = ROOT / "data" / "project-euler.json"
EXTRA_DB = ROOT / "data" / "extra-statements.db"
ASSET_DIR = ROOT / "public" / "project-euler"
UA = "offline-study-downloader/1.0"
DELAY_SEC = 0.2
SOURCE_LABEL = "Project Euler (CC BY-NC-SA)"
FORMAT_LABEL = "Public Project Euler statement"


def fetch_text(url, retries=4):
    last_err = None
    for attempt in range(retries):
        req = urllib.request.Request(url, headers={"User-Agent": UA})
        try:
            with urllib.request.urlopen(req, timeout=20) as resp:
                return resp.read().decode("utf-8", "replace")
        except urllib.error.HTTPError as e:
            last_err = e
            if e.code in (429, 500, 502, 503, 504):
                wait = (2 ** attempt) * 1.5
                print(f"  HTTP {e.code} on {url}; backing off {wait:.1f}s", flush=True)
                time.sleep(wait)
                continue
            raise
        except Exception as e:
            last_err = e
            wait = (2 ** attempt) * 1.0
            print(f"  ERR {e} on {url}; retrying in {wait:.1f}s", flush=True)
            time.sleep(wait)
    raise RuntimeError(f"Failed to fetch {url}: {last_err}")


def rewrite_url(raw):
    u = raw.strip()
    if u.startswith(("http://", "https://", "#")):
        return u
    return "https://projecteuler.net/" + u.lstrip("/")


def html_to_text(raw_html):
    s = raw_html.replace("\r\n", "\n").replace("\r", "\n")

    # Preserve code/pre blocks verbatim
    code_blocks = []

    def stash_pre(m):
        inner = html_mod.unescape(re.sub(r"<[^>]+>", "", m.group(1)))
        code_blocks.append(f"\n\n```\n{inner.strip()}\n```\n\n")
        return f"@@CODE{len(code_blocks) - 1}@@"

    s = re.sub(r"<pre[^>]*>([\s\S]*?)</pre>", stash_pre, s, flags=re.I)

    # Remove script/style/comments defensively
    s = re.sub(r"<!--[\s\S]*?-->", "", s)
    s = re.sub(r"<(script|style)[^>]*>[\s\S]*?</\1>", "", s, flags=re.I)

    # Links -> label (full URL)
    def repl_link(m):
        href = rewrite_url(m.group(1))
        label = re.sub(r"<[^>]+>", "", m.group(2)).strip()
        if label and label != href:
            return f"{label} ({href})"
        return href

    s = re.sub(r'<a\b[^>]*href=["\']([^"\']+)["\'][^>]*>([\s\S]*?)</a>', repl_link, s, flags=re.I)

    # Images -> [Figure: alt (full URL)]
    def repl_img(m):
        attrs = m.group(1)
        src_m = re.search(r'src=["\']([^"\']+)["\']', attrs, flags=re.I)
        alt_m = re.search(r'alt=["\']([^"\']*)["\']', attrs, flags=re.I)
        if not src_m:
            return ""
        src = rewrite_url(src_m.group(1))
        alt = html_mod.unescape(alt_m.group(1)).strip() if alt_m else "diagram"
        return f"\n[Image: {alt} — {src}]\n"

    s = re.sub(r"<img\b([^>]*)>", repl_img, s, flags=re.I)

    # Convert Project Euler tooltip spans cleanly inline before stripping spans
    s = re.sub(
        r'<span\b[^>]*class=["\'][^"\']*tooltiptext[^"\']*["\'][^>]*>([\s\S]*?)</span>',
        r" (\1)",
        s,
        flags=re.I,
    )

    # Inline formatting
    s = re.sub(r"<(strong|b)\b[^>]*>([\s\S]*?)</\1>", r"**\2**", s, flags=re.I)
    s = re.sub(r"<(em|i)\b[^>]*>([\s\S]*?)</\1>", r"\2", s, flags=re.I)
    s = re.sub(r"<code\b[^>]*>([\s\S]*?)</code>", r"`\1`", s, flags=re.I)
    s = re.sub(r"<sup\b[^>]*>([\s\S]*?)</sup>", r"^(\1)", s, flags=re.I)
    s = re.sub(r"<sub\b[^>]*>([\s\S]*?)</sub>", r"_(\1)", s, flags=re.I)

    # Structural tags (keep <span> inline!)
    s = re.sub(r"<br\s*/?>", "\n", s, flags=re.I)
    s = re.sub(r"</t[dh]>\s*<t[dh][^>]*>", " | ", s, flags=re.I)
    s = re.sub(r"</tr>", "\n", s, flags=re.I)
    s = re.sub(r"</?(table|tbody|thead|tr|td|th)[^>]*>", "", s, flags=re.I)
    s = re.sub(r"<li[^>]*>", "\n- ", s, flags=re.I)
    s = re.sub(r"</li>", "", s, flags=re.I)
    s = re.sub(r"</?(ul|ol|div|blockquote|center|p)[^>]*>", "\n\n", s, flags=re.I)
    s = re.sub(r"<h([1-6])[^>]*>([\s\S]*?)</h\1>", r"\n\n### \2\n\n", s, flags=re.I)

    # Strip remaining HTML tags
    s = re.sub(r"<[^>]+>", "", s)
    s = html_mod.unescape(s)

    # Clean whitespace while keeping paragraphs and math
    s = s.replace("\u00a0", " ")
    s = re.sub(r"[ \t]+\n", "\n", s)
    s = re.sub(r"\n[ \t]+", "\n", s)
    s = re.sub(r"\n{3,}", "\n\n", s)
    s = s.strip()

    # Restore code blocks
    for i, blk in enumerate(code_blocks):
        s = s.replace(f"@@CODE{i}@@", blk)
    s = re.sub(r"\n{3,}", "\n\n", s).strip()
    return s


def fetch_assets():
    """Pictures and data files named in the stored statements, for offline reading."""
    con = sqlite3.connect(f"file:{EXTRA_DB.as_posix()}?mode=ro", uri=True)
    urls = set()
    for (text,) in con.execute("SELECT content_text FROM extra_statements WHERE problem_id LIKE 'Project Euler:%'"):
        urls.update(re.findall(r"https://projecteuler\.net/resources/(?:images|documents)/[\w.-]+", text))
    con.close()
    ASSET_DIR.mkdir(parents=True, exist_ok=True)
    kinds = {".png": b"\x89PNG", ".gif": b"GIF8", ".jpg": b"\xff\xd8", ".jpeg": b"\xff\xd8", ".txt": b""}
    failed = []
    for url in sorted(urls):
        out = ASSET_DIR / url.rsplit("/", 1)[1]
        if out.exists():
            continue
        try:
            req = urllib.request.Request(url, headers={"User-Agent": UA})
            with urllib.request.urlopen(req, timeout=20) as resp:
                body = resp.read()
            if not body or out.suffix.lower() not in kinds or not body.startswith(kinds[out.suffix.lower()]):
                raise ValueError(f"unexpected content, starts with {body[:12]!r}")
            out.write_bytes(body)
        except Exception as e:
            failed.append((url, str(e)))
        time.sleep(DELAY_SEC)
    print(f"Assets: {len(urls)} named, {len(failed)} failed", flush=True)
    for item in failed:
        print("  ", *item, flush=True)


def main():
    if "--assets" in sys.argv:
        return fetch_assets()
    meta_only = "--meta-only" in sys.argv
    limit = None
    for a in sys.argv[1:]:
        if a.startswith("--limit="):
            limit = int(a.split("=", 1)[1])

    print("Fetching https://projecteuler.net/minimal=problems ...", flush=True)
    raw = fetch_text("https://projecteuler.net/minimal=problems")
    lines = [ln.strip() for ln in raw.splitlines() if ln.strip()]
    if not lines or not lines[0].startswith("ID##"):
        raise RuntimeError(f"Unexpected header: {lines[:2]}")

    problems = []
    for ln in lines[1:]:
        parts = ln.split("##")
        if len(parts) < 4:
            continue
        pid_s, title, pub, solves_s = parts[0], parts[1], parts[2], parts[3]
        if not pid_s.isdigit():
            continue
        pid_n = int(pid_s)
        pub_date = pub.split(" ")[0] if pub else ""
        solves = int(solves_s) if solves_s.isdigit() else None
        problems.append({
            "id": f"Project Euler:{pid_n}",
            "code": str(pid_n),
            "num": pid_n,
            "title": html_mod.unescape(title.strip()),
            "url": f"https://projecteuler.net/problem={pid_n}",
            "published_date": pub_date,
            "solves": solves,
        })

    META_OUT.write_text(json.dumps({
        "source": "https://projecteuler.net/archives",
        "license": "CC BY-NC-SA (main problem statements only)",
        "fetched_at": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
        "count": len(problems),
        "problems": problems,
    }, indent=2, ensure_ascii=False), encoding="utf-8")
    print(f"Saved {len(problems)} problems metadata -> {META_OUT}", flush=True)

    if meta_only:
        return

    EXTRA_DB.parent.mkdir(parents=True, exist_ok=True)
    con = sqlite3.connect(EXTRA_DB)
    con.execute("""
        CREATE TABLE IF NOT EXISTS extra_statements (
            problem_id TEXT PRIMARY KEY,
            source TEXT NOT NULL,
            format TEXT NOT NULL,
            time_limit TEXT NOT NULL DEFAULT '',
            memory_limit TEXT NOT NULL DEFAULT '',
            content_text TEXT NOT NULL
        )
    """)
    have = {
        row[0] for row in con.execute(
            "SELECT problem_id FROM extra_statements WHERE problem_id LIKE 'Project Euler:%'"
        )
    }
    todo = [p for p in problems if p["id"] not in have]
    if limit is not None:
        todo = todo[:limit]
    print(f"Already stored: {len(have)} · To fetch now: {len(todo)}", flush=True)

    fetched = 0
    failed = []
    for idx, p in enumerate(todo, 1):
        url = f"https://projecteuler.net/minimal={p['num']}"
        try:
            body = fetch_text(url)
            txt = html_to_text(body)
            if not txt:
                failed.append((p["num"], "empty body"))
            else:
                con.execute(
                    "INSERT OR REPLACE INTO extra_statements (problem_id, source, format, time_limit, memory_limit, content_text) VALUES (?, ?, ?, '', '', ?)",
                    (p["id"], SOURCE_LABEL, FORMAT_LABEL, txt),
                )
                fetched += 1
                if fetched % 50 == 0:
                    con.commit()
                    print(f"  progress: {idx}/{len(todo)} (stored {fetched}, failed {len(failed)})", flush=True)
        except Exception as e:
            failed.append((p["num"], str(e)))
            print(f"  WARN #{p['num']}: {e}", flush=True)
        time.sleep(DELAY_SEC)

    con.commit()
    total_pe = con.execute(
        "SELECT COUNT(*) FROM extra_statements WHERE problem_id LIKE 'Project Euler:%'"
    ).fetchone()[0]
    con.close()
    print(f"DONE: fetched={fetched}, failed={len(failed)}, total_in_db={total_pe}", flush=True)
    if failed:
        print("Failed IDs (first 20):", failed[:20], flush=True)
    fetch_assets()


if __name__ == "__main__":
    main()
