/**
 * Mastery exams whose marks come from checked evidence, never from self-ratings.
 *
 * Every variant is described by its input data. The answer, the invariant values and the
 * program tests are computed from that data, so a failed attempt can always get fresh input.
 * Marks (2 each): model = computed answer, proof = invariant values, complexity = two choices,
 * implementation = submitted C++ program on generated tests, debugging = a failure case that works.
 */

const INT32_MAX = 2147483647n;
const INT32_MIN = -2147483648n;

export const COMPLEXITY_CHOICES = ['O(1)', 'O(log n)', 'O(n)', 'O(n log n)', 'O(n log U)', 'O(n²)', 'O(U)', 'O(2ⁿ)'];

function rng(seedText) {
  let s = 2166136261;
  for (const ch of seedText) s = Math.imul(s ^ ch.charCodeAt(0), 16777619) >>> 0;
  return (lo, hi) => {
    s = (s + 0x6D2B79F5) >>> 0;
    let t = Math.imul(s ^ (s >>> 15), 1 | s);
    t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
    return lo + Math.floor((((t ^ (t >>> 14)) >>> 0) / 4294967296) * (hi - lo + 1));
  };
}

/** All integers of a short answer, or null when anything else is in the text. */
function integers(text) {
  const parts = String(text ?? '').replace(/[[\](){},;]/g, ' ').trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0 || parts.length > 5000 || parts.some((p) => !/^[+-]?\d{1,19}$/.test(p))) return null;
  return parts.map(BigInt);
}

const sameList = (text, expected) => {
  const got = integers(text);
  return Boolean(got) && got.length === expected.length && got.every((v, i) => v === BigInt(expected[i]));
};
const sum = (values) => values.reduce((a, b) => a + BigInt(b), 0n);
const list = (values) => `[${values.join(', ')}]`;
const fits32 = (v) => v >= INT32_MIN && v <= INT32_MAX;

function collatz(start) {
  const out = [BigInt(start)];
  while (out.at(-1) !== 1n) out.push(out.at(-1) % 2n === 0n ? out.at(-1) / 2n : 3n * out.at(-1) + 1n);
  return out;
}

function raise(values, strict) {
  const out = [];
  for (const v of values.map(BigInt)) {
    const floor = out.length ? out.at(-1) + (strict ? 1n : 0n) : v;
    out.push(v > floor ? v : floor);
  }
  return out;
}
const raiseCost = (values, strict) => sum(raise(values, strict)) - sum(values);

function made(periods, t, delays = []) {
  return periods.reduce((acc, p, i) => {
    const free = t - BigInt(delays[i] ?? 0);
    return free > 0n ? acc + free / BigInt(p) : acc;
  }, 0n);
}
function earliest(periods, demand, delays = []) {
  const goal = BigInt(demand);
  if (goal === 0n) return 0n;
  let lo = 0n;
  let hi = periods.map((p, i) => BigInt(p) * goal + BigInt(delays[i] ?? 0)).reduce((a, b) => (a < b ? a : b));
  while (hi - lo > 1n) {
    const mid = (lo + hi) / 2n;
    if (made(periods, mid, delays) >= goal) hi = mid;
    else lo = mid;
  }
  return hi;
}

const randomList = (r, n, lo, hi) => Array.from({ length: n }, () => r(lo, hi));

