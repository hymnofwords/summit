"""Reads problem statements for offline use from the sites that allow it, and keeps them in a cache.

  atcoder  the task pages
  cses     the contest tasks
  ojuz     the statement PDFs
  icpc     the official problem set PDFs that the contests published themselves
           (addresses: https://icpc-contest-archive.github.io), from the Wayback Machine when the address is gone
  qoj      the pages of the ICPC problems whose problem set was not found
  datasets Codeforces and CodeChef statements in open datasets
  single   PDFs of one ICPC problem each, for the same problems

Every host gets one request at a time with a pause, and is left out when its robots.txt says so.
Codeforces, Kattis, DMOJ, USACO, CodeChef, LeetCode and SPOJ do not allow copying in bulk: never add them here.

  python scripts/fetch-site-statements.py [site ...]   reads what is not in the cache yet (it can be stopped and started again)
  python scripts/build-site-statements.py              writes data/site-statements.db from the cache
"""
import gzip, hashlib, json, os, re, sqlite3, sys, time, urllib.error, urllib.request, urllib.robotparser
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from threading import Lock, Semaphore
from urllib.parse import quote, urljoin, urlsplit

from bs4 import BeautifulSoup

ROOT = Path(__file__).resolve().parent.parent
CACHE = Path(os.environ['LOCALAPPDATA']) / 'summit-build' / 'statement-cache'
AGENT = {'User-Agent': 'catalog-updater/1.0', 'Accept-Encoding': 'gzip'}
MOST = 40 * 1024 * 1024
hosts, hosts_lock = {}, Lock()


class Refused(Exception):
    """The answer will not change: the page is gone, or the host does not want scripts."""


class Host:
    def __init__(self, name, scheme):
        self.lock, self.next, self.fails = Lock(), 0, 0
        # Requests start one pause apart. A slow site may still be answering the one before.
        self.slots = Semaphore({'atcoder.jp': 4, 'oj.uz': 2, 'cses.fi': 2}.get(name, 1))
        self.pause = {'web.archive.org': 5, 'qoj.ac': 19}.get(name, 1)
        self.wait = {'qoj.ac': 1800}.get(name, 30)  # After "too many requests". QOJ blocks for a long time.
        self.rules = urllib.robotparser.RobotFileParser()
        try:
            with urllib.request.urlopen(urllib.request.Request(f'{scheme}://{name}/robots.txt', headers={'User-Agent': AGENT['User-Agent']}), timeout=15) as answer:
                text = answer.read(200000).decode('utf8', 'ignore')
            self.rules.parse(text.splitlines() if '<html' not in text[:2000].lower() else [])
        except urllib.error.HTTPError:
            self.rules.parse([])  # No rules published.
        except Exception:
            self.rules.parse([])
        self.pause = max(self.pause, float(self.rules.crawl_delay('*') or 0))


def host_of(url):
    parts = urlsplit(url)
    with hosts_lock:
        lock = hosts.setdefault(parts.netloc, Lock())
    if isinstance(lock, Host):
        return lock
    with lock:
        if not isinstance(hosts[parts.netloc], Host):
            hosts[parts.netloc] = Host(parts.netloc, parts.scheme)
    return hosts[parts.netloc]


def get(url):
    url = quote(url, safe="%/:=&?~#+!$,;'@()*[]")
    host = host_of(url)
    if not host.rules.can_fetch(AGENT['User-Agent'], url):
        raise Refused('robots.txt')
    with host.slots:
        for attempt in range(3):
            if host.fails >= 6:
                raise ConnectionError('host does not answer')
            with host.lock:
                start = host.next = max(time.time(), host.next + host.pause)
            time.sleep(max(0, start - time.time()))
            try:
                with urllib.request.urlopen(urllib.request.Request(url, headers=AGENT), timeout=40) as answer:
                    body = answer.read(MOST + 1)
                    if answer.headers.get('Content-Encoding') == 'gzip':
                        body = gzip.decompress(body)
                host.fails = 0
                if len(body) > MOST:
                    raise Refused('too large')
                return body
            except urllib.error.HTTPError as error:
                if error.code in (429, 503):
                    with host.lock:  # Everybody waits, not only this request.
                        host.next = time.time() + host.wait * (attempt + 1)
                    continue
                raise Refused(error.code)
            except (urllib.error.URLError, TimeoutError, ConnectionError, OSError):
                host.fails += 1
    raise ConnectionError(url)


