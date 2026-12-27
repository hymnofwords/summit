"""Writes data/catalog-updates.json: contests and problems the judges have published since the library snapshot.

Only lists are read (names, numbers, dates, ratings, links), never statements. Summit reads a statement
when the learner opens the problem. scripts/build-catalog-db.js merges the file into data/catalog.db.

Finished contests are kept in %LOCALAPPDATA%/summit-build/catalog-cache, so a second run only asks for what is new.
Every site has its own lane with a pause between requests. Codeforces allows one API call every two seconds.

Codeforces shows the task lists of Gym contests only to a signed-in user. With an API key from
https://codeforces.com/settings/api in the environment (CODEFORCES_KEY, CODEFORCES_SECRET) they are read too.

Run:  python scripts/update-catalog.py            all sites, then write the file
      python scripts/update-catalog.py kattis     only these sites (their lists are read again), then write the file
      python scripts/update-catalog.py --merge    only write the file from what is already in the cache
Then: node scripts/build-catalog-db.js  and  python scripts/build-problem-links.py
"""
import gzip
import hashlib
import html
import json
import os
import re
import sqlite3
import sys
import time
import traceback
import urllib.error
import urllib.parse
import urllib.request
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime, timezone
from pathlib import Path
from threading import Lock

ROOT = Path(__file__).resolve().parent.parent
LIBRARY = Path(os.environ.get('SUMMIT_LIBRARY_DIR') or ROOT.parent / 'Summit Library' / 'Collection')
CACHE = Path(os.environ['LOCALAPPDATA']) / 'summit-build' / 'catalog-cache'
OUT = ROOT / 'data' / 'catalog-updates.json'
AGENT = {'User-Agent': 'catalog-updater/1.0', 'Accept-Encoding': 'gzip'}
DAY = 86400


# ---------- fetching ----------

class Lane:
    """One site: a pause between the starts of two requests, and a cache for answers that no longer change."""

    def __init__(self, name, pause, together=1):
        self.name, self.pause, self.together, self.next, self.lock = name, pause, together, 0, Lock()
        (CACHE / name).mkdir(parents=True, exist_ok=True)

    def get(self, url, data=None, until=None):
        for attempt in range(4):
            with self.lock:
                start = self.next = max(time.time(), self.next + self.pause)
            time.sleep(max(0, start - time.time()))
            headers = {**AGENT, **({'Content-Type': 'application/json'} if data else {})}
            if until:
                headers.pop('Accept-Encoding')
            try:
                request = urllib.request.Request(url, data=json.dumps(data).encode() if data else None, headers=headers)
                with urllib.request.urlopen(request, timeout=60) as answer:
                    if until:
                        body = b''
                        while until not in body:
                            part = answer.read(16384)
                            if not part:
                                break
                            body += part
                        return body.decode('utf8', 'ignore')
                    body = answer.read()
                    if answer.headers.get('Content-Encoding') == 'gzip':
                        body = gzip.decompress(body)
                    return body.decode('utf8', 'replace')
            except urllib.error.HTTPError as error:
                text = error.read()[:300].decode('utf8', 'replace')
                if error.code in (400, 403, 404) and 'limit' not in text.lower():
                    raise
                time.sleep(20 * (attempt + 1))
            except (urllib.error.URLError, TimeoutError, ConnectionError):
                time.sleep(5 * (attempt + 1))
        raise RuntimeError(f'{url} did not answer')

    def path(self, key):
        return CACHE / self.name / (re.sub(r'[^\w.-]', '_', str(key)) + '.json')

    def save(self, key, value):
        part = self.path(key).with_suffix('.part')
        part.write_text(json.dumps(value, ensure_ascii=False), encoding='utf8')
        part.replace(self.path(key))
        return value

    def each(self, keys, read):
        """Reads what is not in the cache yet. A page that is refused is kept as such and not asked again."""
        todo = [k for k in keys if not self.path(k).exists()]
        print(f'{self.name}: {len(todo)} to read', flush=True)

        def one(key):
            try:
                self.save(key, read(key))
            except urllib.error.HTTPError as error:
                self.save(key, {'error': error.code})
        with ThreadPoolExecutor(self.together) as pool:
            for n, _ in enumerate(pool.map(one, todo), 1):
                if n % 200 == 0:
                    print(f'{self.name}: {n} of {len(todo)}', flush=True)


def load(name, key):
    path = CACHE / name / (re.sub(r'[^\w.-]', '_', str(key)) + '.json')
    return json.loads(path.read_text(encoding='utf8')) if path.exists() else None


def text(s):
    return re.sub(r'\s+', ' ', html.unescape(re.sub(r'<[^>]+>', '', s))).strip()


