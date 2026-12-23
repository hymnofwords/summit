/**
 * Deterministic mathematical trace engines & row-by-row verifiers
 * for B08 (exact 4-row regression fixture from §16) and A01–A04.
 * Fixes R01-10: validates edited inputs AND every intermediate step!
 */

export function computeB08Trace(periodsInput, targetInput) {
  if (!Array.isArray(periodsInput) || periodsInput.length === 0) {
    throw new Error('Periods must be a non-empty array of positive integers.');
  }
  const periods = periodsInput.map((v) => {
    const n = BigInt(v);
    if (n <= 0n) throw new Error(`Machine period must be positive, got ${v}.`);
    return n;
  });
  const target = BigInt(targetInput);
  if (target < 0n) {
    throw new Error(`Target must be nonnegative, got ${targetInput}.`);
  }
  if (target === 0n) {
    return {
      periods: periods.map(String),
      target: '0',
      answer: '0',
      initialBounds: '[0,0]',
      rows: [],
      note: 'Zero target returns 0 immediately without binary search.'
    };
  }

  let fastest = periods[0];
  for (const p of periods) {
    if (p < fastest) fastest = p;
  }

  let lo = 0n;
  let hi = fastest * target;
  const rows = [];
  let step = 0;

  while (hi - lo > 1n) {
    step += 1;
    const loBefore = lo;
    const hiBefore = hi;
    const mid = lo + (hi - lo) / 2n;
    const counts = periods.map((p) => mid / p);
    const total = counts.reduce((acc, c) => acc + c, 0n);
    const feasible = total >= target;

    if (feasible) hi = mid;
    else lo = mid;

    rows.push({
      step,
      boundsBefore: `(${loBefore},${hiBefore}]`,
      loBefore: String(loBefore),
      hiBefore: String(hiBefore),
      probe: String(mid),
      counts: counts.map(String),
      countsText: counts.map(String).join(' + '),
      total: String(total),
      feasible,
      decision: feasible ? 'Feasible' : `Below ${target}`,
      boundsAfter: `(${lo},${hi}]`,
      loAfter: String(lo),
      hiAfter: String(hi)
    });
  }

  return {
    periods: periods.map(String),
    target: String(target),
    answer: String(hi),
    initialBounds: `(0,${fastest * target}]`,
    rows
  };
}

export function computeDelayedB08Trace(machines, targetInput) {
  if (!Array.isArray(machines) || machines.length === 0) {
    throw new Error('Machines must be a non-empty array of { delay, period }.');
  }
  const normalized = machines.map(({ delay = 0, period }) => {
    const d = BigInt(delay);
    const p = BigInt(period);
    if (d < 0n || p <= 0n) throw new Error('Delay must be >= 0 and period must be > 0.');
    return { d, p };
  });
  const target = BigInt(targetInput);
  if (target < 0n) throw new Error('Target must be >= 0.');
  if (target === 0n) return { answer: '0', rows: [] };

  let hi = normalized[0].d + normalized[0].p * target;
  for (const m of normalized) {
    const candidate = m.d + m.p * target;
    if (candidate < hi) hi = candidate;
  }
  let lo = 0n;
  const rows = [];
  let step = 0;

  while (hi - lo > 1n) {
    step += 1;
    const loBefore = lo;
    const hiBefore = hi;
    const mid = lo + (hi - lo) / 2n;
    const counts = normalized.map(({ d, p }) => (mid > d ? (mid - d) / p : 0n));
    const total = counts.reduce((acc, c) => acc + c, 0n);
    const feasible = total >= target;
    if (feasible) hi = mid;
    else lo = mid;
    rows.push({
      step,
      boundsBefore: `(${loBefore},${hiBefore}]`,
      probe: String(mid),
      counts: counts.map(String),
      countsText: counts.map(String).join(' + '),
      total: String(total),
      feasible,
      decision: feasible ? 'Feasible' : `Below ${target}`,
      boundsAfter: `(${lo},${hi}]`
    });
  }

  return { answer: String(hi), rows };
}

