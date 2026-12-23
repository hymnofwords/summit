"""
Fetch additional permitted public competitive programming problem statements
via lightweight HuggingFace Parquet column projection (statements/metadata ONLY —
no solutions, no tags, no editorials) and store matched entries in data/extra-statements.db.
"""
import concurrent.futures
import json
import os
import re
import sqlite3
import time
import urllib.request
from collections import Counter
from pathlib import Path

import fsspec
import pyarrow.parquet as pq

ROOT = Path(__file__).resolve().parent.parent
CATALOG_DB = ROOT / "data" / "catalog.db"
OUT_DB = ROOT / "data" / "extra-statements.db"


def load_missing_targets():
    con = sqlite3.connect(f"file:{CATALOG_DB}?mode=ro", uri=True)
    cur = con.cursor()
    by_plat_code = {}
    by_url = {}
    by_plat_title = {}
    already_offline = set()

    for pid, plat, code, title, url, local_path in cur.execute(
        "SELECT id, platform, code, title, url, local_path FROM problems"
    ):
        if local_path:
            already_offline.add(pid)
            continue
        by_plat_code[(plat, code.lower())] = pid
        if url:
            by_url[url.lower().rstrip("/")] = pid
        if title:
            norm_t = re.sub(r"\s+", " ", title.strip().lower())
            # Only store unique titles per platform to avoid ambiguous title collisions
            key = (plat, norm_t)
            if key in by_plat_title:
                by_plat_title[key] = None
            else:
                by_plat_title[key] = pid
    con.close()
    print(f"Loaded catalog targets: {len(already_offline)} already offline, {len(by_plat_code)} missing offline text.")
    return already_offline, by_plat_code, by_url, by_plat_title


def resolve_hardtests_id(plat_raw, pid_raw, url_raw, title_raw, by_plat_code, by_url, by_plat_title):
    plat_map = {
        "codeforces": "Codeforces",
        "atcoder": "AtCoder",
        "codechef": "CodeChef",
        "kattis": "Kattis",
        "spoj": "SPOJ",
        "leetcode": "LeetCode",
        "usaco": "USACO",
        "dmoj": "DMOJ",
    }
    plat = plat_map.get((plat_raw or "").lower())
    if not plat:
        return None

    # 1. Exact URL match
    if url_raw:
        u = url_raw.strip().lower().rstrip("/")
        if u in by_url:
            return by_url[u]
        # Extract platform-specific code from URL
        if plat == "AtCoder":
            m = re.search(r"/tasks/([^/?#]+)", u)
            if m and (plat, m.group(1)) in by_plat_code:
                return by_plat_code[(plat, m.group(1))]
        elif plat == "CodeChef":
            m = re.search(r"/problems/([^/?#]+)", u)
            if m and (plat, m.group(1)) in by_plat_code:
                return by_plat_code[(plat, m.group(1))]
        elif plat == "Codeforces":
            m = re.search(r"/(?:problemset/problem|contest)/(\d+)/(?:problem/)?([a-z0-9]+)", u)
            if m and (plat, f"{m.group(1)}/{m.group(2)}") in by_plat_code:
                return by_plat_code[(plat, f"{m.group(1)}/{m.group(2)}")]
        elif plat == "Kattis":
            m = re.search(r"/problems/([^/?#]+)", u)
            if m and (plat, m.group(1)) in by_plat_code:
                return by_plat_code[(plat, m.group(1))]
        elif plat == "SPOJ":
            m = re.search(r"/problems/([^/?#]+)", u)
            if m and (plat, m.group(1)) in by_plat_code:
                return by_plat_code[(plat, m.group(1))]
        elif plat == "DMOJ":
            m = re.search(r"/problem/([^/?#]+)", u)
            if m and (plat, m.group(1)) in by_plat_code:
                return by_plat_code[(plat, m.group(1))]
        elif plat == "USACO":
            m = re.search(r"cpid=(\d+)", u)
            if m and (plat, m.group(1)) in by_plat_code:
                return by_plat_code[(plat, m.group(1))]

    # 2. PID pattern match
    p = (pid_raw or "").strip().lower()
    if p and (plat, p) in by_plat_code:
        return by_plat_code[(plat, p)]
    if plat == "Codeforces" and p.startswith("codeforces_"):
        rest = p[len("codeforces_"):]
        parts = rest.split("_", 1)
        if len(parts) == 2 and (plat, f"{parts[0]}/{parts[1]}") in by_plat_code:
            return by_plat_code[(plat, f"{parts[0]}/{parts[1]}")]
    elif plat == "AtCoder" and p.startswith("atcoder_"):
        code = p[len("atcoder_"):]
        if (plat, code) in by_plat_code:
            return by_plat_code[(plat, code)]
    elif plat == "CodeChef" and p.startswith("codechef_"):
        tail = p.split("_")[-1]
        if (plat, tail) in by_plat_code:
            return by_plat_code[(plat, tail)]
    elif plat == "Kattis" and p.startswith("kattis_"):
        code = p[len("kattis_"):]
        if (plat, code) in by_plat_code:
            return by_plat_code[(plat, code)]
    elif plat == "SPOJ" and p.startswith("spoj_"):
        code = p[len("spoj_"):]
        if (plat, code) in by_plat_code:
            return by_plat_code[(plat, code)]
    if plat == "SPOJ" and title_raw:
        tok = re.split(r"[\s\-:]+", title_raw.strip())[0].lower()
        if tok and (plat, tok) in by_plat_code:
            return by_plat_code[(plat, tok)]

    # 3. Unique title fallback (great for SPOJ / CodeChef)
    if title_raw:
        norm_t = re.sub(r"\s+", " ", title_raw.strip().lower())
        cand = by_plat_title.get((plat, norm_t))
        if cand:
            return cand
    return None