def path(site, key, ending):
    folder = CACHE / site
    folder.mkdir(parents=True, exist_ok=True)
    return folder / (re.sub(r'[^\w.-]', '_', key) + ending)


def write(file, data):
    part = file.with_name(file.name + '.part')
    part.write_bytes(data if isinstance(data, bytes) else json.dumps(data, ensure_ascii=False).encode())
    part.replace(file)


def pdf(url):
    """Keeps the file and returns its name. The name is made of the content, so equal files are kept once."""
    data = get(url)
    if data[:1024].find(b'%PDF-') < 0:
        raise Refused('not a PDF')
    name = hashlib.sha1(data).hexdigest()[:20] + '.pdf'
    file = path('pdf', name, '')
    if not file.exists():
        write(file, data)
    return name


def each(site, items, read, together=1):
    todo = [i for i in items if not path(site, i[0], '.json').exists()]
    print(f'{site}: {len(todo)} to read of {len(items)}', flush=True)

    def one(item):
        try:
            write(path(site, item[0], '.json'), read(*item))
        except Refused as reason:
            write(path(site, item[0], '.json'), {'refused': str(reason)})
        except Exception as error:  # Asked again on the next run.
            return f'{item[0]}: {error}'
    failed = 0
    with ThreadPoolExecutor(together) as pool:
        for n, problem in enumerate(pool.map(one, todo), 1):
            failed += bool(problem)
            if n % 200 == 0:
                print(f'{site}: {n} of {len(todo)}, {failed} without answer', flush=True)
    print(f'{site}: done, {failed} without answer', flush=True)


def missing(platform):
    db = sqlite3.connect(f'file:{(ROOT / "data/catalog.db").as_posix()}?mode=ro', uri=True)
    return db.execute('SELECT code, url FROM problems WHERE platform = ? AND has_offline = 0 ORDER BY published_date DESC, id', (platform,)).fetchall()


def page(url, find):
    soup = BeautifulSoup(get(url), 'lxml')
    return soup, next((el for el in (soup.select_one(s) for s in find) if el and len(el.get_text(strip=True)) > 1), None)


def images(root, url):
    """The pictures of a statement, by the address in the page."""
    found = {}
    for img in root.select('img[src]')[:40]:
        src = img['src']
        if src in found or src.startswith('data:'):
            continue
        try:
            data = get(urljoin(url, src))
        except (Refused, ConnectionError):
            continue
        kind = next((k for k, start in (('png', b'\x89PNG'), ('jpeg', b'\xff\xd8'), ('gif', b'GIF8')) if data.startswith(start)), None)
        kind = kind or ('svg+xml' if b'<svg' in data[:600] else None)
        if kind:
            name = hashlib.sha1(data).hexdigest()[:20]
            write(path('image', name, ''), data)
            found[src] = [name, kind]
    return found


def limits(text):
    text = re.sub(r'\s+', ' ', text)
    time_limit = re.search(r'(?:time limit|実行時間制限|Aikaraja)\s*:?\s*([\d.]+ ?(?:msec|ms|seconds?|secs?|s))', text, re.I)
    memory = re.search(r'(?:memory limit|メモリ制限|Muistiraja)\s*:?\s*([\d.]+ ?[KMG]i?B)', text, re.I)
    return {'time': time_limit[1] if time_limit else '', 'memory': memory[1] if memory else ''}


def atcoder():
    def read(code, url):
        soup, root = page(url + '?lang=en', ['#task-statement .lang-en', '#task-statement .lang-ja', '#task-statement'])
        if not root or len(root.get_text(strip=True)) < 200:  # Some contests put the statement in a PDF.
            link = soup.select_one('#task-statement a[href*=".pdf"], a[href*="statement"][href$=".pdf"]')
            if link:
                return {'pdf': pdf(urljoin(url, link['href'])), **limits(soup.get_text(' '))}
        if not root:
            raise Refused('no statement')
        return {'html': str(root), 'images': images(root, url), **limits(soup.get_text(' '))}
    each('atcoder', missing('AtCoder'), read, together=4)


def cses():
    def read(code, url):
        soup, root = page(url, ['.content .md', '.content > .md'])
        if not root:
            raise Refused('no statement')
        return {'html': str(root), 'images': images(root, url), **limits(soup.select_one('.content').get_text(' '))}
    each('cses', missing('CSES'), read, together=2)