export function computeA01Trace(valuesInput = [3, -2, 9]) {
  if (!Array.isArray(valuesInput)) throw new Error('Values must be an array of integers.');
  const values = valuesInput.map((v) => BigInt(v));
  let acc = 0n;
  const rows = [
    { step: 0, cursor: -1, readValue: '—', accumulatorBefore: '0', accumulatorAfter: '0', invariant: '0 values read; sum = 0' }
  ];
  values.forEach((v, idx) => {
    const before = acc;
    acc += v;
    rows.push({
      step: idx + 1,
      cursor: idx,
      readValue: String(v),
      accumulatorBefore: String(before),
      accumulatorAfter: String(acc),
      invariant: `First ${idx + 1} values sum to ${acc}`
    });
  });
  return { values: values.map(String), answer: String(acc), rows };
}

export function computeA02Trace(nInput = 3, maxSteps = 500) {
  let n = BigInt(nInput);
  if (n <= 0n) throw new Error('Start value n must be a positive integer.');
  const rows = [];
  let step = 0;
  while (n !== 1n && step < maxSteps) {
    step += 1;
    const isEven = n % 2n === 0n;
    const next = isEven ? n / 2n : 3n * n + 1n;
    rows.push({
      step,
      current: String(n),
      branch: isEven ? 'Even -> n / 2' : 'Odd -> 3n + 1',
      next: String(next),
      emitted: String(n),
      exceedsInt32: next > 2147483647n
    });
    n = next;
  }
  rows.push({
    step: step + 1,
    current: String(n),
    branch: n === 1n ? 'Termination -> emit final 1' : 'Step limit reached',
    next: '—',
    emitted: String(n),
    exceedsInt32: n > 2147483647n
  });
  return { start: String(nInput), length: rows.length, rows };
}

export function computeA03Trace(valuesInput = [8, 3, 7, 10]) {
  if (!Array.isArray(valuesInput)) throw new Error('Values must be an array of integers.');
  const values = valuesInput.map((v) => BigInt(v));
  if (values.length === 0) return { values: [], totalCost: '0', rows: [] };
  let runningMax = values[0];
  let totalCost = 0n;
  const rows = [{
    step: 1,
    index: 0,
    original: String(values[0]),
    runningMaxBefore: String(values[0]),
    adjusted: String(values[0]),
    delta: '0',
    totalCost: '0',
    note: 'First element anchors the prefix maximum'
  }];
  for (let i = 1; i < values.length; i++) {
    const beforeMax = runningMax;
    let delta = 0n;
    let adjusted = values[i];
    if (values[i] < runningMax) {
      delta = runningMax - values[i];
      adjusted = runningMax;
      totalCost += delta;
    } else {
      runningMax = values[i];
    }
    rows.push({
      step: i + 1,
      index: i,
      original: String(values[i]),
      runningMaxBefore: String(beforeMax),
      adjusted: String(adjusted),
      delta: String(delta),
      totalCost: String(totalCost),
      note: delta > 0n ? `Raise ${values[i]} to ${runningMax} (+${delta})` : `New prefix max ${runningMax} (+0)`
    });
  }
  return { values: values.map(String), totalCost: String(totalCost), rows };
}

export function computeA04Trace(sizesInput = [10, 20, 40, 100, 1000, 10000, 100000]) {
  if (!Array.isArray(sizesInput) || sizesInput.length === 0) {
    throw new Error('Sizes must be a non-empty array of positive integers.');
  }
  const rows = sizesInput.map((rawN, idx) => {
    const n = Math.max(1, Math.floor(Number(rawN)));
    const linear = n;
    const nlogn = Math.round(n * Math.log2(Math.max(2, n)));
    const quadratic = (BigInt(n) * BigInt(n - 1)) / 2n;
    return {
      step: idx + 1,
      n,
      linearOps: String(linear),
      nlognOps: String(nlogn),
      quadraticOps: String(quadratic),
      fitsOneSecondQuadratic: quadratic <= 100000000n,
      verdictHint: quadratic <= 100000000n ? 'Passes ~1s rough heuristic' : 'Likely TLE for O(n^2)'
    };
  });
  return { sizes: sizesInput.map((x) => Math.max(1, Math.floor(Number(x)))), rows };
}