def fetch_hardtests_shard(shard_idx, by_plat_code, by_url, by_plat_title):
    url = f"https://huggingface.co/datasets/sigcp/hardtests_problems/resolve/main/data/train-{shard_idx:05d}-of-00012.parquet"
    cols = ["pid", "question_title", "question_content", "platform", "time_limit", "memory_limit", "url"]
    found = {}
    for attempt in range(3):
        try:
            fs = fsspec.filesystem("https")
            with fs.open(url, "rb") as f:
                table = pq.read_table(f, columns=cols)
                data = table.to_pydict()
                n = len(data["pid"])
                for i in range(n):
                    content = (data["question_content"][i] or "").strip()
                    if len(content) < 40:
                        continue
                    cid = resolve_hardtests_id(
                        data["platform"][i],
                        data["pid"][i],
                        data["url"][i],
                        data["question_title"][i],
                        by_plat_code,
                        by_url,
                        by_plat_title,
                    )
                    if cid and cid not in found:
                        tl = str(data["time_limit"][i] or "")
                        ml = str(data["memory_limit"][i] or "")
                        found[cid] = ("sigcp/hardtests_problems", "Public dataset statement", tl, ml, content)
            print(f"  [hardtests shard {shard_idx:02d}/12] matched {len(found)} missing statements", flush=True)
            return found
        except Exception as e:
            if attempt < 2:
                time.sleep(2 * (attempt + 1))
            else:
                print(f"  [hardtests shard {shard_idx:02d}/12] failed after 3 attempts: {e}", flush=True)
    return found


