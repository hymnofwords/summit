import test from 'node:test';
import assert from 'node:assert/strict';
import { renderLearnMarkdown, parseFrontMatter } from '../scripts/lib/learn-markdown.js';
import { texToMathML, texToUnicodePlain } from '../scripts/lib/tex2mathml.js';
import { extractCppRegion, highlightCpp } from '../scripts/lib/highlight-cpp.js';
import { sanitizeSvg } from '../scripts/lib/svg-sanitize.js';

test('Learn Render §7.1: All Markdown constructs render cleanly to safe HTML', () => {
  const md = `> [!story]
> A tiny real-world problem.

> Plain quote line.

### Subheading One
Paragraph with *italic*, **bold**, ~~strike~~, \`inline_code\`, <kbd>Ctrl</kbd>, H<sub>2</sub>O, x<sup>2</sup>, and a break<br>next line.

#### Nested Details
- Level 1 item
  - Level 2 item
    1. Ordered level 3
- Back to level 1

| Col A | Col B | Col C |
|:---|:---:|---:|
| Left | Center | Right |

\`\`\`pseudo
while lo + 1 < hi:
    mid = (lo + hi) / 2
\`\`\`

<details class="answer">
<summary>Show answer</summary>
The answer is $O(\\log n)$.
</details>

See [[DS-08.01|Custom Link]] and [[book:CLRS:590|CLRS p. 590]].
`;

  const res = renderLearnMarkdown(md, {
    file: 'sample.md',
    resolveInternalLink: (target, label) => ({ id: target, label: label || target, level: 4 })
  });

  assert.match(res.html, /<aside class="callout callout-story" role="note">/);
  assert.match(res.html, /<blockquote><p>Plain quote line\.<\/p><\/blockquote>/);
  assert.match(res.html, /<h3 id="subheading-one">Subheading One<\/h3>/);
  assert.match(res.html, /<h4 id="nested-details">Nested Details<\/h4>/);
  assert.match(res.html, /<em>italic<\/em>/);
  assert.match(res.html, /<strong>bold<\/strong>/);
  assert.match(res.html, /<del>strike<\/del>/);
  assert.match(res.html, /<code>inline_code<\/code>/);
  assert.match(res.html, /<kbd>Ctrl<\/kbd>/);
  assert.match(res.html, /<sub>2<\/sub>/);
  assert.match(res.html, /<sup>2<\/sup>/);
  assert.match(res.html, /<table class="learn-table"><thead>/);
  assert.match(res.html, /text-align:center/);
  assert.match(res.html, /text-align:right/);
  assert.match(res.html, /<pre class="lang-pseudo"><code>/);
  assert.match(res.html, /<details class="answer" data-q="q_[0-9a-f]{8}">/);
  assert.match(res.html, /<a class="learn-link" href="#" data-learn-target="DS-08\.01" data-level="4">Custom Link<\/a>/);
  assert.match(res.html, /<a class="book-link" href="#" data-book="CLRS" data-page="590">CLRS p\. 590<\/a>/);
  assert.equal(res.toc.length, 2);
});

test('Learn Render §7.2: Complete TeX subset converts to MathML Core with TeX annotation; unknown command throws', () => {
  const formulas = [
    'x^2 + y_i',
    '\\frac{a+b}{c} + \\dfrac{1}{2}',
    '\\sqrt{x} + \\sqrt[3]{y} + \\binom{n}{k}',
    '\\sum_{i=1}^{n} i^2 + \\prod_{p \\le n} p + \\int_0^1 x\\,dx',
    'a \\le b \\ge c \\ne d \\approx e \\equiv f \\pmod{m} + x \\bmod y',
    'p \\mid q \\nmid r \\cdot s \\times t \\div u \\pm v',
    '\\left\\lfloor \\frac{n}{2} \\right\\rfloor + \\lceil x \\rceil + \\langle u, v \\rangle',
    '\\log n + \\ln x + \\min(a,b) + \\max(a,b) + \\gcd(a,b) + \\operatorname{lcp}(i,j) + \\text{if } n > 0',
    '\\mathbb{Z} \\cup \\mathcal{O} \\cap \\mathbf{v}',
    '\\alpha + \\beta + \\Omega(\\infty) \\to \\Rightarrow \\iff',
    'x \\in S, y \\notin T, A \\subseteq B, \\emptyset, \\forall x \\exists y',
    'a_1, \\ldots, a_n, 1 + \\cdots + n, \\overline{x}, \\hat{y}, \\tilde{z}, \\vec{v}',
    '\\begin{pmatrix} 1 & 2 \\\\ 3 & 4 \\end{pmatrix}',
    '\\begin{bmatrix} a & b \\end{bmatrix} + \\begin{vmatrix} c & d \\end{vmatrix}',
    '\\begin{cases} 1 & n = 0 \\\\ n \\cdot (n-1)! & n > 0 \\end{cases}',
    '\\begin{aligned} x &= 1 \\\\ y &= 2 \\end{aligned}'
  ];

  for (const f of formulas) {
    const ml = texToMathML(f, { display: true });
    assert.match(ml, /<math xmlns="http:\/\/www\.w3\.org\/1998\/Math\/MathML" display="block">/);
    assert.match(ml, /<annotation encoding="application\/x-tex">/);
  }

  assert.throws(() => texToMathML('\\nonexistentcmd{x}'), /Unsupported TeX command/);
});

