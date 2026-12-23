import test from 'node:test';
import assert from 'node:assert/strict';
import { compileAndRun, detectToolchains, runBatchTests, runStressTest, TEMPLATES } from '../src/core/runner.js';

const programs = {
  c: '#include <stdio.h>\nint main(void){int a,b; if(scanf("%d%d",&a,&b)==2) printf("%d\\n",a+b); return 0;}',
  java: `import java.util.Scanner;
// public class NotTheEntryPoint {}
public class Solution {
  public static void main(String[] args) {
    Scanner in = new Scanner(System.in);
    System.out.println(in.nextInt() + in.nextInt());
  }
}`,
  javascript: `const [x,y] = require('node:fs').readFileSync(0,'utf8').trim().split(/\\s+/).map(Number);
console.log(x + y);`,
  python: 'print(sum(map(int,input().split())))',
  cpp: '#include <iostream>\nint main(){int x,y;std::cin>>x>>y;std::cout<<x+y;}'
};

const tools = detectToolchains();
for (const [lang, code] of Object.entries(programs)) {
  test(`IDE language ${lang} runs a template, checks output, and reports syntax errors`, {
    skip: tools[lang]?.available ? false : `Missing ${lang} toolchain`
  }, () => {
    const starter = compileAndRun({ lang, code: TEMPLATES[lang] });
    assert.equal(starter.status, 'OK', starter.compilerOutput || starter.stderr);
    const cases = runBatchTests({ lang, code, mode: 'debug', tests: [
      { input: '19 23\n', expected: '42' }, { input: '-1 1', expected: '1' }
    ] });
    assert.deepEqual(cases.results.map(r => r.status), ['AC', 'WA'], cases.compilerOutput);
    assert.equal(cases.results[1].got.trim(), '0');
    const invalid = compileAndRun({ lang, code: 'int main( {' });
    assert.equal(invalid.status, 'CE');
    assert.ok(invalid.compilerOutput);
  });
}

test('IDE rejects unsupported languages without falling through to a compiler', () => {
  assert.deepEqual(Object.keys(tools).sort(), Object.keys(programs).sort());
  assert.deepEqual(Object.keys(TEMPLATES).sort(), Object.keys(programs).sort());
  for (const lang of ['unknown', '__proto__', 'constructor', ['java']]) {
    assert.throws(() => compileAndRun({ lang, code: 'x' }), /Unsupported language/);
  }
});

test('Java stress entries with the same class name use independent classpaths', {
  skip: tools.java.available ? false : 'Missing JDK'
}, () => {
  const program = expr => `public class Main { public static void main(String[] args) { System.out.println(${expr}); } }`;
  const result = runStressTest({ lang: 'java', rounds: 1, seed: 17,
    solCode: program('6'), bruteCode: program('9'), genCode: program('args[0]') });
  assert.equal(result.phase, 'diff');
  assert.equal(result.input.trim(), '17');
  assert.equal(result.expected.trim(), '9');
  assert.equal(result.got.trim(), '6');
});