def ojuz():
    def read(code, url):
        body = get(url + '?locale=en').decode('utf8', 'replace')
        soup = BeautifulSoup(body, 'lxml')
        link = re.search(r'viewer\.html\?file=([^"&]+)', body)
        if link:
            return {'pdf': pdf(urllib.request.unquote(link[1])), **limits(soup.get_text(' '))}
        root = soup.select_one('#statement, .problem-statement')
        if not root or len(root.get_text(strip=True)) < 40:
            raise Refused('no statement')
        return {'html': str(root), 'images': images(root, url), **limits(soup.get_text(' '))}
    each('ojuz', missing('oj.uz'), read, together=2)


def icpc():
    listed = path('icpc', '_catalogue', '.json')
    if not listed.exists():
        write(listed, get('https://icpc-contest-archive.github.io/contests/catalogue.json'))
    db = sqlite3.connect(f'file:{(ROOT / "data/catalog.db").as_posix()}?mode=ro', uri=True)
    wanted = {r[0] for r in db.execute("SELECT DISTINCT a.contest_id FROM archived_contests a JOIN archived_contest_tasks t ON t.contest_key = a.key JOIN problems p ON p.id = t.problem_id WHERE a.key LIKE 'icpc:%' AND p.has_offline = 0")}
    items = {}
    for series in json.loads(listed.read_bytes())['series'].values():
        for contest in series['contests']:
            key = (contest.get('problems') or {}).get('set') or contest['id']
            if key not in wanted:
                continue
            for source in contest.get('sources', []):
                parts = urlsplit(source['url'])
                if 'problemset' not in source['roles'] or not parts.path.lower().endswith('.pdf') or 'codeforces.com' in parts.netloc:
                    continue
                state, seen = source.get('url_state'), source.get('as_of', '')
                url = source['url']
                if state in ('dead', 'replaced', 'changed'):
                    if not seen.isdigit():
                        continue
                    url = f'https://web.archive.org/web/{seen}id_/{url}'
                github = re.match(r'https://github\.com/([^/]+/[^/]+)/(?:blob|raw)/(.+)', url)
                if github:
                    url = f'https://raw.githubusercontent.com/{github[1]}/{github[2]}'
                items[hashlib.sha1(f'{key} {url}'.encode()).hexdigest()[:16]] = (key, url)

    def read(name, contest, url):
        return {'contest': contest, 'url': url, 'pdf': pdf(url)}
    # Neighbours in the list are often on the same host: mix them, so many hosts are asked at once.
    each('icpc', [(k, *items[k]) for k in sorted(items)], read, together=16)


def without_set():
    """ICPC problems in contests whose problem set PDF was not found: (contest, number or letter, title, addresses on judges)."""
    have = set()
    for file in (CACHE / 'icpc').glob('[0-9a-f]*.json'):
        found = json.loads(file.read_bytes())
        if 'pdf' in found:
            have.add(found['contest'])
    known = {(r[0], r[1]) for r in sqlite3.connect(f'file:{(ROOT / "data/catalog.db").as_posix()}?mode=ro', uri=True).execute(
        "SELECT a.contest_id, p.title FROM archived_contests a JOIN archived_contest_tasks t ON t.contest_key = a.key JOIN problems p ON p.id = t.problem_id WHERE a.key LIKE 'icpc:%' AND p.has_offline = 0")}
    listed = json.loads((CACHE.parent / 'catalog-cache/icpc/_problems.json').read_bytes())
    return [p for p in listed if p['set'] not in have and (p['set'], p['name']) in known]


def qoj():
    numbers = {}
    for p in without_set():
        for url in p['judges']:
            number = re.search(r'qoj\.ac/problem/(\d+)', url)
            if number:
                numbers[number[1]] = (number[1],)

    def read(number):
        try:  # Nearly all are PDFs. Without the page it is one request, not two.
            return {'pdf': pdf(f'https://qoj.ac/download.php?type=statement&id={number}')}
        except Refused:
            pass
        url = f'https://qoj.ac/problem/{number}'
        soup, root = page(url, ['#tab-statement article.uoj-article'])
        about = limits(soup.select_one('.uoj-content').get_text(' ')) if soup.select_one('.uoj-content') else {}
        if not root:
            raise Refused('no statement')
        return {'html': str(root), 'images': images(root, url), **about}
    each('qoj', list(numbers.values()), read)


