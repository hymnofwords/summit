// Practice tasks that accept more than one answer. The rules are those of each pack's own Practice/check.mjs.
// A checker gets (input, actual, expected) and returns true for a valid answer.

const words = (s) => s.trim().split(/\s+/);
const numbers = (s) => words(s).map(Number);
const allMatch = (list, pattern) => list.every((x) => pattern.test(x));

function eulerTrail(input, actual, expected) {
  if (expected.trim() === 'NO') return actual.trim() === 'NO';
  const a = words(actual);
  const p = numbers(input);
  const [n, m, directed] = p;
  if (a[0] !== 'YES' || a.length !== 2 * m + 2 || !allMatch(a.slice(1), /^\d+$/)) return false;
  const v = a.slice(1, m + 2).map(Number);
  const ids = a.slice(m + 2).map(Number);
  if (!v.every((u) => u < n) || !ids.every((j) => j < m) || new Set(ids).size !== m) return false;
  return ids.every((j, i) => {
    const u = p[3 + 2 * j];
    const w = p[4 + 2 * j];
    return (u === v[i] && w === v[i + 1]) || (!directed && w === v[i] && u === v[i + 1]);
  });
}

function deBruijnWord(input, actual) {
  const [k, n] = numbers(input);
  const a = words(actual);
  const count = k ** n;
  if (a.length !== 1 || a[0].length !== count + n - 1 || ![...a[0]].every((c) => c >= '0' && c <= String(k - 1))) return false;
  const windows = new Set();
  for (let j = 0; j < count; j++) windows.add(a[0].slice(j, j + n));
  return windows.size === count;
}

function knightTour(input, actual) {
  const a = words(actual);
  if (a.length !== 64 || !allMatch(a, /^\d+$/)) return false;
  const v = a.map(Number);
  return v[0] === numbers(input)[0] && v.every((u) => u < 64) && new Set(v).size === 64
    && v.slice(1).every((u, i) => Math.abs(Math.floor(u / 8) - Math.floor(v[i] / 8)) * Math.abs(u % 8 - v[i] % 8) === 2);
}

function cheapestPlacement(input, actual, expected) {
  if (expected.trim() === 'IMPOSSIBLE') return actual.trim() === 'IMPOSSIBLE';
  const [n, m, ...a] = numbers(input);
  if (!allMatch(words(actual), /^-?\d+$/)) return false;
  const [cost, ...columns] = numbers(actual);
  return columns.length === n && new Set(columns).size === n && columns.every((j) => j >= 0 && j < m)
    && cost === numbers(expected)[0] && columns.reduce((sum, j, i) => sum + a[i * m + j], 0) === cost;
}

function hallBottleneck(input, actual, expected) {
  if (expected.trim() === 'YES') return actual.trim() === 'YES';
  const a = words(actual);
  if (a[0] !== 'NO' || a.length < 2 || !allMatch(a.slice(1), /^\d+$/)) return false;
  const [left, , m, ...edges] = numbers(input);
  const ids = a.slice(2).map(Number);
  if (Number(a[1]) !== ids.length || new Set(ids).size !== ids.length || ids.some((u) => u >= left)) return false;
  const deficiency = (members) => {
    const ls = new Set(members);
    const rs = new Set();
    for (let j = 0; j < m; j++) if (ls.has(edges[2 * j])) rs.add(edges[2 * j + 1]);
    return ls.size - rs.size;
  };
  return deficiency(ids) > 0 && deficiency(ids) === deficiency(words(expected).slice(2).map(Number));
}

function pancakeFlips(input, actual) {
  const [n, ...a] = numbers(input);
  if (!allMatch(words(actual), /^\d+$/)) return false;
  const [count, ...flips] = numbers(actual);
  if (count !== flips.length || count > 2 * (n - 1) || flips.some((k) => k < 2 || k > n)) return false;
  for (const k of flips) a.splice(0, k, ...a.slice(0, k).reverse());
  return a.every((v, i) => i === 0 || a[i - 1] <= v);
}

export const PACK_CHECKERS = {
  'GR-09/02': eulerTrail,
  'GR-09/03': deBruijnWord,
  'GR-09/05': knightTour,
  'RARE-09/03': cheapestPlacement,
  'RARE-21/02': hallBottleneck,
  'RARE-23/02': pancakeFlips
};