def fetch_usaco(by_plat_code, by_plat_title):
    found = {}
    # 1. codegenning/usacobench_formatted (520 USACO problems)
    try:
        fs = fsspec.filesystem("https")
        info_url = "https://huggingface.co/api/datasets/codegenning/usacobench_formatted/tree/main/data"
        req = urllib.request.Request(info_url, headers={"User-Agent": "Summit2/1.0"})
        with urllib.request.urlopen(req, timeout=15) as r:
            files = json.loads(r.read().decode())
        for fobj in files:
            if not fobj["path"].endswith(".parquet"):
                continue
            p_url = f"https://huggingface.co/datasets/codegenning/usacobench_formatted/resolve/main/{fobj['path']}"
            with fs.open(p_url, "rb") as f:
                t = pq.read_table(f, columns=["id", "question"])
                d = t.to_pydict()
                for uid, q in zip(d["id"], d["question"]):
                    if not q or len(q.strip()) < 40:
                        continue
                    # id format is typically "<cpid>_<slug>" or numeric cpid
                    m = re.match(r"^(\d+)", str(uid or "").strip())
                    if m and ("USACO", m.group(1)) in by_plat_code:
                        cid = by_plat_code[("USACO", m.group(1))]
                        found[cid] = ("codegenning/usacobench_formatted", "Public USACO statement", "", "", q.strip())
        print(f"  [usacobench_formatted] matched {len(found)} USACO statements")
    except Exception as e:
        print(f"  [usacobench_formatted] skipped: {e}")

    # 2. horizon-llm/USACO-Judge (39 problems.jsonl)
    try:
        u = "https://huggingface.co/datasets/horizon-llm/USACO-Judge/resolve/main/problems.jsonl"
        req = urllib.request.Request(u, headers={"User-Agent": "Summit2/1.0"})
        with urllib.request.urlopen(req, timeout=15) as r:
            text = r.read().decode("utf8")
        added = 0
        for line in text.splitlines():
            if not line.strip():
                continue
            o = json.loads(line)
            cpid = str(o.get("cpid") or "").strip()
            md = (o.get("statement_md") or "").strip()
            if cpid and md and ("USACO", cpid) in by_plat_code:
                cid = by_plat_code[("USACO", cpid)]
                if cid not in found:
                    found[cid] = (
                        "horizon-llm/USACO-Judge",
                        "Public USACO Markdown",
                        f"{o.get('time_limit_s', '')} s" if o.get("time_limit_s") else "",
                        f"{o.get('memory_limit_mb', '')} MB" if o.get("memory_limit_mb") else "",
                        md,
                    )
                    added += 1
        print(f"  [USACO-Judge] added {added} more USACO statements")
    except Exception as e:
        print(f"  [USACO-Judge] skipped: {e}")
    return found


def fetch_code_contests_shard(fname, by_plat_code, by_plat_title):
    url = f"https://huggingface.co/datasets/deepmind/code_contests/resolve/main/{fname}"
    cols = ["name", "source", "description", "cf_contest_id", "cf_index", "time_limit", "memory_limit_bytes"]
    # source enum in deepmind/code_contests: 1=CODECHEF, 2=CODEFORCES, 3=HACKEREARTH, 4=AIZU, 5=ATCODER
    found = {}
    for attempt in range(3):
        try:
            fs = fsspec.filesystem("https")
            with fs.open(url, "rb") as f:
                t = pq.read_table(f, columns=cols)
                d = t.to_pydict()
                for i in range(len(d["name"])):
                    desc = (d["description"][i] or "").strip()
                    if len(desc) < 40:
                        continue
                    src = d["source"][i]
                    name = str(d["name"][i] or "").strip()
                    cid = None
                    if src == 2:  # Codeforces
                        cf_c = d["cf_contest_id"][i]
                        cf_i = str(d["cf_index"][i] or "").strip().lower()
                        if cf_c and cf_i and ("Codeforces", f"{cf_c}/{cf_i}") in by_plat_code:
                            cid = by_plat_code[("Codeforces", f"{cf_c}/{cf_i}")]
                    elif src == 1:  # CodeChef: name is often "<CODE> <Title>" or "<code>"
                        first_tok = name.split()[0].lower() if name else ""
                        if first_tok and ("CodeChef", first_tok) in by_plat_code:
                            cid = by_plat_code[("CodeChef", first_tok)]
                        else:
                            cand = by_plat_title.get(("CodeChef", re.sub(r"\s+", " ", name.lower())))
                            if cand:
                                cid = cand
                    elif src == 5:  # AtCoder: name is often "abc123_a. Title" or "p03000 ..."
                        m = re.match(r"^([a-z0-9]+_[a-z0-9]+)", name.lower())
                        if m and ("AtCoder", m.group(1)) in by_plat_code:
                            cid = by_plat_code[("AtCoder", m.group(1))]
                        else:
                            clean_t = re.sub(r"^[a-z0-9_]+\.?\s*", "", name.lower()).strip()
                            cand = by_plat_title.get(("AtCoder", re.sub(r"\s+", " ", clean_t)))
                            if cand:
                                cid = cand
                    if cid and cid not in found:
                        tl_obj = d["time_limit"][i]
                        tl = f"{tl_obj.get('seconds', '')} s" if isinstance(tl_obj, dict) and tl_obj.get("seconds") else ""
                        mb = d["memory_limit_bytes"][i]
                        ml = f"{round(mb / (1024 * 1024))} MB" if mb else ""
                        found[cid] = ("deepmind/code_contests", "Public CodeContests statement", tl, ml, desc)
            return found
        except Exception as e:
            if attempt < 2:
                time.sleep(2 * (attempt + 1))
            else:
                print(f"  [code_contests {fname}] failed after 3 attempts: {e}", flush=True)
    return found