def codeforces():
    lane = Lane('cf', 2.1)
    contests = json.loads(lane.get('https://codeforces.com/api/contest.list'))['result']
    problems = json.loads(lane.get('https://codeforces.com/api/problemset.problems'))['result']
    lane.save('_contests', contests)
    lane.save('_problems', problems)
    lane.save('_sgu', json.loads(lane.get('https://codeforces.com/api/problemset.problems?problemsetName=acmsguru'))['result']['problems'])
    # The problem list names a task shared by two divisions only once. Rounds that may be short of tasks
    # (another one within a day, a gap in the letters, no task at all) are asked for by themselves.
    letters = defaultdict(set)
    for p in problems['problems']:
        letters[p['contestId']].add(p['index'][0])
    done = sorted((c for c in contests if c['phase'] == 'FINISHED'), key=lambda c: c['startTimeSeconds'])
    near = {c['id'] for a, b in zip(done, done[1:]) if b['startTimeSeconds'] - a['startTimeSeconds'] <= DAY for c in (a, b)}
    ask = [c['id'] for c in reversed(done)
           if c['id'] in near or not letters[c['id']] or len(letters[c['id']]) < ord(max(letters[c['id']])) - 64]

    def read(contest):
        # The task list comes first in the answer; the standings behind it are not downloaded.
        body = lane.get(f'https://codeforces.com/api/contest.standings?contestId={contest}', until=b',"rows":[')
        return json.loads(body[:body.index(',"rows":[')] + '}}')['result']
    lane.each(ask, read)

    key, secret = os.environ.get('CODEFORCES_KEY'), os.environ.get('CODEFORCES_SECRET')
    if not (key and secret):
        print('cf: no API key, so Gym contests are left out', flush=True)
        return
    gyms = lane.save('_gyms', json.loads(lane.get('https://codeforces.com/api/contest.list?gym=true'))['result'])

    def read_gym(contest):
        call = f'contest.standings?apiKey={key}&contestId={contest}&count=1&from=1&time={int(time.time())}'
        sign = hashlib.sha512(f'summit/{call}#{secret}'.encode()).hexdigest()
        return json.loads(lane.get(f'https://codeforces.com/api/{call}&apiSig=summit{sign}'))['result']
    lane.each([c['id'] for c in gyms if c['phase'] == 'FINISHED'], read_gym)


def atcoder():
    lane = Lane('atcoder', 1.2)
    for name in ('contests', 'problems', 'contest-problem', 'problem-models'):
        lane.save(f'_{name}', json.loads(lane.get(f'https://kenkoooo.com/atcoder/resources/{name}.json')))


def leetcode():
    lane = Lane('leetcode', 1)

    def ask(query, **variables):
        return json.loads(lane.get('https://leetcode.com/graphql', {'query': query, 'variables': variables}))['data']
    contests = lane.save('_contests', ask('{ allContests { title titleSlug startTime duration } }')['allContests'])
    listing = ('query($skip:Int!){ list: questionList(categorySlug:"",limit:100,skip:$skip,filters:{}){ total: totalNum '
               'questions: data { questionFrontendId title titleSlug difficulty isPaidOnly categoryTitle topicTags{name} } } }')
    questions, total = [], 1
    while len(questions) < total:
        page = ask(listing, skip=len(questions))['list']
        total = page['total']
        if not page['questions']:
            break
        questions += page['questions']
    lane.save('_questions', questions)
    stored = {r['Contest'] for r in csv_rows('LeetCode contests.csv')}
    ended = [c['titleSlug'] for c in contests if c['title'] not in stored and c['startTime'] + c['duration'] < time.time()]
    lane.each(ended, lambda slug: ask('query($s:String!){ contest(titleSlug:$s){ title titleSlug startTime questions{ title titleSlug } } }', s=slug)['contest'])


def codechef():
    lane = Lane('codechef', 0.3, together=3)
    contests, page = [], None
    while page is None or page:
        page = json.loads(lane.get('https://www.codechef.com/api/list/contests/past?sort_by=START&sorting_order=desc'
                                   f'&offset={len(contests)}&mode=all'))['contests']
        contests += page
    lane.save('_contests', contests)
    problems, page, n = [], None, 0
    while page is None or page:
        page = json.loads(lane.get(f'https://www.codechef.com/api/list/problems?page={n}&limit=100&sort_by=difficulty_rating'
                                   '&sort_order=asc'))['data']
        problems += page
        n += 1
    lane.save('_problems', problems)

    def read(code):
        c = json.loads(lane.get(f'https://www.codechef.com/api/contests/{urllib.parse.quote(code)}'))
        tasks = c.get('problems') or {}
        children = c.get('child_contests') or {}
        rules = text(c.get('rules') or '')
        return {'code': code, 'name': c.get('name'), 'time': c.get('time'),
                'division': c.get('division') if c.get('division_generation') else '',
                'penalty': bool(re.search(r'\d+\s*penalty minutes|penalty of \d+', rules)),
                'children': [x['contest_code'] for x in children.values()],
                'problems': [{k: p.get(k) for k in ('code', 'name', 'type', 'category_name', 'successful_submissions', 'is_added_to_practice')}
                             for p in (tasks.values() if isinstance(tasks, dict) else tasks)]}
    codes = [c['contest_code'] for c in contests]
    lane.each(codes, read)
    lane.each([child for code in codes for child in (load('codechef', code) or {}).get('children', [])], read)