const EXAMS = {
  A01: {
    data(key, r) {
      if (key === 'primary') return { a: [-5, 12, -7], big: [1500000000, 1500000000, 1000000000] };
      if (key === 'alternate') return { a: [7, -15, 2], big: [-2000000000, -2000000000] };
      return { a: randomList(r, 4, -20, 20), big: randomList(r, 3, 1500000000, 2000000000) };
    },
    prompt: (d) => `Compute the exact outputs for ${list(d.a)}, [] and ${list(d.big)}, separated by commas.`,
    answer: (d) => [sum(d.a), 0n, sum(d.big)],
    proof: {
      label: 'Invariant values',
      hint: (d) => `For ${list(d.a)}, write the value of total before the first read and after each read, in order.`,
      check: (d, text) => sameList(text, [0n, ...d.a.map((_, i) => sum(d.a.slice(0, i + 1)))])
    },
    debugging: {
      label: 'Failure case',
      hint: () => 'Write a list of values, each inside signed 32-bit range, whose sum a 32-bit int total cannot hold.',
      check: (_, text) => { const v = integers(text); return Boolean(v) && v.every(fits32) && !fits32(sum(v)); }
    },
    complexity: { time: 'O(n)', space: 'O(1)', note: 'Reading and adding n values as they arrive.' },
    program: 'Read n (0 ≤ n ≤ 100000), then n signed 64-bit values. Print their sum.',
    tests(r) {
      const cases = [[3, -2, 9], [], [2000000000, 2000000000], [-2000000000, -2000000000], [-1]];
      for (let i = 0; i < 4; i++) cases.push(randomList(r, r(1, 30), -1000000000, 1000000000));
      cases.push(randomList(r, 100000, 999000000, 1000000000));
      return cases.map((v) => ({ input: `${v.length}\n${v.join(' ')}\n`, expected: String(sum(v)) }));
    }
  },
  A02: {
    data(key, r) {
      if (key === 'primary') return { n: 6, other: 11 };
      if (key === 'alternate') return { n: 7, terms: 5, other: 9 };
      return { n: r(10, 40), terms: 6, other: r(41, 80) };
    },
    prompt: (d) => (d.terms
      ? `For n = ${d.n}, write the first ${d.terms} terms separated by spaces.`
      : `For n = ${d.n}, write the complete output sequence separated by spaces.`),
    answer: (d) => collatz(d.n).slice(0, d.terms ?? Infinity),
    proof: {
      label: 'Invariant values',
      hint: (d) => `Start from n = ${d.other}. After exactly 4 passes of the loop, write how many terms are already printed and which value n holds.`,
      check: (d, text) => sameList(text, [4n, collatz(d.other)[4]])
    },
    debugging: {
      label: 'Failure case',
      hint: () => 'Write a start value up to 1000000, other than 113383, whose sequence leaves signed 32-bit range.',
      check: (_, text) => {
        const v = integers(text);
        return Boolean(v) && v.length === 1 && v[0] >= 1n && v[0] <= 1000000n && v[0] !== 113383n && collatz(v[0]).some((x) => x > INT32_MAX);
      }
    },
    complexity: { time: 'O(n)', space: 'O(1)', note: 'Here n counts the printed terms.' },
    program: 'Read n (1 ≤ n ≤ 1000000). Print every term down to 1, separated by spaces.',
    tests: (r) => [1, 2, 3, 6, 7, 27, 113383, 837799, r(4, 1000), r(1000, 1000000)]
      .map((n) => ({ input: `${n}\n`, expected: collatz(n).join(' ') }))
  },
  A03: {
    data(key, r) {
      if (key === 'primary') return { a: [5, -2, 5, 1], strict: false };
      if (key === 'alternate') return { a: [4, 4, 2, 5], strict: true };
      return { a: [r(5, 9), r(-4, 4), r(3, 9), r(-4, 9), r(0, 9)], strict: r(0, 1) === 1 };
    },
    prompt: (d) => `What is the minimum cost to make ${list(d.a)} ${d.strict ? 'STRICTLY increasing' : 'nondecreasing'}? One unit raises one value by 1.`,
    answer: (d) => [raiseCost(d.a, d.strict)],
    proof: {
      label: 'Invariant values',
      hint: (d) => `Write ${list(d.a)} after the cheapest raises, in order. Each entry is the least value its position can take.`,
      check: (d, text) => sameList(text, raise(d.a, d.strict))
    },
    debugging: {
      label: 'Failure case',
      hint: () => 'Write an array with values from 1 to 1000000000 whose nondecreasing cost does not fit in signed 32 bits.',
      check: (_, text) => {
        const v = integers(text);
        return Boolean(v) && v.every((x) => x >= 1n && x <= 1000000000n) && raiseCost(v, false) > INT32_MAX;
      }
    },
    complexity: { time: 'O(n)', space: 'O(1)', note: 'One pass that keeps the running maximum and the cost.' },
    program: 'Read n (1 ≤ n ≤ 100000), then n values up to 1000000000 in size. Print the minimum cost to make them nondecreasing.',
    tests(r) {
      const cases = [[8, 3, 7, 10], [5], [5, 5, 5], [1000000000, 1, 1, 1], [-3, -7, -7, 2]];
      for (let i = 0; i < 4; i++) cases.push(randomList(r, r(2, 30), -50, 50));
      cases.push([1000000000, ...randomList(r, 99999, 1, 1000)]);
      return cases.map((v) => ({ input: `${v.length}\n${v.join(' ')}\n`, expected: String(raiseCost(v, false)) }));
    }
  },
  A04: {
    data(key, r) {
      if (key === 'primary') return { n: 500, k: 100 };
      if (key === 'alternate') return { n: 200, k: 50 };
      return { n: r(30, 90) * 10, k: r(3, 25) * 10 };
    },
    prompt: (d) => `How many pair comparisons does an all-pairs loop execute on n = ${d.n} distinct elements?`,
    answer: (d) => [BigInt(d.n * (d.n - 1) / 2)],
    proof: {
      label: 'Invariant values',
      hint: (d) => `Same n, outer index i from 0. Write the comparisons made while i = ${d.k}, then the total made before i = ${d.k} starts.`,
      check: (d, text) => sameList(text, [d.n - 1 - d.k, d.k * (2 * d.n - d.k - 1) / 2])
    },
    debugging: {
      label: 'Failure case',
      hint: () => 'Write an n for which n(n−1)/2 fits in signed 32 bits, but the int product n*(n-1) overflows before the division.',
      check: (_, text) => {
        const v = integers(text);
        return Boolean(v) && v.length === 1 && v[0] > 0n && v[0] * (v[0] - 1n) > INT32_MAX && v[0] * (v[0] - 1n) / 2n <= INT32_MAX;
      }
    },
    complexity: { time: 'O(n log n)', space: 'O(n)', note: 'Duplicate check that sorts a copy and compares neighbours.' },
    program: 'Read n (1 ≤ n ≤ 100000), then n values. Print DUPLICATE when some value occurs twice, otherwise DISTINCT.',
    tests(r) {
      const cases = [[4, 2, 2, 9], [7], [1, 2, 3], [5, 1, 5], [-1, 1, 0, -2]];
      for (let i = 0; i < 4; i++) cases.push(randomList(r, r(2, 12), -30, 30));
      const long = Array.from({ length: 100000 }, (_, i) => (i * 7919) % 100003);
      cases.push(long, [...long.slice(0, 99999), long[0]]);
      return cases.map((v) => ({ input: `${v.length}\n${v.join(' ')}\n`, expected: new Set(v).size < v.length ? 'DUPLICATE' : 'DISTINCT' }));
    }
  },
  B08: {
    data(key, r) {
      if (key === 'primary') return { p: [2, 7, 11], goal: 8, delay: [5, 0, 1] };
      if (key === 'alternate') return { p: [3, 4, 10], goal: 11, delay: [4, 1, 0] };
      return { p: [r(2, 4), r(5, 8), r(9, 13)], goal: r(9, 16), delay: [r(3, 8), r(0, 4), r(0, 4)] };
    },
    prompt: (d) => `For machine periods ${list(d.p)} and demand ${d.goal}, what is the earliest feasible completion time?`,
    answer: (d) => [earliest(d.p, d.goal)],
    proof: {
      label: 'Certificate',
      hint: () => 'With T as your answer, write three numbers: items finished by T, items finished by T−1, and a bound hi that is surely feasible (at least T, at most min period × demand).',
      check(d, text) {
        const v = integers(text);
        const t = earliest(d.p, d.goal);
        return Boolean(v) && v.length === 3 && v[0] === made(d.p, t) && v[1] === made(d.p, t - 1n)
          && v[2] >= t && v[2] <= BigInt(Math.min(...d.p)) * BigInt(d.goal);
      }
    },
    delayed: {
      label: 'Delayed start',
      hint: (d) => `Same periods and demand, but the machines start after delays ${list(d.delay)}. Write the earliest completion time.`,
      check: (d, text) => sameList(text, [earliest(d.p, d.goal, d.delay)])
    },
    debugging: {
      label: 'Failure case',
      hint: () => 'Write one period and one demand, both from 1 to 1000000000, for which min period × demand does not fit in signed 32 bits.',
      check: (_, text) => {
        const v = integers(text);
        return Boolean(v) && v.length === 2 && v.every((x) => x >= 1n && x <= 1000000000n) && v[0] * v[1] > INT32_MAX;
      }
    },
    complexity: { time: 'O(n log U)', space: 'O(1)', note: 'U is the size of the time range that is searched.' },
    program: 'Read n (1 ≤ n ≤ 100000) and the demand (0 to 1000000000), then n periods up to 1000000000. Print the earliest completion time.',
    tests(r) {
      const cases = [[[3, 2, 5], 7], [[3, 5], 4], [[2, 2], 3], [[7], 0], [[1000000000], 1000000000], [Array(100000).fill(1), 1000000000]];
      for (let i = 0; i < 4; i++) cases.push([randomList(r, r(1, 8), 1, 14), r(1, 50)]);
      cases.push([randomList(r, 100000, 999999000, 1000000000), 1000000000]);
      return cases.map(([p, goal]) => ({ input: `${p.length} ${goal}\n${p.join(' ')}\n`, expected: String(earliest(p, goal)) }));
    }
  }
};