export function verifyB08TraceSubmission(submittedRows, periods = [3, 5], target = 4) {
  return verifyTraceSubmission('B08', { periods, target }, submittedRows);
}

/**
 * Independent row-by-row mathematical verification for ALL 5 authored modules (R01-10).
 * Accepts valid edited inputs, checks every intermediate step, and reports the first mismatching step.
 */
export function verifyTraceSubmission(moduleId, inputs = {}, submittedRows = null) {
  let expected;
  let fields;
  let answer;

  if (moduleId === 'B08') {
    const periods = inputs.periods || [3, 5];
    const target = inputs.target ?? 4;
    expected = computeB08Trace(periods, target);
    fields = ['step', 'boundsBefore', 'probe', 'countsText', 'decision', 'boundsAfter'];
    answer = expected.answer;
  } else if (moduleId === 'A01') {
    const values = Array.isArray(inputs.values) ? inputs.values : [3, -2, 9];
    expected = computeA01Trace(values);
    fields = ['step', 'readValue', 'accumulatorBefore', 'accumulatorAfter'];
    answer = expected.answer;
  } else if (moduleId === 'A02') {
    const n = inputs.n ?? 3;
    expected = computeA02Trace(n);
    fields = ['step', 'current', 'branch', 'next', 'emitted'];
    answer = `${expected.length} terms (ends at ${expected.rows[expected.rows.length - 1]?.emitted})`;
  } else if (moduleId === 'A03') {
    const values = Array.isArray(inputs.values) ? inputs.values : [8, 3, 7, 10];
    expected = computeA03Trace(values);
    fields = ['step', 'original', 'runningMaxBefore', 'adjusted', 'delta', 'totalCost'];
    answer = expected.totalCost;
  } else if (moduleId === 'A04') {
    const sizes = Array.isArray(inputs.sizes) ? inputs.sizes : [10, 20, 40, 100, 1000, 10000, 100000];
    expected = computeA04Trace(sizes);
    fields = ['step', 'n', 'linearOps', 'quadraticOps'];
    answer = expected.rows[expected.rows.length - 1]?.quadraticOps || '0';
  } else {
    return { valid: false, firstMismatchStep: null, reason: `No trace verifier defined for ${moduleId}.` };
  }

  if (!Array.isArray(submittedRows)) {
    return { valid: false, firstMismatchStep: 0, reason: 'Submitted trace rows must be an array.' };
  }
  if (submittedRows.length !== expected.rows.length) {
    return {
      valid: false,
      firstMismatchStep: Math.min(submittedRows.length, expected.rows.length) + 1,
      reason: `Expected ${expected.rows.length} trace step(s) for the provided input, received ${submittedRows.length}.`
    };
  }

  for (let i = 0; i < expected.rows.length; i++) {
    const exp = expected.rows[i];
    const got = submittedRows[i];
    if (!got || typeof got !== 'object') {
      return { valid: false, firstMismatchStep: i + 1, reason: `Step ${i + 1} is malformed.` };
    }
    for (const f of fields) {
      if (String(got[f]) !== String(exp[f])) {
        return {
          valid: false,
          firstMismatchStep: exp.step ?? i + 1,
          reason: `First mismatch at step ${exp.step ?? i + 1} (field "${f}"): expected "${exp[f]}", got "${got[f]}".`
        };
      }
    }
  }

  return {
    valid: true,
    firstMismatchStep: null,
    answer,
    rowCount: expected.rows.length
  };
}