def dmoj():
    lane = Lane('dmoj', 1)
    for kind in ('contests', 'problems'):
        rows, page, more = [], 1, True
        while more:
            data = json.loads(lane.get(f'https://dmoj.ca/api/v2/{kind}?page={page}'))['data']
            rows += data['objects']
            page, more = page + 1, data['has_more']
        lane.save(f'_{kind}', rows)
    now = datetime.now(timezone.utc).isoformat()
    lane.each([c['key'] for c in load('dmoj', '_contests') if c['end_time'] < now],
              lambda key: json.loads(lane.get(f'https://dmoj.ca/api/v2/contest/{key}'))['data']['object'])


def kattis():
    lane = Lane('kattis', 0.6, together=2)

    def table(url):
        rows, page = {}, 1
        while True:
            body = lane.get(f'{url}?page={page}')
            found = {}
            for row in re.findall(r'<tr class="[^"]*"\s*>(.*?)</tr>', body, re.S):
                link = re.search(r'href="/problems/([^"/?]+)"\s*>(.*?)</a>', row, re.S)
                level = re.search(r'difficulty_number[^>]*>\s*([\d.]+(?:\s*-\s*[\d.]+)?)', row)
                if link:
                    found[link[1]] = {'code': link[1], 'title': text(link[2]), 'rating': level[1] if level else ''}
            if not set(found) - set(rows):
                return list(rows.values())
            rows.update(found)
            page += 1
    lane.save('_problems', table('https://open.kattis.com/problems'))
    sources, page = [], 1
    while True:
        found = re.findall(r'href="/problem-sources/([^"?]+)"', lane.get(f'https://open.kattis.com/problem-sources?page={page}'))
        if not set(found) - set(sources):
            break
        sources += [s for s in dict.fromkeys(found) if s not in sources]
        page += 1
    lane.save('_sources', sources)
    lane.each(sources, lambda source: table(f'https://open.kattis.com/problem-sources/{source}'))


def ojuz():
    lane = Lane('ojuz', 0.6, together=2)

    def read(path):
        body = lane.get(f'https://oj.uz/problems/source{path}?locale=en')
        rows = body[body.find('<tbody'):]
        title = re.search(r'<h2 class="page-banner-title">(.*?)</h2>', body, re.S)
        crumbs = re.search(r'<ol class="breadcrumb">(.*?)</ol>', body, re.S)
        return {'title': text(title[1]) if title else '',
                'crumbs': [t for t in (text(c) for c in re.findall(r'<li.*?</li>', crumbs[1] if crumbs else '', re.S)) if t],
                'sources': list(dict.fromkeys(re.findall(r'href="/problems/source/([^"?/]+)"', rows))),
                'problems': [[c, text(t)] for c, t in re.findall(r'href="/problem/view/([^"]+)">(.*?)</a>', rows, re.S)]}
    top = lane.save('_top', read(''))
    level = top['sources']
    seen = set(level)
    while level:
        for source in level:  # Categories still grow; the contests in them do not.
            kept = load('ojuz', source)
            if kept and kept['sources']:
                lane.path(source).unlink()
        lane.each(level, lambda source: read(f'/{source}'))
        level = [s for parent in level for s in (load('ojuz', parent) or {}).get('sources', []) if s not in seen]
        level = list(dict.fromkeys(level))
        seen.update(level)
    lane.save('_all', sorted(seen))


def cses():
    lane = Lane('cses', 0.6)
    body = lane.get('https://cses.fi/contests')
    listed = [[number, text(title)] for title, number in re.findall(r'<h2>(.*?)</h2>.*?href="/(\d+)/list/"', body, re.S)]
    lane.save('_contests', listed)

    def read(number):
        page = lane.get(f'https://cses.fi/{number}/list/')
        times = [re.search(rf'contest_{edge} = (\d+)', page) for edge in ('start', 'end')]
        return {'start': int(times[0][1]) if times[0] else 0, 'end': int(times[1][1]) if times[1] else 0,
                'tasks': [[slot, text(name)] for slot, name in re.findall(rf'href="/{number}/task/([^"/]+)/?">(.*?)</a>', page, re.S)]}
    lane.each([number for number, _ in listed], read)


