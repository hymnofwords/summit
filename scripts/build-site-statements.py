"""Writes data/site-statements.db from what scripts/fetch-site-statements.py has read.

A row holds the statement itself (format HTML or Text), a page in a PDF ("<file>.pdf#page=3"), or the ID of the same
problem on another site ("Same problem"). PDFs stay outside the project, in %LOCALAPPDATA%/Summit2/statement-pdfs.

Run:  python scripts/build-site-statements.py
Then: node scripts/build-catalog-db.js  and  python scripts/build-problem-links.py
"""
import base64, json, os, re, shutil, sqlite3, subprocess, unicodedata
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from html import escape
from pathlib import Path

from bs4 import BeautifulSoup, NavigableString, Tag

ROOT = Path(__file__).resolve().parent.parent
CACHE = Path(os.environ['LOCALAPPDATA']) / 'summit-build' / 'statement-cache'
PDFS = Path(os.environ['LOCALAPPDATA']) / 'Summit2' / 'statement-pdfs'
OUT = ROOT / 'data' / 'site-statements.db'

DROP = set('script style noscript button svg form input select textarea template link meta'.split())
KEEP = {**{t: t for t in 'h1 h2 h3 h4 h5 h6 p br ul ol li pre code b strong i em u s sub sup table thead tbody tfoot tr th td blockquote hr dl dt dd div'.split()},
        'tt': 'code', 'kbd': 'code', 'samp': 'code', 'var': 'em', 'center': 'div', 'section': 'div', 'article': 'div', 'header': 'div', 'figure': 'div',
        'figcaption': 'p', 'details': 'div', 'summary': 'p'}


def statement_html(record, site):
    """The same plain HTML that launcher/window/judge-page.js makes from a judge's page."""
    def image(tag):
        name, kind = record['images'].get(tag.get('src'), (None, None))
        if not name:
            return escape(tag.get('alt') or '')
        return f'<img src="data:image/{kind};base64,{base64.b64encode((CACHE / "image" / name).read_bytes()).decode()}" alt="{escape(tag.get("alt") or "")}">'

    def kids(node):
        return ''.join(read(n) for n in node.children)

    def read(node):
        if isinstance(node, NavigableString):
            return escape(re.sub(r'\s+', ' ', node), quote=False) if type(node) is NavigableString else ''
        if not isinstance(node, Tag) or node.name in DROP:
            return ''
        name, classes = node.name, node.get('class') or []
        if name == 'var' and site == 'atcoder' and not node.find(True):
            return f'<span class="math math-inline">{escape(node.get_text().strip())}</span>'
        if 'math-inline' in classes or 'math-display' in classes:
            kind = 'display' if 'math-display' in classes else 'inline'
            tag = 'div' if kind == 'display' else 'span'
            return f'<{tag} class="math math-{kind}">{escape(node.get_text().strip())}</{tag}>'
        if name == 'pre':
            if site == 'atcoder' and node.find('var'):
                body = ''.join(escape(n).replace('\n', '<br>') if isinstance(n, NavigableString) else read(n) for n in node.children)
                return f"<blockquote>{re.sub(r'^(<br>)+|(<br>)+$', '', body)}</blockquote>"
            for line in node.find_all('br'):
                line.replace_with('\n')
            return f"<pre>{escape(node.get_text().strip(chr(10)).rstrip())}</pre>"
        if name == 'img':
            return image(node)
        japanese = re.fullmatch(r'h\d', name) and re.match(r'\s*(入|出)力例\s*(\d*)', unicodedata.normalize('NFKC', node.get_text()))
        if japanese:
            return f"<h3>Sample {'Input' if japanese[1] == '入' else 'Output'} {japanese[2]}</h3>"
        tag = KEEP.get(name)
        if not tag:
            return kids(node)
        if tag in ('br', 'hr'):
            return f'<{tag}>'
        span = ''.join(f' {a}="{node[a]}"' for a in ('colspan', 'rowspan') if re.fullmatch(r'\d+', node.get(a) or ''))
        return f'<{tag}{span}>{kids(node)}</{tag}>'
    html = kids(BeautifulSoup(record['html'], 'lxml').body)
    if site == 'cses':  # The sample reader knows the English labels.
        html = re.sub(r'<p>\s*(Syöte|Tuloste)\s*:?\s*</p>(?=\s*<pre>)', lambda m: '<p>Input:</p>' if m[1] == 'Syöte' else '<p>Output:</p>', html)
    if site == 'ojuz':
        html = re.sub(r'<(h\d)>\s*(입력|출력)\s*</\1>(?=\s*<pre>)', lambda m: '<p>Input:</p>' if m[2] == '입력' else '<p>Output:</p>', html)
    return html


