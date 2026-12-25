"""Writes data/problem-set-statements.json: the statements of the Problem set that Summit has no own wording for.

They are the source site's own writing, kept for study on this computer: the file is not tracked by git, and
scripts/build-catalog-db.js also works without it. Tags, difficulty and solutions are left out.
Pages already in the folder are not downloaded again.
Run: python -I scripts/fetch-problem-set-statements.py <folder for the pages>
"""
import base64
import html
import json
import re
import sys
import time
import urllib.parse
import urllib.request
from pathlib import Path

from bs4 import BeautifulSoup, Comment, NavigableString

DATA = Path(__file__).resolve().parent.parent / 'data'
OUT = DATA / 'problem-set-statements.json'
KEEP = set('h2 h3 h4 h5 h6 p br ul ol li pre code b strong i em u s sub sup table thead tbody tfoot tr th td blockquote hr dl dt dd'.split())
DROP = {'script', 'style', 'noscript', 'button', 'svg', 'nav', 'template'}


def fetch(url):
    request = urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0'})
    with urllib.request.urlopen(request, timeout=40) as answer:
        return answer.read(), answer.headers.get_content_type()


def tree(svg):
    """A tree drawing as a picture. Its colours are class names of the source site, so they are written out here."""
    paint = {'line': 'stroke="#6b6b6b"', 'circle': 'fill="#262626" stroke="#6b6b6b"', 'text': 'fill="#f5c77e" font-family="Consolas,monospace" font-size="11"'}
    shapes = ''.join(
        f'<{e.name} {paint[e.name]} ' + ' '.join(f'{k}="{v}"' for k, v in e.attrs.items() if k not in ('class', 'data-testid')) + f'>{html.escape(e.get_text())}</{e.name}>'
        for e in svg.find_all(['line', 'circle', 'text']))
    picture = f'<svg xmlns="http://www.w3.org/2000/svg" width="{svg["width"]}" height="{svg["height"]}" viewBox="{svg["viewbox"]}">{shapes}</svg>'
    return f'<img src="data:image/svg+xml;base64,{base64.b64encode(picture.encode()).decode()}" alt="{html.escape(svg["aria-label"])}">'


def example(card, url):
    """An example drawn as a card, written like the examples of the other problems."""
    title, parts = card.find_all('div', recursive=False)
    values, trees, notes = [], '', ''
    for part in parts.find_all('div', recursive=False):
        label = part.div.get_text()
        lines = [' ' * int(re.search(r'padding-left:(\d+)ch', line['style'])[1]) + line.get_text() for line in part.select('div.whitespace-pre-wrap')]
        if lines:
            values.append(f'{label + ":":<8}' + ('\n' + ' ' * 8).join(lines))
        else:
            notes += f'<h4>{label}</h4>' + ''.join(read(child, url) for child in part.div.next_siblings)
        for svg in part.find_all('svg'):
            trees += f'<p><code>{html.escape(svg.parent.parent.div.get_text())}</code><br>{tree(svg)}</p>'
    return f'<h3>{title.get_text()}</h3><pre>{html.escape(chr(10).join(values), quote=False)}</pre>{trees}{notes}'


def read(node, url):
    """The node as plain statement HTML, with formulas as TeX."""
    if isinstance(node, Comment):
        return ''
    if isinstance(node, NavigableString):
        return html.escape(str(node), quote=False)
    classes = node.get('class') or []
    if node.name in DROP:
        return ''
    if 'katex' in classes or 'katex-display' in classes:
        tex = html.escape(node.find('annotation').get_text().strip())
        return f'<div class="math math-display">{tex}</div>' if 'katex-display' in classes else f'<span class="math math-inline">{tex}</span>'
    if node.name == 'div' and node.select_one(':scope > .space-y-3.p-3'):
        return example(node, url)
    if 'problem-diagram' in classes:
        # The site draws these with a script. The page itself has them in words.
        caption = node.select_one('.problem-diagram-caption')
        words = html.escape(node.select_one('.problem-diagram-art')['aria-label'])
        return (f'<em>{html.escape(caption.get_text())}</em><br>' if caption else '') + f'<strong>Diagram in words:</strong> {words}'
    if node.name == 'img':
        data, kind = fetch(urllib.parse.urljoin(url, node['src']))
        assert kind.startswith('image/'), (url, kind)
        return f'<img src="data:{kind};base64,{base64.b64encode(data).decode()}" alt="{html.escape(node.get("alt") or "")}">'
    inner = ''.join(read(child, url) for child in node.children)
    if node.name in ('br', 'hr'):
        return f'<{node.name}>'
    if node.name not in KEEP:
        return inner
    spans = ''.join(f' {a}="{node[a]}"' for a in ('colspan', 'rowspan') if str(node.get(a, '')).isdigit())
    return f'<{node.name}{spans}>{inner}</{node.name}>'


def limit(root, name):
    found = root.find(title=re.compile(f'^{name} limit'))
    # "Time limit for Python, per test case (base 2000ms)": the base is the limit before the language's extra time.
    base = found and (re.search(r'base ([\d.]+) ?(ms|s|MB)', found['title']) or re.search(r'([\d.]+) ?(ms|s|MB)', found.get_text()))
    return f'{base[1]} {base[2]}' if base else ''


def main(folder):
    folder.mkdir(parents=True, exist_ok=True)
    own = {p['slug'] for topic in json.loads((DATA / 'dsa.json').read_text('utf8')) for p in topic['problems']}
    statements = {}
    for problem in json.loads((DATA / 'problem-set.json').read_text('utf8'))['problems']:
        if problem['code'] in own:
            continue
        page = folder / f"{problem['code']}.html"
        if not page.exists():
            page.write_bytes(fetch(problem['url'])[0])
            time.sleep(1.2)
        body = BeautifulSoup(page.read_text('utf8'), 'html.parser').select_one('.problem-description')
        # Title, limits, tags and companies stand above the description, the constraints below it.
        text = ''.join(read(part, problem['url']) for part in [body, *body.next_siblings]).strip()
        assert len(re.sub('<[^>]+>', '', text)) > 80, problem['id']
        statements[problem['id']] = {'html': text, 'time_limit': limit(body.parent, 'Time'), 'memory_limit': limit(body.parent, 'Memory')}
    OUT.write_text(json.dumps(statements, ensure_ascii=False, indent=1) + '\n', encoding='utf8', newline='\n')
    print(f'{len(statements)} statements -> {OUT}')


main(Path(sys.argv[1]))
