import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const near = (a, b, t = 1e-9) => assert.ok(Math.abs(a - b) <= t, `${a} != ${b}`);
const carry = (held, other, years, vol = 0.2) => (20 * ((held - other) / years / held)) / vol;
const trend = 4 * 3, blend = (t, c) => 0.6 * t + 0.4 * c;
const c10 = carry(80, 82, 0.25);
near(c10, -10); near(blend(trend, c10), 3.2);
near(blend(10 + (trend - 10) / 2, c10), 2.6);
near(blend(trend * (2 - 1.5 * 0.9), c10), 0.68);
near((20 * ((79 - 80) / 0.5 / 80)) / 0.2, -2.5);
near(20 * ((-0.5 + 0.3 + 0.4 - 0.6) / 4), -2);
near(0.5 * trend + 0.5 * c10, 1);
near(carry(80, 78, 0.25), 10); near(blend(trend, 10), 11.2);
near(blend(11, 10), 10.6); near(blend(trend * (2 - 1.5 * 0.9), 10), 8.68); near(0.5 * trend + 0.5 * 10, 11);
// lesson numbers
near((100 - 98) / 0.25 / 100 / 0.16, 0.5); near(blend(12, -6), 4.8); near(2 - 1.5 * 0.2, 1.7); near(2 - 1.5 * 0.9, 0.65);

// Part 2: 60-day multi-day time-series check
{
  let s = 42;
  const r = () => (s = (s * 16807) % 2147483647) / 2147483647;
  const gs = () => Math.sqrt(-2 * Math.log(r())) * Math.cos(2 * Math.PI * r());
  const spot = [100], held = [101], next = [102];
  for (let t = 1; t < 60; t++) {
    const vol = t < 30 ? 0.8 : 1.6, basis = t < 30 ? 1.0 : -1.2;
    const sp = spot[t - 1] + (t < 30 ? 0.15 : -0.15) + vol * gs();
    spot.push(sp); held.push(sp + basis); next.push(sp + 2 * basis);
  }
  const st = Object.fromEntries(['10', '11', '14', '16'].map((k) => [k, { pos: 0, gross: 0, turn: 0 }]));
  for (let t = 12; t < 60; t++) {
    const ch = []; for (let i = t - 10; i < t; i++) ch.push(held[i] - held[i - 1]);
    const dv = Math.max(0.2, Math.sqrt(ch.reduce((a, b) => a + b * b, 0) / ch.length));
    const annVol = (dv / held[t - 1]) * Math.sqrt(250);
    const ma = (arr, k) => arr.slice(t - k, t).reduce((a, b) => a + b, 0) / k;
    const tr = Math.max(-20, Math.min(20, 4 * (ma(held, 4) - ma(held, 10)) / dv));
    const cr = Math.max(-20, Math.min(20, 20 * ((held[t - 1] - next[t - 1]) / 0.25 / held[t - 1]) / annVol));
    const sr = Math.max(-20, Math.min(20, 4 * (ma(spot, 4) - ma(spot, 10)) / dv));
    const fcs = { '10': cr / 10, '11': (0.6 * tr + 0.4 * cr) / 10, '14': sr / 10, '16': (0.5 * tr + 0.5 * cr) / 10 };
    const ret = held[t] - held[t - 1];
    for (const [k, np] of Object.entries(fcs)) {
      st[k].turn += Math.abs(np - st[k].pos); st[k].gross += np * ret; st[k].pos = np;
    }
  }
  near(st['10'].gross, -10.60, 0.02); near(st['10'].gross - 0.4 * st['10'].turn, -12.10, 0.02);
  near(st['11'].gross, 0.52, 0.02); near(st['11'].gross - 0.4 * st['11'].turn, -0.81, 0.02);
  near(st['14'].gross, 8.29, 0.02); near(st['14'].gross - 0.4 * st['14'].turn, 5.87, 0.02);
  near(st['16'].gross, -1.33, 0.02); near(st['16'].gross - 0.4 * st['16'].turn, -2.58, 0.02);

  // Low-volatility path check: omitting the 0.2 daily-scale floor changes the trend target nearly 5x
  const quiet = [100, 100.05, 100.02, 100.08, 100.04, 100.09, 100.06, 100.10, 100.07, 100.12, 100.09];
  const qCh = []; for (let i = 1; i < quiet.length; i++) qCh.push(quiet[i] - quiet[i - 1]);
  const rawDv = Math.sqrt(qCh.reduce((a, b) => a + b * b, 0) / qCh.length);
  const floorDv = Math.max(0.2, rawDv);
  const qMa4 = quiet.slice(-4).reduce((a, b) => a + b, 0) / 4;
  const qMa10 = quiet.slice(-10).reduce((a, b) => a + b, 0) / 10;
  const trRaw = 4 * (qMa4 - qMa10) / rawDv;
  const trFloor = 4 * (qMa4 - qMa10) / floorDv;
  near(rawDv, 0.0423, 0.001);
  near(trRaw, 2.175, 0.01);
  near(trFloor, 0.460, 0.01);
  assert.ok(trRaw > 4 * trFloor);
}

// Independently recount assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-L04.X1'].fields, x2 = key['QT-L04.X2'].fields, x3 = key['QT-L04.X3'].fields;
near(((100 - 102) / 0.25) / 100 * 100, x1.carry.value, x1.carry.tolerance);
near(-0.08 / 0.25, x1.ctv.value, x1.ctv.tolerance);
near(0.6 * 15 + 0.4 * 2.75, x2.blend.value, x2.blend.tolerance);
near(15 * (2 - 1.5 * 0.8), x3.cond.value, x3.cond.tolerance);

console.log('L04 lab check PASS');
