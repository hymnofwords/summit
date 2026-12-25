/* How well a problem fits a search in the Library. A smaller number is a better fit. */

/** Lower case, no accents, punctuation as spaces: "Two-Sum" and "two sum" are the same words. */
export const plainWords = (text) => String(text || '').normalize('NFKD').replace(/[\u0300-\u036f'’]/g, '').toLowerCase().replace(/[^\p{L}\p{N}]+/gu, ' ').trim();

/** Longer titles come after shorter ones within the same kind of match. */
const lengthPart = (name) => Math.min(name.length, 400) / 1000;

export function makeRanker(query) {
  const raw = String(query || '').trim().toLowerCase();
  const all = plainWords(query);
  const packed = all.replaceAll(' ', '');
  const allWords = all.split(' ').filter(Boolean);

  const fit = (name, words, phrase) => {
    if (!name) return 9;
    if (name === phrase) return 1;
    const padded = ` ${name} `;
    if (padded.startsWith(` ${phrase} `)) return 2;
    if (padded.includes(` ${phrase} `)) return 3;
    if (padded.includes(` ${phrase}`)) return 4;
    if (words.every((w) => padded.includes(` ${w} `))) return 5;
    if (words.every((w) => padded.includes(` ${w}`))) return 6;
    return 9;
  };

  return (id, code, title, platform) => {
    if (title.toLowerCase() === raw || String(id).toLowerCase() === raw) return 0;
    const name = plainWords(title);
    if (plainWords(code).replaceAll(' ', '') === packed) return 1 + lengthPart(name);
    // "leetcode two sum": the platform is not part of the title.
    const site = plainWords(platform).split(' ');
    const rest = allWords.filter((w) => !site.includes(w));
    const words = rest.length ? rest : allWords;
    const phrase = words.join(' ');
    // "DMOPC '17 Contest 2 P1 - 0-1 Knapsack": the name proper stands after the last dash.
    const tail = title.includes(' - ') ? plainWords(title.slice(title.lastIndexOf(' - ') + 3)) : '';
    return Math.min(fit(name, words, phrase) + lengthPart(name), fit(tail, words, phrase) + 0.5 + lengthPart(tail));
  };
}

/** Edit distance with swapped neighbours, given up as soon as it is above `max`. */
function distance(a, b, max) {
  if (Math.abs(a.length - b.length) > max) return max + 1;
  let before = [];
  let row = Array.from({ length: b.length + 1 }, (_, j) => j);
  for (let i = 1; i <= a.length; i++) {
    const next = [i];
    for (let j = 1; j <= b.length; j++) {
      next[j] = Math.min(row[j] + 1, next[j - 1] + 1, row[j - 1] + (a[i - 1] === b[j - 1] ? 0 : 1));
      if (i > 1 && j > 1 && a[i - 1] === b[j - 2] && a[i - 2] === b[j - 1]) next[j] = Math.min(next[j], before[j - 2] + 1);
    }
    if (Math.min(...next) > max) return max + 1;
    [before, row] = [row, next];
  }
  return row[b.length];
}

/** Replaces words that no title contains by the nearest one that does. `counts`: word -> number of titles. */
export function correctSpelling(query, counts) {
  const known = [...counts.keys()];
  let changed = false;
  const words = plainWords(query).split(' ').map((word) => {
    if (word.length < 4 || /\d/.test(word) || known.some((k) => k.startsWith(word))) return word;
    const max = word.length < 8 ? 1 : 2;
    let best = null;
    for (const k of known) {
      const d = distance(word, k, max);
      if (d <= max && (!best || d < best.d || (d === best.d && counts.get(k) > counts.get(best.k)))) best = { k, d };
    }
    if (!best) return word;
    changed = true;
    return best.k;
  });
  return changed ? words.join(' ') : null;
}
