import { existsSync, readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const FILE = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../../data/dsa.json');
const TIERS = ['', 'Fundamentals', 'Intermediate', 'Advanced', 'Mastery'];

/** The DSA Map: topics in tiers, each with a primer and a ladder of problems (scripts/build-dsa.js). */
export function loadDsa(file = FILE) {
  const topics = existsSync(file) ? JSON.parse(readFileSync(file, 'utf8')) : [];
  const names = new Map(topics.map((t) => [t.slug, t.title]));
  const problems = new Map(topics.flatMap((t) => t.problems.map((p) => [p.slug, { ...p, topic: t.slug, topicTitle: t.title }])));

  const solvedSet = (storage) => new Set(storage.db
    .prepare("SELECT DISTINCT problem_id FROM attempts WHERE verdict = 'AC' AND problem_id LIKE 'Problem set:%'")
    .all().map((r) => r.problem_id.slice('Problem set:'.length)));

  const brief = (t, solved) => ({
    slug: t.slug, title: t.title, icon: t.icon, tier: t.tier, line: t.line,
    total: t.problems.length,
    solved: t.problems.filter((p) => solved.has(p.slug)).length
  });

  function map(storage) {
    const solved = solvedSet(storage);
    return TIERS.slice(1).map((name, i) => ({
      tier: i + 1, name, topics: topics.filter((t) => t.tier === i + 1).map((t) => brief(t, solved))
    })).filter((t) => t.topics.length);
  }

  return {
    available: topics.length > 0,
    problem: (slug) => problems.get(slug) || null,
    map,
    random(storage, tier) {
      const solved = solvedSet(storage);
      const all = topics.filter((t) => t.tier === tier).flatMap((t) => t.problems);
      const open = all.filter((p) => !solved.has(p.slug));
      const from = open.length ? open : all;
      return from[Math.floor(Math.random() * from.length)] || null;
    },
    topic(storage, slug) {
      const at = topics.findIndex((t) => t.slug === slug);
      if (at < 0) return null;
      const t = topics[at];
      const solved = solvedSet(storage);
      const near = (o) => o && { slug: o.slug, title: o.title };
      return {
        ...brief(t, solved),
        tierName: TIERS[t.tier],
        primer: t.primer,
        needs: t.needs.filter((n) => names.has(n)).map((n) => brief(topics.find((x) => x.slug === n), solved)),
        problems: t.problems.map((p) => ({ slug: p.slug, title: p.title, level: p.level, core: p.core, section: p.section, solved: solved.has(p.slug) })),
        previous: near(topics[at - 1]) || null,
        next: near(topics[at + 1]) || null
      };
    }
  };
}