export function getMasteryExam(moduleId, variant) {
  const exam = EXAMS[moduleId];
  if (!exam) return null;
  const data = exam.data(variant, rng(`${moduleId}:${variant}`));
  const answer = exam.answer(data);
  const fields = ['proof', 'delayed', 'debugging'].filter((k) => exam[k]);
  return {
    prompt: exam.prompt(data),
    expectedAnswer: answer.join(moduleId === 'A01' ? ', ' : ' '),
    fields: fields.map((k) => ({ key: k, label: exam[k].label, hint: exam[k].hint(data) })),
    complexityNote: exam.complexity.note,
    complexityChoices: COMPLEXITY_CHOICES,
    program: exam.program,
    checkAnswer: (text) => sameList(String(text ?? '').replace(/(\d),(?=\d{3}(?:\D|$))/g, moduleId === 'A04' ? '$1' : '$1,'), answer),
    checkField: (key, text) => exam[key].check(data, text),
    complexityMarks: (time, space) => (time === exam.complexity.time ? 1 : 0) + (space === exam.complexity.space ? 1 : 0),
    programTests: () => exam.tests(rng(`${moduleId}:tests`))
  };
}

/** After a failed complete attempt the learner gets input that has not been seen before. */
export function nextExamVariant(variant) {
  if (variant === 'primary') return 'alternate';
  return `v${variant === 'alternate' ? 3 : Number(variant.slice(1)) + 1}`;
}