def icpc():
    lane = Lane('icpc', 1)
    base = 'https://icpc-contest-archive.github.io/contests'
    rows = []
    for row in re.findall(r'<tr><td class="name">.*?</tr>', lane.get(f'{base}/problem/index.html'), re.S):
        page, name = re.search(r'href="\.\./problem/([^"]+)">(.*?)</a>', row, re.S).groups()
        slot = re.search(r'<td class="letter">(.*?)</td>', row, re.S)
        rows.append({'page': page, 'name': text(name), 'slot': text(slot[1]) if slot else '',
                     'set': re.search(r'href="\.\./problemset/([^"]+)\.html"', row)[1],
                     'judges': [html.unescape(u) for u in re.findall(r'<a class="jl[^>]*? href="(https?://[^"]+)"', row)]})
    lane.save('_problems', rows)
    contests = {}
    for row in re.findall(r'<tr><td class="name">.*?</tr>', lane.get(f'{base}/contest/index.html'), re.S):
        key, title = re.search(r'href="\.\./contest/([^"]+)\.html"(?: title="([^"]*)")?', row).groups()
        date = re.search(r'^.*?</td><td class="nw" data-v="([\d-]*)"', row, re.S)
        series = re.search(r'href="\.\./series/[^"]+" title="([^"]+)"', row)
        year = re.search(r'\d{4}$', key)
        contests[key] = {'name': re.sub(r' · [\d-]+$', '', text(title)) if title else ' '.join(x for x in (text(series[1]) if series else key.upper(), year and year[0]) if x),
                         'date': date[1] if date and date[1] else year[0] if year else ''}
    lane.save('_contests', contests)
    # A set of problems nearly always has the name of its contest. The others served several contests of one day.
    sets = {}
    for row in re.findall(r'<tr><td class="name">.*?</tr>', lane.get(f'{base}/problemset/index.html'), re.S):
        key, title = re.search(r'href="\.\./problemset/([^"]+)\.html"(?: title="([^"]*)")?', row).groups()
        used = [c for c in re.findall(r'href="\.\./contest/([^"]+)\.html"', row) if c in contests]
        own = contests.get(key) or (contests[used[0]] if used else {'name': key.replace('-', ' ').upper(), 'date': (re.findall(r'\d{4}$', key) or [''])[0]})
        sets[key] = {'name': re.sub(r' · [\d-]+$', '', text(title)) if title and key not in contests else own['name'], 'date': own['date'],
                     'listed': key in contests or bool(used),
                     'page': f'{base}/contest/{key}.html' if key in contests else f'{base}/problemset/{key}.html'}
    lane.save('_sets', sets)


def library_checker():
    lane = Lane('library-checker', 1)
    lane.save('_problems', json.loads(lane.get('https://v3.api.judge.yosupo.jp/problems'))['problems'])


SITES = {f.__name__.replace('_', '-'): f for f in
         (codeforces, atcoder, leetcode, codechef, dmoj, kattis, ojuz, cses, icpc, library_checker)}


# ---------- merging ----------

def csv_rows(name):
    import csv
    with open(LIBRARY / 'Data' / name, encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))


def date_of(seconds):
    return datetime.fromtimestamp(seconds, timezone.utc).strftime('%Y-%m-%d') if seconds else ''


