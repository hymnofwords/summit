// Review lab is judged by a person; this only checks the arithmetic fact used in the solution.
import assert from 'node:assert/strict';
assert.ok(Math.abs(52.0 / 5.2 - 10) < 1e-9);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsC04 } from 'node:fs';
const _ansC04 = JSON.parse(_rfsC04(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.equal(_ansC04['QT-C04.X1'].fields.proves.value, 'No — quoting strategies cancel constantly');
assert.equal(_ansC04['QT-C04.X2'].fields.check.value, 'Check halt notices, heartbeats, sequence gaps, and a second feed');
assert.equal(_ansC04['QT-C04.X3'].fields.sell.value, 'No — do not trade or pass the information on');
assert.equal(_ansC04['QT-C04.X4'].fields.report.value, 'Report each rule period separately with its own matching-rule version');
