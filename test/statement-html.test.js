import test from 'node:test';
import assert from 'node:assert/strict';
import { formatStatementHtml, formatStatementText, statementLimits } from '../src/core/statement-html.js';
import { compileAndRun } from '../src/core/runner.js';

const visible = (html) => html.replace(/<annotation[\s\S]*?<\/annotation>/g, '').replace(/<[^>]+>/g, '');

test('formulas become MathML in every archive notation', () => {
  for (const source of ['$$$1 \\le n \\le 10^5$$$', '$1 \\leq n \\leq 10^5$', '\\( 1 \\leq n \\leq 10^5 \\)', '<span class="math math-inline">1 \\le n \\le 10^5</span>']) {
    const html = formatStatementHtml(`<p>Given ${source}.</p>`);
    assert.match(html, /<math/, source);
    assert.match(html, /<msup><mn>10<\/mn><mn>5<\/mn><\/msup>/, source);
    assert.doesNotMatch(visible(html), /\\|\$/, source);
  }
});

test('lost powers of ten are restored only next to a limit, and the reader is told', () => {
  const html = formatStatementHtml('<p>n and m (1 ≤ n ≤ 2·105, 1 ≤ m &lt; 1018), print it modulo 109 + 7. Error at most 10 - 6. Room 105 has 107 seats.</p>');
  assert.match(html, /2·10<sup>5<\/sup>, 1 ≤ m &lt; 10<sup>18<\/sup>/);
  assert.match(html, /modulo 10<sup>9<\/sup> \+ 7/);
  assert.match(html, /Room 105 has 107 seats/);
  assert.match(html, /lost its raised digits/);
  const whole = formatStatementHtml('<p>1 ≤ n ≤ 1053 and k ≤ 100 and $x \\le 10^5$, y ≤ 105</p>');
  assert.doesNotMatch(whole, /lost its raised digits/);
  assert.match(whole, /y ≤ 105/);
});

test('formulas over several lines render, and neighbours stay two formulas', () => {
  for (const source of ['Then\n$$\\begin{align}\na &= 1\\\\\nb &= 2\n\\end{align}$$\nEnd', 'Let $A=\\begin{pmatrix}1 & 0\\\\\n0 & 1\\end{pmatrix}$ be', '$$\nf(n) = \\sum_{\\substack{k=1 \\\\ k \\le n}} \\phantom{1}k\n$$']) {
    const html = formatStatementText(source);
    assert.equal(html.match(/<math/g)?.length, 1, source);
    assert.doesNotMatch(visible(html), /\\|\$/, source);
  }
  assert.equal(formatStatementText('$a$$b$ and $c$').match(/<math/g).length, 3);
});

test('Project Euler pictures and data files use the copies stored with the app', () => {
  const html = formatStatementText('[Image: grid — https://projecteuler.net/resources/images/0015.png?1678992052]\nUsing names.txt (https://projecteuler.net/resources/documents/0022_names.txt)');
  assert.match(html, /<img src="\/project-euler\/0015\.png" alt="grid">/);
  assert.match(html, /<a href="\/project-euler\/0022_names\.txt"/);
});

test('sample boxes and code stay exactly as archived', () => {
  const pre = '<pre>1 ≤ 105\n$5$ a_i 10^5 \\le</pre>';
  assert.ok(formatStatementHtml(`<p>x ≤ 105</p>${pre}`).includes(pre));
  const text = formatStatementText('-----Input-----\nOne $n$.\n\n-----Sample Input 1-----\n3\n  $4 a_b\n-----Sample Output 1-----\n7\n');
  assert.ok(text.includes('<h4>Sample Input 1</h4>\n<pre>3\n  $4 a_b</pre>'));
  assert.ok(text.includes('<h4>Sample Output 1</h4>\n<pre>7</pre>'));
});

test('prices, unknown commands and HTML are safe', () => {
  assert.match(formatStatementText('It costs $5 now and $7 later.'), /\$5 now and \$7 later/);
  assert.match(formatStatementHtml('<p>$\\madeup{x}$</p>'), /<code class="math-chip">\\madeup\{x\}<\/code>/);
  const html = formatStatementText('<img src=x onerror=alert(1)> $<script>alert(1)</script>$ $\\text{<b>}$');
  assert.doesNotMatch(html, /<(?:img|script|b)\b/);
});

test('a formula the archive wrote twice is shown once', () => {
  assert.equal(visible(formatStatementText('1≤N≤105$1 \\leq N \\leq 10^5$')), '1≤N≤105');
});

test('compiler and crash messages name the file, not the temporary folder', () => {
  const bad = compileAndRun({ lang: 'cpp', code: 'int main(){ return y; }' });
  assert.match(bad.compilerOutput, /^solution\.cpp: /);
  assert.doesNotMatch(bad.compilerOutput, /summit-ide-/);
});

test('limits show the unit the archive meant', () => {
  assert.deepEqual(statementLimits({ time_limit: '2000 s', memory_limit: '256.0 MB' }), [['Time limit', '2 s'], ['Memory limit', '256 MB']]);
  assert.deepEqual(statementLimits({ time_limit: '10 s', memory_limit: '50000 bytes' }), [['Time limit', '10 s'], ['Source limit', '50000 bytes']]);
  assert.deepEqual(statementLimits({}), []);
});