plain = lambda text: re.sub(r'[\W_]+', '', unicodedata.normalize('NFKC', text or '').casefold())
LABEL = re.compile(r'^\s*(?:(?:problem|problema|task)\s*)?(?:#?\w{1,2}\s*[:.)–—-]|(?:problem|problema|task)\s+\w{1,2}\b|[A-Z]\s)\s*', re.I)
LETTER = re.compile(r'^\s*(?:problem[ae]?|task|задача|пробл\w+|aufgabe|問題|题目)\s*[:#]?\s*([A-Z]|\d{1,2})\b', re.I)
NO_TITLE = re.compile(r'^\s*(?:problem|task|untitled)\W*\w{0,2}\s*$', re.I)
OTHER_SET = re.compile(r'prac|warm|aquec|test-?session|slides|solution|trial|dress|dummy|editorial|resultad', re.I)


def heads(name):
    """The first lines of every page."""
    text = subprocess.run(['pdftotext', '-layout', str(CACHE / 'pdf' / name), '-'], capture_output=True).stdout.decode('utf8', 'replace')
    return [[line for line in page.split('\n') if line.strip()][:9] for page in text.split('\f')], len(text.strip())


def pages(name, tasks, address):
    """{problem: page} for one PDF and the tasks (letter, title, problem) of its contest, and how many were found by title."""
    top, size = heads(name)
    found = {}
    names = [[{plain(line), plain(LABEL.sub('', line, 1))} | ({plain(lines[i] + lines[i + 1])} if i + 1 < len(lines) else set()) for i, line in enumerate(lines)] for lines in top]
    listing = {n for n, lines in enumerate(names) if sum(any(plain(t) in line for line in lines) for _, t, _ in tasks if len(plain(t)) > 3) > 2}
    for slot, title, problem in tasks:
        wanted = plain(title)
        for n, lines in enumerate(names):
            if n in listing or not wanted:
                continue
            if any(wanted in line for line in lines) or (len(wanted) > 7 and any(wanted in text for line in lines[:5] for text in line)):
                found[problem] = n + 1
                break
    enough = len(found) >= min(3, len(tasks)) or len(found) >= len(tasks) / 2
    if OTHER_SET.search(address.rsplit('/', 1)[-1]) and len(found) < len(tasks) / 2:
        return {}, 0
    slots = {slot.upper(): problem for slot, _, problem in tasks}
    if len(found) < len(tasks) and len(tasks) >= 5:
        letters = {}
        for n, lines in enumerate(top):
            for line in lines[:5]:
                letter = LETTER.match(line)
                if letter:
                    letters.setdefault(letter[1].upper(), n + 1)
                    break
        # A set in another language has other titles. Its letters must then be exactly those of the contest.
        if set(letters) == set(slots) and all(letters[s] == found[p] for s, p in slots.items() if p in found):
            return {problem: letters[slot] for slot, problem in slots.items()}, len(found)
    if not found and size < 200 and len(top) > len(tasks) and not OTHER_SET.search(address):
        return {problem: 1 for _, _, problem in tasks}, 0  # A scan: no text to look for. The archive lists it as this contest's set.
    return (found, len(found)) if enough else ({}, 0)