def merge():
    stored = {}
    with open(LIBRARY / 'Data' / 'Questions.jsonl', encoding='utf8') as f:
        for line in f:
            if line.strip():
                row = json.loads(line)
                stored[row['id']] = row
    # The Ladder draws each day's problems from the offline ones by rating and tag, so those keep the values they have.
    with sqlite3.connect(f"file:{(ROOT / 'data' / 'extra-statements.db').as_posix()}?mode=ro", uri=True) as extra:
        fixed = {r[0] for r in extra.execute('SELECT problem_id FROM extra_statements')} | {i for i, r in stored.items() if r.get('local')}
    problems = {}   # id -> whole row for a new problem, changed fields for a stored one
    contests, slots, leet_slots, others, aliases = [], [], [], [], {}
    cf_tasks = {}

    def add(platform, code, **fields):
        id = f'{platform}:{code}'
        if id in fixed:
            pass
        elif id in stored:
            changed = {k: v for k, v in fields.items() if k in ('rating', 'solves', 'tags') and v not in ('', None) and v != stored[id].get(k)}
            if changed:
                problems[id] = {**problems.get(id, {}), **changed}
        elif id not in problems:
            problems[id] = {'id': id, 'platform': platform, 'code': code, 'title': code, 'url': '', 'series': '', 'rating': '',
                            'tags': '', 'source': platform, 'local': '', 'review': '', 'group': id, 'format': 'Judge link', **fields}
        return id

    def contest(key, platform, number, title, division, date, minutes, rule, url, tasks):
        tasks = list({t[1]: t for t in tasks}.values())
        if tasks:
            others.append({'key': key, 'platform': platform, 'contest_id': number, 'title': title, 'division': division, 'date': date,
                           'minutes': max(30, min(360, round(minutes))), 'rule': rule, 'url': url, 'tasks': tasks})

    known = {(r['Platform'], r['ID']) for r in csv_rows('Contests.csv')}

    # Codeforces
    listed = {c['id']: c for c in load('cf', '_contests')}
    data = load('cf', '_problems')
    solved = {(s['contestId'], s['index']): s['solvedCount'] for s in data['problemStatistics']}
    by_name = defaultdict(list)
    for p in data['problems']:
        c = listed.get(p['contestId'], {})
        id = add('Codeforces', f"{p['contestId']}/{p['index']}", title=p['name'], contest=p['contestId'], slot=p['index'],
                 url=f"https://codeforces.com/problemset/problem/{p['contestId']}/{p['index']}", series=c.get('name', ''),
                 rating=p.get('rating', ''), tags=' | '.join(p['tags']), solves=solved.get((p['contestId'], p['index'])),
                 kind=p['type'], source='Codeforces API', date=date_of(c.get('startTimeSeconds')))
        by_name[p['name'].strip().lower()].append((c.get('startTimeSeconds', 0), p['contestId'], id))
        cf_tasks.setdefault(p['contestId'], []).append([p['index'], id, f"https://codeforces.com/contest/{p['contestId']}/problem/{p['index']}"])
    for number, c in listed.items():
        whole = load('cf', number)
        if whole and whole.get('problems'):
            tasks = []
            for p in whole['problems']:
                own = f"Codeforces:{number}/{p['index']}"
                url = f"https://codeforces.com/contest/{number}/problem/{p['index']}"
                twins = [id for start, other, id in by_name[p['name'].strip().lower()] if other != number and abs(start - c['startTimeSeconds']) <= DAY]
                if own not in stored and own not in problems and twins:
                    aliases[own] = twins[0]
                    tasks.append([p['index'], twins[0], url])
                    continue
                add('Codeforces', f"{number}/{p['index']}", title=p['name'], contest=number, slot=p['index'], url=url, series=c['name'],
                    rating=p.get('rating', ''), tags=' | '.join(p.get('tags', [])), kind=p.get('type', ''), source='Codeforces API',
                    date=date_of(c['startTimeSeconds']))
                tasks.append([p['index'], own, url])
            cf_tasks[number] = tasks
        if c['phase'] == 'FINISHED' and cf_tasks.get(number) and ('Codeforces', str(number)) not in known:
            contests.append(['Codeforces', str(number), c['name'], date_of(c['startTimeSeconds']), c['durationSeconds'], f'https://codeforces.com/contest/{number}'])

    for p in load('cf', '_sgu') or []:
        add('Codeforces', f"acmsguru/{p['index']}", title=p['name'], url=f"https://codeforces.com/problemsets/acmsguru/problem/99999/{p['index']}",
            series='SGU archive', source='Codeforces API')

    # AtCoder
    listed = {c['id']: c for c in load('atcoder', '_contests')}
    models = load('atcoder', '_problem-models')
    for p in load('atcoder', '_problems'):
        level = models.get(p['id'], {}).get('difficulty')
        add('AtCoder', p['id'], title=p['name'], contest=p['contest_id'], slot=p['problem_index'], series=p['contest_id'],
            url=f"https://atcoder.jp/contests/{p['contest_id']}/tasks/{p['id']}", rating='' if level is None else round(level),
            source='AtCoder Problems', date=date_of(listed.get(p['contest_id'], {}).get('start_epoch_second')))
    old = {(r['Contest'], r['Key']) for r in csv_rows('AtCoder contest slots.csv')}
    for t in load('atcoder', '_contest-problem'):
        if (t['contest_id'], f"AtCoder:{t['problem_id']}") not in old:
            slots.append([t['contest_id'], t['problem_index'], f"AtCoder:{t['problem_id']}",
                          f"https://atcoder.jp/contests/{t['contest_id']}/tasks/{t['problem_id']}"])
    for c in listed.values():
        if ('AtCoder', c['id']) not in known:
            contests.append(['AtCoder', c['id'], c['title'], date_of(c['start_epoch_second']), c['duration_second'], f"https://atcoder.jp/contests/{c['id']}"])

    # LeetCode
    number_of = {}
    for q in load('leetcode', '_questions'):
        if not q['questionFrontendId'].isdigit():
            continue
        number_of[q['titleSlug']] = q['questionFrontendId']
        paid = q['isPaidOnly']
        add('LeetCode', q['questionFrontendId'], title=q['title'], url=f"https://leetcode.com/problems/{q['titleSlug']}/",
            series=q['categoryTitle'], rating=q['difficulty'], tags=' | '.join(t['name'] for t in q['topicTags'] or []), role='Premium' if paid else 'Free',
            access='Premium' if paid else 'Free', source='LeetCode', format='Premium link' if paid else 'Judge link')
    for path in sorted((CACHE / 'leetcode').glob('[!_]*.json')):
        c = json.loads(path.read_text(encoding='utf8'))
        for n, q in enumerate((c or {}).get('questions') or [], 1):
            if q['titleSlug'] in number_of:
                leet_slots.append([c['title'], date_of(c['startTime']), str(n), number_of[q['titleSlug']], f"https://leetcode.com/problems/{q['titleSlug']}/", c['titleSlug']])

    # CodeChef
    for p in load('codechef', '_problems'):
        add('CodeChef', p['code'], title=p['name'], url=f"https://www.codechef.com/problems/{p['code']}", series=p['contest_code'] or '',
            rating=p['difficulty_rating'] if int(p['difficulty_rating'] or 0) > 0 else '', solves=int(p['distinct_successful_submissions'] or 0),
            source='CodeChef')
    for path in sorted((CACHE / 'codechef').glob('[!_]*.json')):
        c = json.loads(path.read_text(encoding='utf8'))
        coded = [p for p in c.get('problems', []) if p['code']]
        scored = [p for p in coded if p['category_name'] != 'unscored'] or coded
        tasks = []
        for p in coded:
            here = f"https://www.codechef.com/{c['code']}/problems/{p['code']}"
            id = add('CodeChef', p['code'], title=p['name'], url=f"https://www.codechef.com/problems/{p['code']}" if p['is_added_to_practice'] else here,
                     series=c['code'], source='CodeChef')
            if id not in stored and 'solves' not in problems[id]:
                problems[id]['solves'] = int(p['successful_submissions'] or 0)
            if p in scored:
                tasks.append([chr(65 + len(tasks)) if len(tasks) < 26 else str(len(tasks) + 1), id, here])
        span = c.get('time') or {'start': 0, 'end': 7200}
        division = re.sub(r'^Division (\d)$', r'Div. \1', c.get('division') or '')
        name = c.get('name') or c.get('code')
        contest(f"cc:{c.get('code')}", 'CodeChef', c.get('code'), f'{name} · {division}' if division and not re.search(r'\bdiv', name, re.I) else name, division or 'CodeChef',
                date_of(span['start']), (span['end'] - span['start']) / 60,
                'icpc_20m_penalty' if c.get('penalty') else 'no_penalty', f"https://www.codechef.com/{c.get('code')}", tasks)

    # DMOJ
    for p in load('dmoj', '_problems'):
        if p['is_public'] and not p['is_organization_private']:
            add('DMOJ', p['code'], title=p['name'], url=f"https://dmoj.ca/problem/{p['code']}", series=p['group'], rating=p['points'],
                tags=' | '.join(p['types']), source='DMOJ API')
    for path in sorted((CACHE / 'dmoj').glob('[!_]*.json')):
        c = json.loads(path.read_text(encoding='utf8'))
        if c.get('is_private') or c.get('is_organization_private') or not c.get('problems'):
            continue
        start, end = (datetime.fromisoformat(c[k]).timestamp() for k in ('start_time', 'end_time'))
        tasks = [[p['label'], add('DMOJ', p['code'], title=p['name'], url=f"https://dmoj.ca/problem/{p['code']}", source='DMOJ API'),
                  f"https://dmoj.ca/problem/{p['code']}"] for p in c['problems'] if p.get('code')]
        style = (c.get('format') or {}).get('name', '')
        contest(f"dmoj:{c['key']}", 'DMOJ', c['key'], c['name'], 'DMOJ', c['start_time'][:10], (c['time_limit'] or end - start) / 60,
                {'atcoder': 'atcoder_5m_penalty', 'icpc': 'icpc_20m_penalty'}.get(style, 'no_penalty'), f"https://dmoj.ca/contest/{c['key']}", tasks)

    # Kattis: contests are the problem sources. "Past contests" on the site are private practice rooms.
    def kattis_problem(p):
        level = p['rating']
        return add('Kattis', p['code'], title=p['title'], url=f"https://open.kattis.com/problems/{p['code']}", rating=level, source='Open Kattis')
    for p in load('kattis', '_problems'):
        kattis_problem(p)
    for source in load('kattis', '_sources'):
        rows = load('kattis', source)
        if not isinstance(rows, list) or len(rows) < 2:
            continue
        name = text(urllib.parse.unquote(source))
        year = re.search(r'(?:19|20)\d\d', name)
        if re.match(r'[A-Z]-\d{3}\b', name) or not (year or re.search(r'contest|cup|battle|jam|challenge|olymp', name, re.I)):
            continue  # A course or a publisher; its problems are in the library all the same.
        contest(f'kattis:{name}', 'Kattis', name, name, 'Kattis', year[0] if year else '', 300, 'icpc_20m_penalty',
                f'https://open.kattis.com/problem-sources/{source}',
                [[chr(65 + n) if n < 26 else str(n + 1), kattis_problem(p), f"https://open.kattis.com/problems/{p['code']}"] for n, p in enumerate(rows)])

    # oj.uz: an olympiad by its days when every task is in one of them, else as a whole. Course chapters are not contests.
    pages = {s: load('ojuz', s) for s in load('ojuz', '_all')}
    pages = {s: c for s, c in pages.items() if c and c.get('problems')}
    skip = {'basic', 'tutorial'}
    for source, c in pages.items():
        days = [d for d in c['sources'] if d in pages]
        in_days = {code for d in days for code, _ in pages[d]['problems']}
        if days and (in_days >= {code for code, _ in c['problems']} or not re.search(r'(?:19|20)\d\d', c['title'])):
            skip.add(source)
        elif days:
            skip.update(days)
    for source, c in pages.items():
        title = re.sub(r' - Sources$', '', c['title'])
        year = re.search(r'(?:19|20)\d\d', title)
        tasks = [[str(n), add('oj.uz', code, title=code if t == 'Untitled' else t, url=f'https://oj.uz/problem/view/{code}', series=code.split('_')[0].rstrip('0123456789') or 'oj.uz', source='oj.uz'),
                  f'https://oj.uz/problem/view/{code}'] for n, (code, t) in enumerate(c['problems'], 1)]
        if source not in skip:
            contest(f'ojuz:{source}', 'oj.uz', source, title, 'oj.uz', year[0] if year else '', 300, 'no_penalty', f'https://oj.uz/problems/source/{source}', tasks)

    # CSES
    for number, title in load('cses', '_contests'):
        c = load('cses', number)
        tasks = [[slot, add('CSES', f'{number}/{slot}', title=name, url=f'https://cses.fi/{number}/task/{slot}', series=title, contest=number,
                            slot=slot, date=date_of(c['start']), source='CSES contests'), f'https://cses.fi/{number}/task/{slot}'] for slot, name in c.get('tasks', [])]
        contest(f'cses:{number}', 'CSES', number, title, 'CSES', date_of(c.get('start')), ((c.get('end') or 0) - (c.get('start') or 0)) / 60,
                'icpc_20m_penalty' if 'HIIT' in title else 'no_penalty', f'https://cses.fi/{number}/list/', tasks)

    # ICPC regionals. A task that a judge in the library already has keeps that judge's entry.
    judges = [(r'^https://open\.kattis\.com/problems/([\w.-]+)$', 'Kattis:{}'), (r'^https://codeforces\.com/(?:contest|problemset/problem)/(\d+)/(?:problem/)?(\w+)$', 'Codeforces:{}/{}'),
              (r'^https://dmoj\.ca/problem/(\w+)$', 'DMOJ:{}'), (r'^https://www\.codechef\.com/(?:\w+/)?problems/(\w+)$', 'CodeChef:{}'),
              (r'^https://www\.spoj\.com/problems/(\w+)/?$', 'SPOJ:{}')]
    order = ['open.kattis.com', 'codeforces.com', 'dmoj.ca', 'codechef.com', 'spoj.com', 'qoj.ac', 'acmicpc.net', 'onlinejudge.org', 'kattis.com']
    listed = load('icpc', '_sets')
    finals = {str(r['contest']) for r in stored.values() if r['platform'] == 'ICPC'}
    # The archive also keeps sets of contests that are no part of ICPC: university, provincial and open contests.
    # No contest in its index uses those sets. (NKP is listed, its preliminary rounds are not.) Their IDs keep "ICPC:" for saved progress.
    stem = lambda key: re.sub(r'-?\d{4}.*', '', key)
    official = {stem(key) for key in load('icpc', '_contests')} | {'nkp-preliminary'}
    sets = defaultdict(list)
    for p in load('icpc', '_problems'):
        sets[p['set']].append(p)
    for key, rows in sets.items():
        info = listed[key]
        final = re.fullmatch(r'wf-(\d{4})', key)
        if final and final[1] in finals:
            continue  # The library has these World Finals with their statements.
        series = f'World Finals {final[1]}' if final else info['name']
        site = 'ICPC' if final or info['listed'] or stem(key) in official else 'Other contests'
        tasks = []
        for n, p in enumerate(rows, 1):
            slot = p['slot'] or str(n)
            if any(slot == t[0] for t in tasks):
                slot = f'{slot}-{n}'
            id = next((i for i in (pattern.format(*m.groups()) for u in p['judges'] for r, pattern in judges for m in [re.match(r, u)] if m)
                       if i in stored or i in problems), None)
            live = [u for u in p['judges'] if 'web.archive.org' not in u]
            url = min(live, key=lambda u: next((k for k, h in enumerate(order) if h in u), 99), default=f"https://icpc-contest-archive.github.io/contests/problem/{p['page']}")
            if not id:
                id = add('ICPC', f'{key}/{slot}', title=p['name'], url=url, series=series, contest=key, slot=slot, date=info['date'], source='ICPC contest archive')
                if id in problems:
                    problems[id]['platform'] = site
            tasks.append([slot, id, url])
        if len(tasks) > 2:  # Of some sets only one or two names are known.
            contest(f'icpc:{key}', site, key, f'ICPC {series}' if final else info['name'], 'World Finals' if final else 'Regional' if site == 'ICPC' else 'Other', info['date'], 300,
                    'icpc_20m_penalty', info['page'], tasks)

    # Codeforces Gym. A regional that is also in the ICPC archive keeps the entries made above.
    by_url = {p['url']: id for id, p in problems.items() if p.get('platform') in ('ICPC', 'Other contests')}
    for c in load('cf', '_gyms') or []:
        tasks = []
        for p in (load('cf', c['id']) or {}).get('problems', []):
            url = f"https://codeforces.com/gym/{c['id']}/problem/{p['index']}"
            tasks.append([p['index'], by_url.get(url) or add('Codeforces', f"gym/{c['id']}/{p['index']}", title=p['name'], url=url, series=c['name'],
                                                             contest=c['id'], slot=p['index'], date=date_of(c.get('startTimeSeconds')), source='Codeforces Gym'), url])
        contest(f"gym:{c['id']}", 'Codeforces', str(c['id']), c['name'], 'Gym', date_of(c.get('startTimeSeconds')), c['durationSeconds'] / 60,
                'no_penalty' if c['type'] == 'IOI' else 'icpc_20m_penalty', f"https://codeforces.com/gym/{c['id']}", tasks)

    # Contests whose problems the library already has: World Finals, IOI days, USACO divisions
    groups = defaultdict(list)
    for p in stored.values():
        if p['platform'] in ('ICPC', 'IOI', 'USACO'):
            groups[p['platform'], p['series'], str(p['contest'])].append(p)
    months = {'January': '01', 'February': '02', 'March': '03', 'November': '11', 'December': '12'}
    for (platform, series, number), rows in groups.items():
        if platform == 'ICPC':
            contest(f'icpc:wf-{number}', 'ICPC', number, f'ICPC {series}', 'World Finals', number, 300, 'icpc_20m_penalty',
                    f'https://icpcarchive.github.io/ICPC-World-Finals/{number}-ICPC-World-Finals/problems/index.html', [[p['slot'], p['id'], p['url']] for p in rows])
        elif platform == 'IOI':
            contest(f'ioi:{number}', 'IOI', number, series, 'IOI', number, 300, 'no_penalty', '',
                    [[str(n), p['id'], p['url']] for n, p in enumerate(rows, 1)])
        else:
            slug = re.sub(r'\W+', '-', series.lower())
            year, month = re.search(r'USACO (\d{4}) (\w+)', series).groups()
            level = re.search(r'Bronze|Silver|Gold|Platinum', series)
            contest(f'usaco:{slug}', 'USACO', number, series, level[0] if level else 'USACO', f'{year}-{months[month]}' if month in months else year, 240, 'no_penalty',
                    f'https://usaco.org/index.php?page={number}', [[str(n), p['id'], p['url']] for n, p in enumerate(rows, 1)])

    # Library Checker
    for p in load('library-checker', '_problems'):
        add('Library Checker', p['name'], title=p['title'], url=f"https://judge.yosupo.jp/problem/{p['name']}", source='Library Checker API')

    changed_cf = {str(n): t for n, t in cf_tasks.items()}
    OUT.write_text(json.dumps({'read_at': datetime.now(timezone.utc).strftime('%Y-%m-%d'), 'problems': problems, 'contests': contests,
                               'cf_tasks': changed_cf, 'atcoder_slots': slots, 'leetcode_slots': leet_slots, 'other_contests': others,
                               'aliases': aliases}, ensure_ascii=False), encoding='utf8')
    new = defaultdict(int)
    for id in problems:
        if id not in stored:
            new[problems[id]['platform']] += 1
    rooms = defaultdict(int)
    for c in others:
        rooms[c['platform']] += 1
    print(f'New problems: {sum(new.values())} {dict(new)}; changed: {len(problems) - sum(new.values())}')
    print(f'New contests: {len(contests)} Codeforces and AtCoder, {len({s[0] for s in leet_slots})} LeetCode, {dict(rooms)}; {len(aliases)} shared Codeforces tasks')


def run(name):
    try:
        SITES[name]()
        print(f'{name}: done', flush=True)
        return True
    except Exception:
        print(f'{name}: FAILED\n{traceback.format_exc()}', flush=True)
        return False


if __name__ == '__main__':
    names = [a for a in sys.argv[1:] if not a.startswith('--')] or list(SITES)
    if '--merge' not in sys.argv:
        with ThreadPoolExecutor(len(names)) as pool:
            failed = [n for n, ok in zip(names, pool.map(run, names)) if not ok]
        if failed:
            sys.exit(f"Not written, because these sites failed: {', '.join(failed)}. Run again; what was read is kept.")
    if '--no-merge' not in sys.argv:
        merge()
