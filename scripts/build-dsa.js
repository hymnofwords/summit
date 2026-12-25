#!/usr/bin/env node
/**
 * DSA Map: learn/dsa/*.md -> data/dsa.json (topics, primers, problem statements, lessons).
 * `--check` also compiles the C++ of every lesson and runs it on the examples.
 *
 * Topic file:
 *   # Title            then  icon:, tier:, order:, needs:, line:  and the primer after ---
 *   === slug | level | core | Section
 *   statement, then @sig / @any / @ex input => output :: why / @lim (list) / @lesson (Markdown)
 */
import { execFile } from 'node:child_process';
import { mkdirSync, mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { highlightCpp } from './lib/highlight-cpp.js';
import { renderLearnMarkdown } from './lib/learn-markdown.js';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const SRC = path.join(ROOT, 'learn', 'dsa');
const problemSet = JSON.parse(readFileSync(path.join(ROOT, 'data', 'problem-set.json'), 'utf8')).problems;
const titles = new Map(problemSet.map((p) => [p.id.split(':')[1], p.title]));

/** Splits `a = [1,2], k = 3` into [['a', [1,2]], ['k', 3]]. */
export function parseInput(text) {
  const parts = [...text.matchAll(/(?:^|,\s*)([A-Za-z_]\w*)\s*=\s*/g)].filter((m) => {
    const before = text.slice(0, m.index).replace(/"(?:[^"\\]|\\.)*"/g, '');
    return (before.match(/[[{]/g) || []).length === (before.match(/[\]}]/g) || []).length && (text.slice(0, m.index).match(/(?<!\\)"/g) || []).length % 2 === 0;
  });
  return parts.map((m, i) => [m[1], JSON.parse(text.slice(m.index + m[0].length, parts[i + 1]?.index ?? text.length).trim())]);
}

function parseTopic(file) {
  const raw = readFileSync(path.join(SRC, file), 'utf8').replace(/\r\n/g, '\n');
  const [head, ...blocks] = raw.split(/^=== /m);
  const [meta, ...primer] = head.split(/^---$/m);
  const field = (name) => meta.match(new RegExp(`^${name}:\\s*(.*)$`, 'm'))?.[1].trim() || '';
  return {
    slug: file.replace(/\.md$/, ''),
    title: meta.match(/^# (.+)$/m)[1].trim(),
    icon: field('icon'), tier: Number(field('tier')), order: Number(field('order')),
    needs: field('needs').split(',').map((s) => s.trim()).filter(Boolean),
    line: field('line'),
    primer: primer.join('---').trim(),
    problems: blocks.map((block) => {
      const nl = block.indexOf('\n');
      const [slug, level, core, section = ''] = block.slice(0, nl).split('|').map((s) => s.trim());
      const [front, lesson = ''] = block.slice(nl + 1).split(/^@lesson$/m);
      const [body, limits = ''] = front.split(/^@lim$/m);
      const sig = body.match(/^@sig (.+(?:\n(?!@|\n).+)*)/m)?.[1] || '';
      const examples = [...body.matchAll(/^@ex (.+?) => (.+?)(?: :: (.+))?$/gm)].map((m) => ({ input: m[1], output: m[2], why: m[3] || '' }));
      const text = body.replace(/^@sig .+(?:\n(?!@|\n).+)*/m, '').replace(/^@(?:ex|any).*$/gm, '').trim();
      return { slug, level, core: core === 'core', section, sig, examples, any: /^@any$/m.test(body), text, limits: limits.trim(), lesson: lesson.trim() };
    })
  };
}

function statementText(p) {
  return [
    p.text,
    `## ${/^class /.test(p.sig) ? 'Class' : 'Function'}\n\n\`\`\`cpp\n${/^class /.test(p.sig) ? p.sig : `${p.sig};`}\n\`\`\``,
    ...p.examples.map((e, i) => `## Example ${i + 1}\n\nInput: ${e.input}\nOutput: ${e.output}${e.why ? `\nWhy: ${e.why}` : ''}`),
    `## Limits\n\n${p.limits}`
  ].join('\n\n');
}

function render(markdown, file) {
  const linked = markdown.replace(/\[\[([a-z0-9-]+)\]\]/g, (_, slug) => {
    if (!titles.has(slug)) throw new Error(`${file}: unknown problem [[${slug}]]`);
    return `DSALINK${slug.replaceAll('-', 'QZ')}DSAEND`;
  });
  return linked.split(/^(```cpp\n[\s\S]*?^```)$/m).map((part) => {
    if (part.startsWith('```cpp')) return `<pre class="dsa-code"><code>${highlightCpp(part.slice(7, -4))}</code></pre>`;
    return part.trim() ? renderLearnMarkdown(part, { file, allowH2: true }).html : '';
  }).join('\n').replace(/DSALINK([a-zA-Z0-9]+?)DSAEND/g, (_, s) => {
    const slug = s.replaceAll('QZ', '-');
    return `<a href="#" data-dsa-problem="${slug}">${titles.get(slug)}</a>`;
  });
}

// ---------- check: compile the lesson code and run the examples ----------

const PRELUDE = `#include <bits/stdc++.h>
using namespace std;
struct TreeNode { int val; TreeNode *left = nullptr, *right = nullptr; TreeNode(int v = 0) : val(v) {} };
struct ListNode { int val; ListNode* next = nullptr; ListNode(int v = 0) : val(v) {} };
const int NIL = INT_MIN;
TreeNode* mkTree(vector<int> v) { if (v.empty()) return nullptr; auto r = new TreeNode(v[0]); queue<TreeNode*> q; q.push(r); size_t i = 1;
  while (i < v.size()) { auto n = q.front(); q.pop(); if (v[i] != NIL) q.push(n->left = new TreeNode(v[i])); if (++i < v.size() && v[i] != NIL) q.push(n->right = new TreeNode(v[i])); ++i; } return r; }
ListNode* mkList(vector<int> v) { ListNode d, *t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
void out(bool x) { cout << (x ? "true" : "false"); } void out(int x) { cout << x; } void out(long long x) { cout << x; } void out(unsigned x) { cout << x; } void out(size_t x) { cout << x; }
void out(double x) { cout << setprecision(12) << x; } void out(const string& s) { cout << quoted(s); } void out(char c) { cout << '"' << c << '"'; }
template <class T> void out(const vector<T>& v) { cout << '['; for (size_t i = 0; i < v.size(); i++) { if (i) cout << ','; out(T(v[i])); } cout << ']'; }
void out(TreeNode* r) { vector<string> v; queue<TreeNode*> q; q.push(r); while (!q.empty()) { auto n = q.front(); q.pop(); v.push_back(n ? to_string(n->val) : "null"); if (n) { q.push(n->left); q.push(n->right); } }
  while (!v.empty() && v.back() == "null") v.pop_back(); cout << '['; for (size_t i = 0; i < v.size(); i++) cout << (i ? "," : "") << v[i]; cout << ']'; }
void out(ListNode* n) { cout << '['; for (bool f = true; n; n = n->next, f = false) cout << (f ? "" : ",") << n->val; cout << ']'; }
`;

const bare = (type) => type.replace(/\bconst\b|&/g, '').trim();
function literal(type, v) {
  const t = bare(type);
  if (t === 'TreeNode*') return `mkTree({${v.map((x) => (x === null ? 'NIL' : x)).join(',')}})`;
  if (t === 'ListNode*') return `mkList({${v.join(',')}})`;
  const inner = t.match(/^vector<(.+)>$/)?.[1];
  if (inner) return `${t}{${v.map((x) => literal(inner, x)).join(',')}}`;
  if (t === 'string') return `string(${JSON.stringify(v)}, ${JSON.stringify(v)} + ${Buffer.byteLength(v)})`;
  if (t === 'char') return `'${v === "'" || v === '\\' ? `\\${v}` : v}'`;
  if (t === 'long long') return `${v}LL`;
  return String(v);
}
function params(list) {
  const items = []; let depth = 0; let cur = '';
  for (const c of `${list},`) {
    if (c === '<') depth++;
    if (c === '>') depth--;
    if (c === ',' && !depth) { if (cur.trim()) items.push(cur.trim()); cur = ''; } else cur += c;
  }
  return items.map((x) => { const m = x.match(/^(.*?)(\w+)$/s); return { type: m[1].trim(), name: m[2] }; });
}
function callCode(p, input) {
  if (/^class /.test(p.sig)) {
    const name = p.sig.match(/^class (\w+)/)[1];
    const [ops, args] = input.map((x) => x[1]);
    const lines = ops.map((op, i) => {
      const decl = p.sig.match(new RegExp(`^\\s*(.*?)\\b${op}\\((.*)\\);`, 'm'));
      if (!decl) throw new Error(`${p.slug}: no method ${op}`);
      const values = params(decl[2]).map((q, j) => literal(q.type, args[i][j])).join(', ');
      if (op === name) return `auto obj = new ${name}(${values}); cout << "[null";`;
      return decl[1].trim() === 'void' ? `obj->${op}(${values}); cout << ",null";` : `cout << ','; out(obj->${op}(${values}));`;
    });
    return `${lines.join('\n')} cout << ']';`;
  }
  const [, type, name, list] = p.sig.match(/^(.+?)(\w+)\((.*)\)$/s);
  const ps = params(list);
  if (ps.length !== input.length) throw new Error(`${p.slug}: ${ps.length} parameters, ${input.length} values`);
  const locals = ps.map((q, i) => `${bare(q.type)} v${i} = ${literal(q.type, input[i][1])};`).join(' ');
  const call = `${name}(${ps.map((_, i) => `v${i}`).join(', ')})`;
  return type.trim() === 'void' ? `${locals} ${call}; out(v0);` : `${locals} out(${call});`;
}
const canon = (v, any) => (any && Array.isArray(v) ? v.map((x) => canon(x, true)).sort((a, b) => (JSON.stringify(a) < JSON.stringify(b) ? -1 : 1)) : v);
function same(a, b) {
  if (typeof a === 'number' && typeof b === 'number') return Math.abs(a - b) <= 1e-5 * Math.max(1, Math.abs(b));
  if (Array.isArray(a) && Array.isArray(b)) return a.length === b.length && a.every((x, i) => same(x, b[i]));
  return a === b;
}

/** `extra` maps a slug to more [input, output] pairs. */
export async function checkTopic(topic, extra = {}) {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'dsa-'));
  const tests = [];
  let code = PRELUDE;
  const problems = [];
  topic.problems.forEach((p, i) => {
    const cpp = [...p.lesson.matchAll(/^```cpp\n([\s\S]*?)^```$/gm)].map((m) => m[1]);
    if (!cpp.length) { problems.push(`${p.slug}: no code`); return; }
    code += `namespace p${i} {\n${cpp[0]}\n`;
    for (const [input, output, mine] of [...p.examples.map((e) => [e.input, e.output, true]), ...(extra[p.slug] || [])]) {
      try {
        const body = callCode(p, parseInput(input));
        code += `void t${tests.length}() { ${body} }\n`;
        tests.push({ p, i, input, want: JSON.parse(output), mine });
      } catch (e) { problems.push(`${p.slug}: ${mine ? 'MY EXAMPLE ' : 'site example not run '}${input.slice(0, 80)} (${e.message.slice(0, 80)})`); }
    }
    code += '}\n';
  });
  code += `int main() {\n${tests.map((t, k) => `p${t.i}::t${k}(); cout << endl;`).join('\n')}\n}\n`;
  writeFileSync(path.join(dir, 'a.cpp'), code);
  const env = { ...process.env, PATH: `C:\\msys64\\ucrt64\\bin;${process.env.PATH}` };
  const run = (cmd, args, timeout) => new Promise((resolve) => execFile(cmd, args, { cwd: dir, env, timeout, maxBuffer: 1 << 24 }, (err, stdout, stderr) => resolve({ err, stdout, stderr })));
  const built = await run('g++', ['-std=c++20', '-O1', '-w', 'a.cpp', '-o', 'a.exe'], 90000);
  if (built.err) problems.push(`${topic.slug}: does not compile\n${built.stderr.split('\n').filter((l) => /error/.test(l)).slice(0, 8).join('\n')}`);
  else {
    const ran = await run(path.join(dir, 'a.exe'), [], 20000);
    const lines = ran.stdout.split(/\r?\n/);
    tests.forEach((t, k) => {
      let got; try { got = JSON.parse(lines[k]); } catch { got = `no answer: ${lines[k]}`; }
      if (!same(canon(got, t.p.any), canon(t.want, t.p.any))) problems.push(`${t.p.slug}: ${t.mine ? 'my' : 'site'} example ${t.input.slice(0, 120)} gives ${JSON.stringify(got)}, expected ${JSON.stringify(t.want)}`);
    });
  }
  rmSync(dir, { recursive: true, force: true });
  return { tests: tests.length, problems };
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const topics = readdirSync(SRC).filter((f) => f.endsWith('.md')).map(parseTopic).sort((a, b) => a.tier - b.tier || a.order - b.order);
  const only = process.argv.slice(2).filter((a) => !a.startsWith('--'));
  if (process.argv.includes('--check')) {
    const extraFile = process.env.DSA_EXTRA_EXAMPLES;
    const extra = extraFile ? JSON.parse(readFileSync(extraFile, 'utf8')) : {};
    const chosen = topics.filter((t) => !only.length || only.includes(t.slug));
    let bad = 0;
    for (let i = 0; i < chosen.length; i += 4) {
      const done = await Promise.all(chosen.slice(i, i + 4).map(async (t) => [t, await checkTopic(t, extra)]));
      for (const [t, r] of done) { bad += r.problems.length; console.log(`${t.slug}: ${r.tests} examples run${r.problems.length ? `\n  ${r.problems.join('\n  ')}` : ''}`); }
    }
    process.exitCode = bad ? 1 : 0;
  }
  const out = topics.map((t) => ({
    ...t,
    primer: t.primer.split(/^@figure$/m).map((part) => render(part, t.slug)).join('<div class="dsa-figure"></div>'),
    problems: t.problems.map((p) => {
      if (!titles.has(p.slug)) throw new Error(`${t.slug}: ${p.slug} is not in the Problem set`);
      return { slug: p.slug, title: titles.get(p.slug), level: p.level, core: p.core, section: p.section, statement: statementText(p), lesson: render(p.lesson, `${t.slug}/${p.slug}`) };
    })
  }));
  mkdirSync(path.join(ROOT, 'data'), { recursive: true });
  writeFileSync(path.join(ROOT, 'data', 'dsa.json'), `${JSON.stringify(out, null, 1)}\n`);
  console.log(`data/dsa.json: ${out.length} topics, ${out.reduce((n, t) => n + t.problems.length, 0)} problems`);
}
