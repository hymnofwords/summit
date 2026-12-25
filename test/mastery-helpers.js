import { readFileSync } from 'node:fs';
import { getMasteryExam } from '../src/core/mastery-exams.js';

const cpp = (file) => readFileSync(new URL(`../cpp/${file}`, import.meta.url), 'utf8');

const A04_PROGRAM = `#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::sort(a.begin(), a.end());
    std::cout << (std::adjacent_find(a.begin(), a.end()) != a.end() ? "DUPLICATE" : "DISTINCT") << '\\n';
}`;

/** Correct evidence for the first two exams of each module. */
const EVIDENCE = {
  A01: { debugging: '2000000000 2000000000', time: 'O(n)', space: 'O(1)', code: cpp('A01/Sum.cpp'), proof: { primary: '0 -5 7 0', alternate: '0 7 -8 -6' } },
  A02: { debugging: '134379', time: 'O(n)', space: 'O(1)', code: cpp('A02/WeirdAlgorithm.cpp'), proof: { primary: '4 26', alternate: '4 22' } },
  A03: { debugging: '1000000000 1 1 1', time: 'O(n)', space: 'O(1)', code: cpp('A03/IncreasingArray.cpp'), proof: { primary: '5 5 5 5', alternate: '4 5 6 7' } },
  A04: { debugging: '50000', time: 'O(n log n)', space: 'O(n)', code: A04_PROGRAM, proof: { primary: '399 44950', alternate: '149 8725' } },
  B08: { debugging: '1000000000 1000000000', time: 'O(n log U)', space: 'O(1)', code: cpp('B08/Factory.cpp'), proof: { primary: '8 7 16', alternate: '11 10 33' }, delayed: { primary: '15', alternate: '20' } }
};

export function validEvidence(moduleId, variant = 'primary') {
  const { proof, delayed, ...rest } = EVIDENCE[moduleId];
  return {
    variant,
    answer: getMasteryExam(moduleId, variant).expectedAnswer,
    proof: proof[variant],
    ...(delayed ? { delayed: delayed[variant] } : {}),
    ...rest
  };
}