test('Learn Render §7.3: C++20 highlighter emits token classes, escapes HTML, and extracts regions', () => {
  const src = `#include <vector>
// [region core]
long long add(int a, int b) {
    // comment with <script>
    string s = "hi";
    char c = 'x';
    return (long long)a + b + 42LL;
}
// [endregion]
`;
  const region = extractCppRegion(src, 'core');
  assert.ok(!region.includes('#include'));
  assert.ok(!region.includes('[region'));
  const html = highlightCpp(region);
  assert.match(html, /class="tok-type">long<\/span>/);
  assert.match(html, /class="tok-fn">add<\/span>/);
  assert.match(html, /class="tok-com">\/\/ comment with &lt;script&gt;<\/span>/);
  assert.match(html, /class="tok-str">&quot;hi&quot;<\/span>/);
  assert.match(html, /class="tok-chr">&#39;x&#39;<\/span>/);
  assert.match(html, /class="tok-kw">return<\/span>/);
  assert.match(html, /class="tok-num">42LL<\/span>/);
  assert.match(html, /class="tok-op">\+<\/span>/);
});

test('Learn Render §7.4: SVG sanitiser removes scripts/on*/foreignObject/external hrefs and prefixes IDs', () => {
  const dirty = `<svg xmlns="http://www.w3.org/2000/svg" onclick="alert(1)">
    <script>evil()</script>
    <foreignObject><div>bad</div></foreignObject>
    <style>.x{fill:red}</style>
    <image href="https://evil.example/a.png"/>
    <defs><marker id="arrow"><path d="M0 0 L5 5"/></marker></defs>
    <line x1="0" y1="0" x2="10" y2="10" marker-end="url(#arrow)" onmouseover="boom()"/>
    <use href="#arrow"/>
    <use href="https://evil.example/x.svg#a"/>
  </svg>`;

  const { svg, removed } = sanitizeSvg(dirty, { idPrefix: 'DS-08.01_tree', titleText: 'Tree diagram' });
  assert.ok(!svg.includes('<script'));
  assert.ok(!svg.includes('foreignObject'));
  assert.ok(!svg.includes('<style'));
  assert.ok(!svg.includes('<image'));
  assert.ok(!svg.includes('onclick'));
  assert.ok(!svg.includes('onmouseover'));
  assert.ok(!svg.includes('evil.example'));
  assert.match(svg, /id="DS-08_01_tree__arrow"/);
  assert.match(svg, /url\(#DS-08_01_tree__arrow\)/);
  assert.match(svg, /href="#DS-08_01_tree__arrow"/);
  assert.match(svg, /role="img" aria-labelledby="DS-08_01_tree__title"/);
  assert.match(svg, /<title id="DS-08_01_tree__title">Tree diagram<\/title>/);
  assert.ok(removed.length >= 5);
});

test('Learn Render §7.5 & §6.4: Front-matter grammar and reading-time arithmetic', () => {
  const parsed = parseFrontMatter(`---
id: DS-08.03
title: "Building, the tree"
level: L4
hard: false
prereqs: [DS-08.01, DS-08.02]
cues: ["range sum", "q <= 2e5"]
---
Body text here.
`, { file: '03-build.md' });
  assert.equal(parsed.frontMatter.id, 'DS-08.03');
  assert.equal(parsed.frontMatter.title, 'Building, the tree');
  assert.equal(parsed.frontMatter.hard, false);
  assert.deepEqual(parsed.frontMatter.prereqs, ['DS-08.01', 'DS-08.02']);

  // 250 visible words -> ceil(250/200) = 2 min + 1 long code block (35 lines) -> 3 min; table excluded from word count
  const words250 = Array.from({ length: 250 }, (_, i) => `word${i}`).join(' ');
  const r = renderLearnMarkdown(`${words250}\n\n| A | B |\n|---|---|\n| extra1 extra2 | extra3 extra4 |\n\n{{code: fake.cpp}}`, {
    file: 'rt.md',
    resolveCode: () => ({ html: '<figure class="code-block"><pre><code></code></pre></figure>', lineCount: 35, caption: 'fake.cpp' })
  });
  assert.equal(r.wordCount, 250);
  assert.equal(r.readMinutes, 3);
});

test('Learn Render §22 (G6, G9, G10, G11): MathML function spacing, Unicode search text, stable data-q, SVG viewBoxWidth & size option', () => {
  // G10: named functions emit invisible function-application spacing; fences emit fence/stretchy attributes
  const mlLog = texToMathML('\\lceil \\log_2 n \\rceil + \\operatorname{lcp}(i, j)');
  assert.match(mlLog, /<mi mathvariant="normal">log<\/mi>/);
  assert.match(mlLog, /<mo rspace="0\.1667em">&#x2061;<\/mo><mi>n<\/mi>/);
  assert.match(mlLog, /<mo fence="true" stretchy="false">⌈<\/mo>/);
  assert.match(mlLog, /<mo fence="true" stretchy="false">⌉<\/mo>/);

  const mlSimpleLog = texToMathML('\\log n');
  assert.match(mlSimpleLog, /<mi mathvariant="normal">log<\/mi><mo rspace="0\.1667em">&#x2061;<\/mo><mi>n<\/mi>/);

  // G9: texToUnicodePlain converts TeX cleanly to readable Unicode
  const mlSum = texToMathML('\\sum_{k=0}^{n} 2 = O(\\log n) + \\left( \\frac{a}{b} \\right)');
  assert.match(mlSum, /<mo stretchy="false">\(<\/mo>/);
  assert.match(mlSum, /<mo stretchy="true">\(<\/mo>/);

  const uni = texToUnicodePlain('\\lceil \\log_2 n \\rceil \\le 2 \\cdot 10^5');
  assert.ok(!uni.includes('\\lceil') && !uni.includes('\\log'), `Raw TeX leaked: ${uni}`);
  assert.ok(uni.includes('⌈') && uni.includes('⌉') && uni.includes('≤'));

  // G6: explicit {#q-name} and deterministic hash data-q; G11: {size=m} passed to resolveImage
  let capturedImageOpts = null;
  const md = `### Heading A
Text with $\\lceil \\log_2 n \\rceil$ bound.

### Heading B
![Tree diagram](img/tree.svg){size=m}

<details class="answer">
<summary>First explicit question {#q-explicit}</summary>
Answer 1
</details>

<details class="answer">
<summary>Second auto hashed question</summary>
Answer 2
</details>
`;
  const rendered = renderLearnMarkdown(md, {
    file: 'g-checks.md',
    resolveImage: (src, alt, ctx, opts) => {
      capturedImageOpts = { src, alt, ctx, opts };
      return { html: `<figure class="learn-figure" data-size="${opts?.size || 'm'}"></figure>` };
    }
  });
  assert.match(rendered.html, /<details class="answer" data-q="q-explicit">\s*<summary>First explicit question<\/summary>/);
  assert.match(rendered.html, /<details class="answer" data-q="q_[0-9a-f]{8}">\s*<summary>Second auto hashed question<\/summary>/);
  assert.match(rendered.html, /<figure class="learn-figure" data-size="m"><\/figure>/);
  assert.ok(!rendered.html.includes('{#q-explicit}'));
  assert.equal(capturedImageOpts?.opts?.size, 'm');
  assert.ok(!rendered.searchText.includes('\\log') && !rendered.searchText.includes('\\lceil'));
  assert.ok(rendered.searchText.includes(' · '), 'Headings and text chunks should be separated cleanly');

  // G11: sanitizeSvg reports viewBoxWidth and viewBoxHeight
  const svgOut = sanitizeSvg('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 240 120"><text x="10" y="20">Node</text></svg>', {
    idPrefix: 'vbtest',
    titleText: 'Small'
  });
  assert.equal(svgOut.viewBoxWidth, 240);
  assert.equal(svgOut.viewBoxHeight, 120);
});

test('Learn Render: inline formatting in callout titles, emphasis across code, and pipes inside cells', () => {
  const render = (md) => renderLearnMarkdown(md, { file: 't.md', resolveInternalLink: () => ({ id: 'X-01', label: 'X', level: 1 }) }).html;
  assert.match(render('> [!watch] Using `int` for **sums**\n> Body.'), /<div class="callout-label"><span>Using <code>int<\/code> for <strong>sums<\/strong><\/span><\/div>/);
  assert.match(render('**At most `k` items.** Next.'), /<strong>At most <code>k<\/code> items\.<\/strong> Next/);
  assert.match(render('**Skeleton of A*.** Push.'), /<strong>Skeleton of A\*\.<\/strong> Push/);
  assert.match(render('Run A* and `a**b` now.'), /Run A\* and <code>a\*\*b<\/code> now/);
  assert.match(render('Key `` ` `` here.'), /Key <code>`<\/code> here/);
  const table = render('| a | b |\n|---|---|\n| `x | y` | [[X-01|two words]] |');
  assert.equal((table.match(/<td/g) || []).length, 2);
  assert.match(table, /<code>x \| y<\/code>/);
});
