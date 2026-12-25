"""Writes data/problem-set.json: title, level, topics and link of every problem on https://algoblazer.com/learn/all.

The statements are that site's own writing, so they are not in this file. scripts/fetch-problem-set-statements.py
keeps them on this computer only; without that, Summit reads one when the learner opens the problem.
Run: python scripts/fetch-problem-set.py
"""
import json
import re
import urllib.request
from pathlib import Path

SOURCE = 'https://algoblazer.com/learn/all'
OUT = Path(__file__).resolve().parent.parent / 'data' / 'problem-set.json'

request = urllib.request.Request(SOURCE, headers={'User-Agent': 'Mozilla/5.0'})
page = urllib.request.urlopen(request, timeout=60).read().decode('utf8')
data = ''.join(json.loads(f'"{part}"') for part in re.findall(r'self\.__next_f\.push\(\[1,"(.*?)"\]\)', page, re.S))
found = json.JSONDecoder().raw_decode(data[data.index('{"data":{"problems":['):])[0]['data']['problems']

problems = [{
    'id': f"Problem set:{p['slug']}",
    'code': p['slug'],
    'title': p['title'],
    'url': f"https://algoblazer.com/learn/{p['slug']}",
    'level': p['difficulty'],
    'topics': list(dict.fromkeys(x['name'] for x in p['categories'] + p['tags'])),
    'date': p['publishedAt'][:10],
} for p in found]
problems.sort(key=lambda p: (['bronze', 'silver', 'gold', 'platinum'].index(p['level']), p['title']))
assert len(problems) > 400 and len({p['id'] for p in problems}) == len(problems)
OUT.write_text(json.dumps({'source': SOURCE, 'count': len(problems), 'problems': problems}, ensure_ascii=False, indent=1) + '\n', encoding='utf8', newline='\n')
print(f'{len(problems)} problems -> {OUT}')