def main():
    t0 = time.time()
    already_offline, by_plat_code, by_url, by_plat_title = load_missing_targets()
    merged = {}

    # 1. USACO datasets
    print("\n[1/3] Fetching public USACO statements...")
    merged.update(fetch_usaco(by_plat_code, by_plat_title))

    # 2. sigcp/hardtests_problems (12 shards in parallel)
    print("\n[2/3] Fetching sigcp/hardtests_problems (12 shards, statement columns only)...")
    with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
        futs = [ex.submit(fetch_hardtests_shard, i, by_plat_code, by_url, by_plat_title) for i in range(12)]
        for fut in concurrent.futures.as_completed(futs):
            part = fut.result()
            for k, v in part.items():
                if k not in merged:
                    merged[k] = v

    # 3. deepmind/code_contests (41 shards in parallel — statement columns only!)
    print("\n[3/3] Fetching deepmind/code_contests (41 shards, statement columns only)...")
    req = urllib.request.Request(
        "https://huggingface.co/api/datasets/deepmind/code_contests/tree/main/data",
        headers={"User-Agent": "Summit2/1.0"},
    )
    with urllib.request.urlopen(req, timeout=15) as r:
        cc_files = [f["path"] for f in json.loads(r.read().decode()) if f["path"].endswith(".parquet")]

    cc_added = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as ex:
        futs = [ex.submit(fetch_code_contests_shard, fn, by_plat_code, by_plat_title) for fn in cc_files]
        for fut in concurrent.futures.as_completed(futs):
            part = fut.result()
            for k, v in part.items():
                if k not in merged:
                    merged[k] = v
                    cc_added += 1
    print(f"  [deepmind/code_contests] added {cc_added} additional unique statements")

    # Save to data/extra-statements.db
    if OUT_DB.exists():
        OUT_DB.unlink()
    con = sqlite3.connect(OUT_DB)
    con.execute("PRAGMA journal_mode = OFF;")
    con.execute("PRAGMA synchronous = OFF;")
    con.execute("""
        CREATE TABLE extra_statements (
            problem_id TEXT PRIMARY KEY,
            source TEXT NOT NULL,
            format TEXT NOT NULL,
            time_limit TEXT NOT NULL DEFAULT '',
            memory_limit TEXT NOT NULL DEFAULT '',
            content_text TEXT NOT NULL
        );
    """)
    con.executemany(
        "INSERT INTO extra_statements (problem_id, source, format, time_limit, memory_limit, content_text) VALUES (?, ?, ?, ?, ?, ?)",
        [(pid, *vals) for pid, vals in merged.items()],
    )
    con.commit()
    con.close()

    by_plat = Counter(pid.split(":", 1)[0] for pid in merged)
    print(f"\nDONE in {time.time() - t0:.1f}s -> {OUT_DB}")
    print(f"Total NEW offline statements downloaded: {len(merged)}")
    for k, v in by_plat.most_common():
        print(f"  + {k}: {v}")


if __name__ == "__main__":
    main()