def single():
    """PDFs of one ICPC problem: Online Judge, contest sites, and the closed Live Archive in the Wayback Machine."""
    wanted = {p['set'] for p in without_set()}
    items = {}
    for series in json.loads(path('icpc', '_catalogue', '.json').read_bytes())['series'].values():
        for contest in series['contests']:
            key = (contest.get('problems') or {}).get('set') or contest['id']
            for source in contest.get('sources', []):
                url, seen = source['url'], source.get('as_of', '')
                if key not in wanted or 'problem' not in source['roles'] or not source.get('problem') or not urlsplit(url).path.lower().endswith('.pdf'):
                    continue
                if source.get('url_state') != 'live':
                    if not seen.isdigit():
                        continue
                    url = f'https://web.archive.org/web/{seen}id_/{url}'
                items[hashlib.sha1(f'{key} {url}'.encode()).hexdigest()[:16]] = (key, source['problem'], url)

    def read(name, contest, slot, url):
        return {'contest': contest, 'slot': slot, 'url': url, 'pdf': pdf(url)}
    each('single', [(k, *items[k]) for k in sorted(items)], read, together=8)


def datasets():
    """Codeforces and CodeChef statements from two open datasets (open-r1/codeforces is CC BY 4.0). Only the statement columns are read."""
    import fsspec
    import pyarrow.parquet as pq
    wanted = {**{('cf', code.lower()): f'Codeforces:{code}' for code, _ in missing('Codeforces')},
              **{('cc', code.lower()): f'CodeChef:{code}' for code, _ in missing('CodeChef')}}

    def read(url, columns):
        with fsspec.filesystem('https').open(url, 'rb') as file:
            return pq.read_table(file, columns=columns).to_pylist()

    def open_r1(n):
        for p in read(f'https://huggingface.co/datasets/open-r1/codeforces/resolve/main/data/train-{n:05d}-of-00011.parquet',
                      ['id', 'description', 'input_format', 'output_format', 'interaction_format', 'note', 'examples', 'time_limit', 'memory_limit']):
            problem = wanted.get(('cf', p['id'].lower()))
            if not problem or not p['description']:
                continue
            parts = [p['description']] + [f'## {name}\n\n{p[key]}' for name, key in
                                          (('Input', 'input_format'), ('Output', 'output_format'), ('Interaction', 'interaction_format')) if p[key]]
            for i, sample in enumerate(p['examples'] or [], 1):
                parts.append(f"## Sample Input {i}\n\n```\n{sample['input'].strip()}\n```\n\n## Sample Output {i}\n\n```\n{sample['output'].strip()}\n```")
            if p['note']:
                parts.append(f"## Note\n\n{p['note']}")
            write(path('datasets', problem, '.json'), {'id': problem, 'text': '\n\n'.join(parts), 'from': 'open-r1/codeforces',
                                                       'time': f"{p['time_limit']:g} s" if p['time_limit'] else '', 'memory': f"{p['memory_limit']:g} MB" if p['memory_limit'] else ''})

    def hardtests(n):
        for p in read(f'https://huggingface.co/datasets/sigcp/hardtests_problems/resolve/main/data/train-{n:05d}-of-00012.parquet', ['url', 'question_content']):
            code = re.search(r'codechef\.com/(?:[^/]+/)?problems/([^/?#]+)', (p['url'] or '').lower())
            problem = code and wanted.get(('cc', code[1]))
            if problem and len(p['question_content'] or '') > 80:
                write(path('datasets', problem, '.json'), {'id': problem, 'text': p['question_content'], 'from': 'sigcp/hardtests_problems', 'time': '', 'memory': ''})
    with ThreadPoolExecutor(6) as pool:
        for work in [pool.submit(open_r1, n) for n in range(11)] + [pool.submit(hardtests, n) for n in range(12)]:
            work.result()
    print(f"datasets: {len(list((CACHE / 'datasets').glob('*.json')))} statements", flush=True)


SITES = {f.__name__: f for f in (atcoder, cses, ojuz, icpc, datasets, qoj, single)}
if __name__ == '__main__':
    names = sys.argv[1:] or list(SITES)
    later = [n for n in names if n in ('qoj', 'single')]  # They only ask for what the set PDFs left open.
    for group in ([n for n in names if n not in later], later):
        with ThreadPoolExecutor(len(names)) as pool:
            for work in [pool.submit(SITES[n]) for n in group]:
                work.result()