def main():
    db = sqlite3.connect(f'file:{(ROOT / "data/catalog.db").as_posix()}?mode=ro', uri=True)
    mine = set()
    if OUT.exists():
        old = sqlite3.connect(OUT)
        mine = {r[0] for r in old.execute('SELECT problem_id FROM extra_statements')}
        old.close()
    problems = {r[0]: r[1:] for r in db.execute('SELECT id, platform, code, title, has_offline FROM problems')}
    offline = {p for p, r in problems.items() if r[3] and p not in mine}
    rows = {}

    def add(problem, source, form, record, text):
        if problem in problems and problem not in offline and problem not in rows and (form in ('PDF', 'Same problem') or len(text) > 40):
            rows[problem] = (source, form, record.get('time', ''), record.get('memory', ''), text)

    def add_pdf(problem, source, record, page=1):
        add(problem, source, 'PDF', record, f"{record['pdf']}#page={page}")

    def cached(site):
        for file in sorted((CACHE / site).glob('*.json')):
            if not file.name.startswith('_'):
                record = json.loads(file.read_bytes())
                if 'refused' not in record:
                    yield file.stem, record

    codes = {(platform, re.sub(r'[^\w.-]', '_', code)): p for p, (platform, code, _, _) in problems.items()}
    for site, platform in (('atcoder', 'AtCoder'), ('cses', 'CSES'), ('ojuz', 'oj.uz')):
        for key, record in cached(site):
            problem = codes.get((platform, key))
            if problem and 'pdf' in record:
                add_pdf(problem, f'Read from {platform}', record)
            elif problem:
                add(problem, f'Read from {platform}', 'HTML', record, statement_html(record, site))
    for _, record in cached('datasets'):
        add(record['id'], f"Read from {record['from']}", 'Text', record, record['text'])

    # ICPC: the set of a contest
    contests, contest_of = defaultdict(list), {}
    for key, platform, contest, slot, problem in db.execute('SELECT a.key, a.platform, a.contest_id, t.slot, t.problem_id FROM archived_contests a JOIN archived_contest_tasks t ON t.contest_key = a.key ORDER BY a.key, t.slot_order'):
        contests[key].append((slot, problems[problem][2], problem))
        if key.startswith('icpc:'):  # Also the other contests of the ICPC archive.
            contest_of[contest] = key
    sets = [r for _, r in cached('icpc') if r['contest'] in contest_of]
    with ThreadPoolExecutor(8) as pool:
        hits = list(pool.map(lambda r: pages(r['pdf'], contests[contest_of[r['contest']]], r['url']), sets))
    for (found, _), record in sorted(zip(hits, sets), key=lambda x: (-x[0][1], -len(x[0][0]))):
        for problem, page in found.items():
            add_pdf(problem, 'Read from the official ICPC problem set', record, page)
    for _, record in cached('single'):
        for slot, _, problem in contests.get(contest_of.get(record['contest']), []):
            if slot == record['slot']:
                add_pdf(problem, 'Read from an ICPC contest site', record)
    numbers = defaultdict(list)
    for p in json.loads((CACHE.parent / 'catalog-cache/icpc/_problems.json').read_bytes()):
        for url in p['judges']:
            number = re.search(r'qoj\.ac/problem/(\d+)', url)
            if number and p['set'] in contest_of:
                numbers[number[1]] += [q for _, title, q in contests[contest_of[p['set']]] if title == p['name']]
    for number, record in cached('qoj'):
        for problem in numbers[number]:
            if 'pdf' in record:
                add_pdf(problem, 'Read from QOJ', record)
            else:
                add(problem, 'Read from QOJ', 'HTML', record, statement_html(record, 'qoj'))

    # The same contest on two sites: at least four equal titles, and half of the smaller one.
    where = defaultdict(set)
    for key, tasks in contests.items():
        for _, title, _ in tasks:
            if len(plain(title)) > 3 and not NO_TITLE.match(title):
                where[plain(title)].add(key)
    shared = Counter()
    for keys in where.values():
        if len(keys) <= 25:
            shared.update((a, b) for a in keys for b in keys if a != b)
    have = offline | set(rows)
    for (a, b), n in shared.most_common():
        if n < 4 or n < min(len(contests[a]), len(contests[b])) / 2:
            continue
        texts = {plain(title): p for _, title, p in contests[b] if p in have}
        for _, title, problem in contests[a]:
            other = None if NO_TITLE.match(title) else texts.get(plain(title))
            if other and other != problem and problem not in have:
                add(problem, f'Same problem as {other}', 'Same problem', {}, other)

    PDFS.mkdir(parents=True, exist_ok=True)
    used = {r[4].split('#')[0] for r in rows.values() if r[1] == 'PDF'}
    for name in used:
        if not (PDFS / name).exists():
            try:
                os.link(CACHE / 'pdf' / name, PDFS / name)
            except OSError:
                shutil.copyfile(CACHE / 'pdf' / name, PDFS / name)
    OUT.unlink(missing_ok=True)
    out = sqlite3.connect(OUT)
    out.execute('CREATE TABLE extra_statements (problem_id TEXT PRIMARY KEY, source TEXT NOT NULL, format TEXT NOT NULL, time_limit TEXT NOT NULL, memory_limit TEXT NOT NULL, content_text TEXT NOT NULL)')
    out.executemany('INSERT INTO extra_statements VALUES (?, ?, ?, ?, ?, ?)', [(p, *r) for p, r in rows.items()])
    out.commit()
    size = sum((PDFS / name).stat().st_size for name in used) / 1e6
    print(f'{len(rows)} statements; {len(used)} PDFs, {size:.0f} MB; database {OUT.stat().st_size / 1e6:.0f} MB')
    print('By site:', dict(Counter(problems[p][0] for p in rows).most_common()))
    print('By format:', dict(Counter(r[1] for r in rows.values())), 'sets used', sum(bool(h[0]) for h in hits), 'of', len(sets))


if __name__ == '__main__':
    main()
