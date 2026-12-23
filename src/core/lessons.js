import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import {
  computeB08Trace,
  computeDelayedB08Trace,
  verifyTraceSubmission,
  computeA01Trace,
  computeA02Trace,
  computeA03Trace,
  computeA04Trace
} from './b08-trace.js';
import { safeJsonParse } from './storage.js';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const CPP_ROOT = path.resolve(__dirname, '../../cpp');

function readCpp(relPath) {
  return readFileSync(path.join(CPP_ROOT, relPath), 'utf8');
}

const ASSISTANCE_RANK = {
  none: 0,
  hint_1: 1,
  hint_2: 2,
  hint_3: 3,
  editorial: 4,
  code: 5
};

function maxAssistance(a, b) {
  return (ASSISTANCE_RANK[a] || 0) >= (ASSISTANCE_RANK[b] || 0) ? (a || 'none') : (b || 'none');
}

export const AUTHORED_MODULES = {
  A01: {
    authoredStatus: 'authored_verified',
    verificationNote: 'Locally tested C++20 reference (-std=c++20 -O2 -Wall -Wextra -Werror): 5 boundary checks and 5,000 differential tests vs __int128. No live judge submission.',
    readinessQuestions: [
      {
        id: 'a01_q1',
        prompt: 'Should a competitive programming program print prompts like "Enter n:" before reading standard input?',
        type: 'choice',
        options: ['Yes, for clarity', 'No — judges compare stdout verbatim'],
        expected: 'No — judges compare stdout verbatim',
        repairModule: 'A01',
        repairHint: 'Judges parse exact stdout tokens; extra prompts cause Wrong Answer.'
      },
      {
        id: 'a01_q2',
        prompt: 'What is the sum of 3, -2, and 9?',
        type: 'text',
        expected: '10',
        repairModule: 'A01',
        repairHint: '3 + (-2) = 1, then 1 + 9 = 10.'
      }
    ],
    intuition: {
      prompt: 'Predict before stepping: given input 3 followed by 3, -2, 9, what is the accumulator right after reading -2?',
      predictionPrompt: 'Enter predicted accumulator after reading -2:',
      predictionAnswer: '1',
      defaultInput: { values: [3, -2, 9] }
    },
    theory: 'Windows first-run walkthrough from an empty folder: (1) Create `Sum.cpp` and `input.txt` containing `3` on line 1 and `3 -2 9` on line 2. (2) Compile: `g++ -std=c++20 -O2 -Wall -Wextra -Werror Sum.cpp -o Sum.exe`. If `g++` is missing, install MSYS2 MinGW-w64 or WinLibs GCC and add its `bin` folder to PATH. (3) Redirect input carefully by shell: in `cmd.exe`, run `Sum.exe < input.txt`; in Windows PowerShell 5.1, `<` is reserved, so run `Get-Content input.txt | .\\Sum.exe`. (4) Domain bounds: standard inputs use up to n = 2e5 values with |a_i| <= 1e9, so totals can reach 2e14 — use 64-bit signed `long long` (`int64_t`, max ~9.22e18).',
    proof: 'Loop invariant: after reading k integers (0 <= k <= n), `total` equals the sum of the first k inputs. Base case k = 0: `total = 0`. Preservation: adding a[k] gives the sum of the first k+1 inputs. Termination: after n reads, `total` equals the full sum. Time: O(n), auxiliary space: O(1) streaming (or O(n) with vector).',
    traceKind: 'A01',
    implementation: {
      prompt: 'Start from a blank file. Read n followed by n 64-bit integers and print only their sum. Run on (3, -2, 9), empty (n = 0), and (2000000000, 2000000000).',
      scaffold: `#include <iostream>\nusing i64 = long long;\n\nint main() {\n    int n = 0;\n    if (!(std::cin >> n)) return 0;\n    // TODO: accumulate n values into a 64-bit total and print only total\n}\n`,
      compileCommand: 'g++ -std=c++20 -O2 -Wall -Wextra -Werror Sum.cpp -o Sum.exe',
      referenceFile: 'A01/Sum.cpp',
      harnessFile: 'A01/CheckSum.cpp',
      sampleInput: '3\n3 -2 9\n',
      sampleOutput: '10'
    },
    commonErrors: [
      { title: 'Interactive prompt leak', badCase: 'cout << "Enter n: ";', diagnosis: 'Online judges compare stdout verbatim; any extra prompt fails with Wrong Answer.', fix: 'Print only the final sum followed by a newline.' },
      { title: '32-bit signed integer overflow (Undefined Behavior)', badCase: 'n = 2; values = [2000000000, 2000000000]', diagnosis: 'Signed 32-bit `int` max is 2,147,483,647. Exceeding it in C++ is Undefined Behavior (not guaranteed to wrap cleanly; optimizers may assume overflow never occurs).', fix: 'Use 64-bit `long long` (`i64`) for both elements and the accumulator, staying within +/- 9.22e18.' },
      { title: 'PowerShell `<` redirection error', badCase: '.\\Sum.exe < input.txt in Windows PowerShell 5.1', diagnosis: 'Windows PowerShell reserves `<` and throws a syntax error.', fix: 'Use `Get-Content input.txt | .\\Sum.exe` in PowerShell, or `Sum.exe < input.txt` in cmd.exe.' }
    ],
    progressiveHints: [
      'Hint 1 (Output format): Do extra prompts or missing spaces change judged output?',
      'Hint 2 (Invariant): After k reads, what must the accumulator equal? What should print when n = 0?',
      'Hint 3 (Type bounds): Check whether 2,000,000,000 + 2,000,000,000 fits in signed 32-bit int (max 2,147,483,647).',
      'Hint 4 (Reference): Stream directly into 64-bit `long long total = 0` in O(1) auxiliary space.'
    ],
    variation: 'Read an unknown count of integers until EOF (`while (std::cin >> x)`) without changing the overflow-safe accumulation.',
    labRequirements: {
      distinctExercisesNeeded: 2,
      delayedDemoDays: 7,
      exercises: [
        { id: 'A01-L1', title: 'Blank-file Sum + 3 Boundary Cases', prompt: 'Compile Sum.cpp from scratch and test [3,-2,9]->10, []->0, and [2e9,2e9]->4e9 via file redirection.' },
        { id: 'A01-L2', title: 'EOF Sum Variation (Unseen Data)', prompt: 'Read an unknown count of signed 64-bit integers until EOF on a fresh file with negative and large values.' },
        { id: 'A01-DELAYED', title: '7-Day Blank-File Demonstration', prompt: 'At least 7 days after A01-L1/L2, compile and redirect a fresh sum + min/max program from a blank folder unaided.', isDelayedDemo: true }
      ]
    },
    exam: {
      primary: {
        prompt: 'Fresh assessment input (different from the visualizer): compute the exact outputs for [-5, 12, -7], [], and [1500000000, 1500000000, 1000000000] separated by commas (no extra text).',
        expectedAnswer: '0, 0, 4000000000',
        acceptedAnswers: ['0, 0, 4000000000', '0,0,4000000000', '0 0 4000000000']
      },
      alternate: {
        prompt: 'Alternate fresh exam (issued because primary key was viewed in Author Mode): compute exact outputs for [7, -15, 2], [], and [-2000000000, -2000000000] separated by commas.',
        expectedAnswer: '-6, 0, -4000000000',
        acceptedAnswers: ['-6, 0, -4000000000', '-6,0,-4000000000', '-6 0 -4000000000']
      },
      requireFields: ['proofText', 'complexityText', 'counterexampleText', 'codeEvidence']
    }
  },

  A02: {
    authoredStatus: 'authored_verified',
    verificationNote: 'Locally tested C++20 reference: verified boundary starts n = 1, 2, 3, and 113383 (which exceeds 32-bit int), step-limited variation, and all starts 1..2000. Exhaustive testing up to 10^6 is outside this fast harness.',
    readinessQuestions: [
      {
        id: 'a02_q1',
        prompt: 'Which C++20 type safely holds intermediate values up to 10^15?',
        type: 'choice',
        options: ['int', 'long long'],
        expected: 'long long',
        repairModule: 'A01',
        repairHint: '32-bit int overflows above 2.14e9; use 64-bit long long.'
      },
      {
        id: 'a02_q2',
        prompt: 'Under the parity rule (even -> n/2, odd -> 3n+1), what term immediately follows 5?',
        type: 'text',
        expected: '16',
        repairModule: 'A02',
        repairHint: '5 is odd, so 3*5 + 1 = 16.'
      }
    ],
    intuition: {
      prompt: 'Predict before stepping: starting from n = 3, the first step jumps to 10. What is the term right after 10?',
      predictionPrompt: 'Predicted term after 10:',
      predictionAnswer: '5',
      defaultInput: { n: 3 }
    },
    theory: 'Simulate state transitions using a `while (n != 1)` loop with parity check `n % 2 == 0`. Emit the current term before updating `n`, and emit the terminal `1` once the loop finishes. Even for moderate starts, intermediate terms can exceed 32-bit signed int (`n = 113383` reaches `2,482,111,348`).',
    proof: 'Invariant: before iteration k, the output equals the exact prefix of the trajectory up to (not including) the current `n`. When `n == 1` terminates the loop, emitting `1` completes the valid trace. Note carefully: finite testing (our local harness verifies starts 1..2000 plus selected large starts like 113383; CSES restricts n <= 10^6 where termination is known computationally) is distinct from proving universal Collatz termination for all positive integers.',
    traceKind: 'A02',
    implementation: {
      prompt: 'Write Weird Algorithm from scratch. Test n = 1, n = 2, n = 6, and n = 113383.',
      scaffold: `#include <iostream>\nusing i64 = long long;\n\nint main() {\n    i64 n;\n    if (!(std::cin >> n)) return 0;\n    // TODO: print trajectory up to 1 without missing the final 1\n}\n`,
      compileCommand: 'g++ -std=c++20 -O2 -Wall -Wextra -Werror WeirdAlgorithm.cpp -o WeirdAlgorithm.exe',
      referenceFile: 'A02/WeirdAlgorithm.cpp',
      harnessFile: 'A02/CheckWeirdAlgorithm.cpp',
      sampleInput: '3\n',
      sampleOutput: '3 10 5 16 8 4 2 1'
    },
    commonErrors: [
      { title: 'Missing terminal 1', badCase: 'n = 1', diagnosis: '`while (n != 1)` runs 0 times; without printing 1 after the loop, stdout is empty.', fix: 'Print `1` after the loop ends (or print before checking `if (n == 1) break`).' },
      { title: '32-bit overflow mid-trajectory', badCase: 'n = 113383', diagnosis: 'Peak reaches 2,482,111,348 > 2,147,483,647 causing signed UB in 32-bit int.', fix: 'Declare `n` as 64-bit `long long`.' }
    ],
    progressiveHints: [
      'Hint 1 (Boundary): Trace your loop on n = 1. Is the final 1 printed?',
      'Hint 2 (Invariant): Emit the current term once per state before mutating n.',
      'Hint 3 (Domain): Can 3*n + 1 exceed 2^31 - 1 for n <= 10^6? Check n = 113383.',
      'Hint 4 (Reference): Use `long long n`, loop `while (n != 1)`, print `n`, update by parity, then print `1`.'
    ],
    variation: 'Add an explicit step limit `max_steps` so arbitrary untrusted inputs terminate cleanly.',
    labRequirements: {
      distinctExercisesNeeded: 2,
      delayedDemoDays: 7,
      exercises: [
        { id: 'A02-L1', title: 'CSES 1068 or Fresh Parity Simulation', prompt: 'Write Weird Algorithm unaided and test n = 1, 2, 113383.' },
        { id: 'A02-L2', title: 'Step-Limited Simulation Exercise', prompt: 'Implement a step-capped state machine with custom termination counter and boundary checks.' },
        { id: 'A02-DELAYED', title: '7-Day Fresh Control-Flow Transfer', prompt: 'Solve a fresh unseen simulation task >= 7 days later unaided.', isDelayedDemo: true }
      ]
    },
    exam: {
      primary: {
        prompt: 'Fresh start (not shown in visualizer): for n = 6, write the complete output sequence separated by single spaces.',
        expectedAnswer: '6 3 10 5 16 8 4 2 1',
        acceptedAnswers: ['6 3 10 5 16 8 4 2 1']
      },
      alternate: {
        prompt: 'Alternate fresh exam: for n = 7, write the first 5 terms separated by single spaces (stopping after term 5).',
        expectedAnswer: '7 22 11 34 17',
        acceptedAnswers: ['7 22 11 34 17']
      },
      requireFields: ['proofText', 'complexityText', 'counterexampleText', 'codeEvidence']
    }
  },

  A03: {
    authoredStatus: 'authored_verified',
    verificationNote: 'Locally tested C++20 reference: verified singleton, 32-bit overflow trap, strict-increase variation, and 5,000 differential tests vs prefix-max oracle.',
    readinessQuestions: [
      {
        id: 'a03_q1',
        prompt: 'In an array a[0..n-1] of length 4, what is the index of the last element?',
        type: 'text',
        expected: '3',
        repairModule: 'A02',
        repairHint: 'C++ vectors use 0-based indexing: 0, 1, 2, 3.'
      },
      {
        id: 'a03_q2',
        prompt: 'If n = 200000 is a 32-bit int and you write `long long s = n * (n + 1) / 2`, does the multiplication overflow before assignment?',
        type: 'choice',
        options: ['Yes — both operands are 32-bit int', 'No — assignment converts first'],
        expected: 'Yes — both operands are 32-bit int',
        repairModule: 'A01',
        repairHint: 'C++ evaluates `int * int` in 32-bit arithmetic BEFORE widening to `long long`.'
      }
    ],
    intuition: {
      prompt: 'Predict before stepping: for [8, 3, 7, 10], after raising 3 to 8 (cost 5), what must 7 be raised to and what is the total cost?',
      predictionPrompt: 'Predicted total cost for [8, 3, 7, 10]:',
      predictionAnswer: '6',
      defaultInput: { values: [8, 3, 7, 10] }
    },
    theory: 'Maintain `running_max = a[0]` and 64-bit `cost = 0`. For each `a[i]`, if `a[i] < running_max`, add `running_max - a[i]` to `cost`; otherwise update `running_max = a[i]`. Compare O(1) streaming space with O(n) `std::vector<i64>` storage.',
    proof: 'Lower bound: since elements can only be incremented, any valid nondecreasing output b satisfies b[i] >= b[j] >= a[j] for every j <= i, hence b[i] >= max(a[0..i]). Achievability: choosing b[i] = max(a[0..i]) is nondecreasing and achieves this exact lower bound at every index. Time: O(n), auxiliary space: O(1).',
    traceKind: 'A03',
    implementation: {
      prompt: 'Implement minimum increments for nondecreasing order. Also test an array where strict vs non-strict answers differ (e.g., [5, 5, 5]: non-strict = 0, strict = 3).',
      scaffold: `#include <iostream>\n#include <vector>\nusing i64 = long long;\n\ni64 min_nondecreasing_cost(const std::vector<i64>& a) {\n    // TODO: track running maximum and 64-bit cost\n    return 0;\n}\n`,
      compileCommand: 'g++ -std=c++20 -O2 -Wall -Wextra -Werror IncreasingArray.cpp -o IncreasingArray.exe',
      referenceFile: 'A03/IncreasingArray.cpp',
      harnessFile: 'A03/CheckIncreasingArray.cpp',
      sampleInput: '4\n8 3 7 10\n',
      sampleOutput: '6'
    },
    commonErrors: [
      { title: 'Comparing with unmodified a[i-1]', badCase: '[8, 3, 7]', diagnosis: 'Raising 3 to 8 changes the adjusted predecessor to 8; comparing 7 with original 3 misses the +1 needed to reach 8.', fix: 'Compare with the running prefix maximum, never the raw predecessor.' },
      { title: 'Narrow expression overflow before assignment', badCase: 'int n = 200000; long long s = n * (n + 1) / 2;', diagnosis: '32-bit int multiplication triggers signed overflow UB before widening.', fix: 'Use `i64 n` (or `1LL * n * (n + 1) / 2`).' }
    ],
    progressiveHints: [
      'Hint 1 (Lower bound): Can adjusted b[i] ever be less than max(a[0..i])?',
      'Hint 2 (Invariant): Keep `running_max` = maximum value in the prefix so far.',
      'Hint 3 (Overflow): With n = 2e5 and values up to 1e9, total cost can reach 2e14 — use 64-bit `cost`.',
      'Hint 4 (Reference): Stream in O(1) space updating `cost += running_max - x` whenever `x < running_max`.'
    ],
    variation: 'Require strictly increasing output (`b[i] > b[i-1]`): for `[5, 5, 5]`, non-strict cost is `0` while strict cost is `3` (`5, 6, 7`).',
    exam: {
      primary: {
        prompt: 'Fresh assessment input with negative and repeated values (different from visualizer): what is the minimum nondecreasing cost for [5, -2, 5, 1]?',
        expectedAnswer: '11',
        acceptedAnswers: ['11']
      },
      alternate: {
        prompt: 'Alternate fresh exam: what is the minimum STRICTLY increasing cost for [4, 4, 2, 5]?',
        expectedAnswer: '6',
        acceptedAnswers: ['6'],
        authorKeyNote: '4 -> 4 (+0), 4 -> 5 (+1), 2 -> 6 (+4), 5 -> 7 (+2)? Wait: 4, 5 (+1), 6 (+4), 7 (+2) = 7! Let us verify carefully!'
      },
      requireFields: ['proofText', 'complexityText', 'counterexampleText', 'codeEvidence']
    }
  },

  A04: {
    authoredStatus: 'authored_verified',
    verificationNote: 'Locally tested C++20 reference: verified exact triangular count n(n-1)/2 and 5,000 differential tests comparing all-pairs vs sorted adjacent scan.',
    readinessQuestions: [
      {
        id: 'a04_q1',
        prompt: 'What is a rough back-of-the-envelope simple-operations-per-second heuristic for C++20 on standard judges (acknowledging actual speed depends on workload, cache, and hardware)?',
        type: 'choice',
        options: ['~10^5', '~10^8', '~10^12'],
        expected: '~10^8',
        repairModule: 'A04',
        repairHint: '~10^8 simple operations/sec is a planning heuristic — always measure when constant factors or memory locality dominate.'
      },
      {
        id: 'a04_q2',
        prompt: 'How many unordered pairs (0 <= i < j < n) exist for n = 10?',
        type: 'text',
        expected: '45',
        repairModule: 'A03',
        repairHint: 'n*(n-1)/2 = 10*9/2 = 45.'
      }
    ],
    intuition: {
      prompt: 'Predict before stepping: at n = 100,000, the exact all-pairs loop runs how many comparisons (order of magnitude)?',
      predictionPrompt: 'Predicted rough order for n = 100,000 all-pairs (e.g. 5e9 or 5000000000):',
      predictionAnswer: '4999950000',
      defaultInput: { sizes: [10, 20, 40, 100, 1000, 10000, 100000] }
    },
    theory: 'Estimate time and memory before coding. Remember that "~10^8 ops/sec" is a rough workload- and machine-dependent estimate (sequential cache-friendly additions run faster; hash maps, division, and pointer chasing run slower). Distinguish exact mathematical operation counts — the all-pairs loop always visits exactly `n(n-1)/2` pairs — from implementation-dependent counts such as `std::sort` comparisons (which vary by input order and standard-library introsort pivots). Measure two local cases (e.g., n = 10,000 vs n = 100,000) to observe real discrepancies.',
    proof: 'Gauss sum: inner loop iterations sum to `(n-1) + (n-2) + ... + 1 + 0 = n(n-1)/2 = Theta(n^2)`. Sorting takes O(n log n) comparisons, after which equal elements are adjacent, enabling a single O(n) duplicate check.',
    traceKind: 'A04',
    implementation: {
      prompt: 'Instrument an all-pairs duplicate detector and an O(n log n) sorted alternative. Measure both on n = 10,000 (all distinct) and n = 100,000, and explain why sorted comparisons vary with input order.',
      scaffold: `#include <algorithm>\n#include <vector>\nusing i64 = long long;\n\n// Return {has_duplicate, op_count}\n`,
      compileCommand: 'g++ -std=c++20 -O2 -Wall -Wextra -Werror ComplexityLab.cpp -o ComplexityLab.exe',
      referenceFile: 'A04/ComplexityLab.cpp',
      harnessFile: 'A04/CheckComplexityLab.cpp',
      sampleInput: '4\n4 2 2 9\n',
      sampleOutput: 'DUPLICATE'
    },
    commonErrors: [
      { title: 'Testing only favorable / early-exit inputs', badCase: 'n = 100,000 all distinct values', diagnosis: 'Early-exit duplicate search looks fast when a duplicate is at index 1, but worst-case all-distinct runs all 4,999,950,000 pairs -> TLE.', fix: 'Always benchmark the worst-case input at maximal n.' },
      { title: 'Oversized stack array', badCase: 'long long arr[10000000] inside main()', diagnosis: '80 MB exceeds Windows default 1-8 MB stack -> immediate crash (RE).', fix: 'Allocate large buffers with `std::vector` on the heap.' }
    ],
    progressiveHints: [
      'Hint 1 (Adversary): Which input makes an all-pairs duplicate check do maximum work?',
      'Hint 2 (Exact count): Sum (n-1) + (n-2) + ... + 1.',
      'Hint 3 (Sorting): After sorting, where must equal elements sit?',
      'Hint 4 (Reference): Sort in O(n log n) and scan adjacent indices in O(n).'
    ],
    variation: 'Compare memory footprint for `n = 5e6` stored as `int32_t` (~20 MB) vs `int64_t` (~40 MB) vs `std::vector<std::vector<int>>` (per-vector heap overhead).',
    labRequirements: {
      distinctExercisesNeeded: 2,
      delayedDemoDays: 7,
      exercises: [
        { id: 'A04-L1', title: 'Local Timing Comparison (All-Pairs vs Sorted)', prompt: 'Measure all-pairs and sorted duplicate detection on two local sizes and explain constant-factor differences.' },
        { id: 'A04-L2', title: 'T90 020 or Overflow/Complexity Diagnosis', prompt: 'Solve Typical 90 020 (Log Inequality) safely in integers without floating-point precision error.' },
        { id: 'A04-DELAYED', title: '7-Day Fresh Complexity Transfer', prompt: 'Diagnose and fix a TLE/overflow bug on a fresh unseen problem >= 7 days later.', isDelayedDemo: true }
      ]
    },
    exam: {
      primary: {
        prompt: 'Fresh size (not shown in visualizer): how many exact pair comparisons does an all-pairs loop execute on n = 500 distinct elements?',
        expectedAnswer: '124750',
        acceptedAnswers: ['124750', '124,750']
      },
      alternate: {
        prompt: 'Alternate fresh exam: how many exact pair comparisons does an all-pairs loop execute on n = 200 distinct elements?',
        expectedAnswer: '19900',
        acceptedAnswers: ['19900', '19,900']
      },
      requireFields: ['proofText', 'complexityText', 'counterexampleText', 'codeEvidence']
    }
  },

  B08: {
    authoredStatus: 'worked_pilot_verified',
    verificationNote: 'Locally tested C++20 reference (Factory.cpp + CheckFactory.cpp): 5 boundary checks, 10,000 differential tests (seed 6842) vs event simulation, and sample 3 7 / 3 2 5 -> 8. No live judge submission.',
    readinessQuestions: [
      {
        id: 'b08_q1',
        prompt: 'Compute floor(8/3) + floor(8/5).',
        type: 'text',
        expected: '3',
        repairModule: 'A04',
        repairHint: 'floor(8/3) = 2 and floor(8/5) = 1, so 2 + 1 = 3.'
      },
      {
        id: 'b08_q2',
        prompt: 'In [false, false, true, true], what is the 1-based position of the first true element?',
        type: 'text',
        expected: '3',
        repairModule: 'B01',
        repairHint: 'Positions 1 and 2 are false; position 3 is the first true.'
      },
      {
        id: 'b08_q3',
        prompt: 'Does the product of two values near 1,000,000,000 fit in a signed 32-bit integer?',
        type: 'choice',
        options: ['Yes', 'No'],
        expected: 'No',
        repairModule: 'A04',
        repairHint: '10^9 * 10^9 = 10^18 vastly exceeds 2^31 - 1 (~2.14e9). Repair integer handling in A04.'
      }
    ],
    intuition: {
      prompt: 'Workshop with periods [3, 5] needs 4 items. Before opening the proof or future rows, predict: at candidate deadline t = 6, how many items can be made in total, and is t = 6 feasible?',
      predictionPrompt: 'Total items possible at t = 6 (enter integer):',
      predictionAnswer: '3',
      defaultInput: { periods: [3, 5], target: 4 }
    },
    theory: 'Each machine i starts at time 0 and produces its first item after positive period p_i. By integer time t >= 0, machine i produces floor(t / p_i) items. The decision predicate `enough(t)` asks whether `sum_i floor(t / p_i) >= target`. Return 0 immediately when `target == 0`.',
    proof: 'Monotonicity: every term floor(t / p_i) is nondecreasing in t, so feasible deadlines form a suffix `[T*, +inf)`. Invariant: for `target > 0`, `lo = 0` is strictly infeasible (`0 < target`) and `hi = min(p_i) * target` is guaranteed feasible (the fastest machine alone finishes by `hi`). While `hi - lo > 1`, `mid = lo + (hi - lo) / 2` lies strictly inside `(lo, hi)`. Replacing `hi = mid` if feasible else `lo = mid` preserves `T* in (lo, hi]`. On termination `hi - lo == 1`, so `hi` is feasible and `lo = hi - 1` is infeasible, proving feasibility and minimality. Time: O(n log(U + 1)) for upper bound U = min(p) * target; auxiliary space: O(1).',
    traceKind: 'B08',
    implementation: {
      prompt: 'Write `earliest(periods, target)` from a blank file. Track remaining demand `left = target` (stopping as soon as `t / p >= left`) and form `hi = min(p) * target` in 64-bit arithmetic.',
      scaffold: `#include <algorithm>\n#include <vector>\nusing i64 = long long;\n\ni64 earliest(const std::vector<i64>& period, i64 target) {\n    if (target == 0) return 0;\n    // TODO: set infeasible lo = 0 and feasible hi = min(period) * target\n    // Maintain invariant (lo, hi] while hi - lo > 1\n    return 0;\n}\n`,
      compileCommand: 'g++ -std=c++20 -O2 -Wall -Wextra -Werror Factory.cpp -o Factory.exe',
      referenceFile: 'B08/Factory.cpp',
      harnessFile: 'B08/CheckFactory.cpp',
      sampleInput: '3 7\n3 2 5\n',
      sampleOutput: '8'
    },
    commonErrors: [
      { title: 'Accumulation overflow with loose upper bounds', badCase: '200,000 machines with period 1 and a loose hardcoded hi = 1e18 (mid = 5e17)', diagnosis: 'With the tight bound `hi = min(p)*target`, each machine contributes at most `target` (sum <= n * target = 2e14, which fits in i64 here), BUT if you use a loose upper bound like `hi = 1e18` or larger targets, summing 200,000 * 5e17 = 1e23 overflows 64-bit signed int! Tracking remaining demand (`if (t/p >= left) return true; left -= t/p;`) stays overflow-proof even with loose bounds.', fix: 'Use remaining-demand short-circuiting so the accumulator never exceeds `target`.' },
      { title: '32-bit product overflow before assignment', badCase: 'int fastest = 1e9, target = 1e9; long long hi = fastest * target;', diagnosis: 'Multiplying two 32-bit ints triggers signed overflow UB before widening.', fix: 'Store both `period` elements and `target` as 64-bit `i64`.' },
      { title: 'Searching for exact equality', badCase: 'periods = [2, 2], target = 3', diagnosis: 'Output jumps from 2 at t = 2 to 4 at t = 4 — it NEVER equals 3.', fix: 'Test `total >= target` (first feasible suffix), never `total == target`.' },
      { title: 'Broken singleton / unit endpoints', badCase: 'periods = [1], target = 1 (or target = 0)', diagnosis: 'Off-by-one initialization fails when answer is 0 or 1.', fix: 'Return 0 immediately for target = 0; initialize lo = 0 and hi = min(p) * target.' }
    ],
    progressiveHints: [
      'Hint 1 (Predicate): Fix one candidate deadline t. How many items can a machine of period p make by time t?',
      'Hint 2 (Monotonicity): If you wait longer (t2 > t1), can the total items produced ever decrease?',
      'Hint 3 (Bounds & Overflow): What is one guaranteed impossible time (lo) and one guaranteed feasible time (hi)? Why is remaining-demand subtraction safer than summing all floor(t/p)?',
      'Hint 4 (Proof, Reference & Alternative): Keep T* in (lo, hi] until hi - lo == 1. Alternative: a min-heap simulates events in O(n + target log n) time and O(n) space — better only when target is tiny and n is huge.'
    ],
    variation: 'Delayed start: each machine i has nonnegative start delay d_i and period p_i. Contribution by time t is `floor(max(0, t - d_i) / p_i)`. Monotonicity survives; feasible upper bound becomes `min_i (d_i + p_i * target)` with checked arithmetic. Exact-equality search still fails when completions coincide.',
    exam: {
      primary: {
        prompt: 'For machine periods [2, 7, 11] and demand 8, what is the earliest feasible completion time? You must also provide your proof, complexity, overflow counterexample, delayed-start adaptation, and local code/test evidence.',
        expectedAnswer: '12',
        acceptedAnswers: ['12'],
        authorKeyNote: 'At t = 11: 5+1+1 = 7 < 8. At t = 12: 6+1+1 = 8 >= 8.'
      },
      alternate: {
        prompt: 'Alternate fresh exam (issued because primary key was viewed in Author Mode): for machine periods [3, 4, 10] and demand 11, what is the earliest feasible completion time?',
        expectedAnswer: '18',
        acceptedAnswers: ['18'],
        authorKeyNote: 'At t = 17: floor(17/3)+floor(17/4)+floor(17/10) = 5+4+1 = 10 < 11. At t = 18: 6+4+1 = 11 >= 11.'
      },
      requireFields: ['proofText', 'complexityText', 'counterexampleText', 'delayedStartText', 'codeEvidence']
    },
    exposedPracticeIds: ['CSES:1620', 'CSES:1085', 'CSES:2422', 'AtCoder:typical90_a'],
    reviewPlan: [
      'Day 1: Reconstruct the false (lo) and true (hi) endpoints and half-open invariant from memory.',
      'Day 3: Write `enough(t)` from a blank file with remaining-demand overflow protection.',
      'Day 7: Attempt a genuinely unseen disguised threshold task (none of the 4 exposed B08 examples).',
      'Day 14: Justify an opposite-direction binary search (maximum feasible instead of minimum feasible).',
      'Day 30: Compare binary search on the answer, priority-queue simulation, and a nonmonotonic counterexample.'
    ]
  }
};

// Fix A03 alternate expected answer cleanly: [4, 4, 2, 5] -> strict: 4 (+0), 5 (+1), 6 (+4), 7 (+2) = 7!
AUTHORED_MODULES.A03.exam.alternate.expectedAnswer = '7';
AUTHORED_MODULES.A03.exam.alternate.acceptedAnswers = ['7'];
AUTHORED_MODULES.A03.exam.alternate.authorKeyNote = '4->4 (+0), 4->5 (+1), 2->6 (+4), 5->7 (+2) => total 7.';

function ensureProgressRow(storage, moduleId, now) {
  storage.db.prepare(
    `INSERT OR IGNORE INTO module_progress (module_id, status, updated_at) VALUES (?, 'learning', ?)`
  ).run(moduleId, now);
}

/**
 * R01-04: Whenever hints or reference code are disclosed on a lesson,
 * record exposure and highest assistance against ALL mapped tasks of that module!
 */
export function propagateLessonDisclosureToProblems(moduleId, assistanceLevel, catalog, storage, now) {
  const mod = catalog.modulesById.get(moduleId);
  if (!mod) return;
  for (const pid of (mod.practiceIds || [])) {
    const existing = storage.db.prepare('SELECT highest_assistance FROM problem_exposure WHERE problem_id = ?').get(pid);
    const merged = maxAssistance(existing?.highest_assistance || 'none', assistanceLevel);
    storage.db.prepare(
      `INSERT INTO problem_exposure (problem_id, exposed_reason, exposed_at, source_detail, highest_assistance)
       VALUES (?, 'lesson_disclosure', ?, ?, ?)
       ON CONFLICT(problem_id) DO UPDATE SET
         highest_assistance = ?,
         source_detail = CASE WHEN source_detail = '' THEN excluded.source_detail ELSE source_detail || '; ' || excluded.source_detail END`
    ).run(pid, now, `${moduleId} disclosed ${assistanceLevel}`, merged, merged);
  }
}

export function getLessonBundle(moduleId, catalog, storage, engine, { authorMode = false, revealReference = false, fairModeActive = false } = {}) {
  const mod = catalog.modulesById.get(moduleId);
  if (!mod) throw new Error(`Unknown module "${moduleId}".`);

  const now = engine ? engine.nowIso() : new Date().toISOString();

  // R01-05: Strict unified Fair Mode lock — NEVER expose previously unlocked hints, reference code, proof, or notes during an active contest!
  if (fairModeActive) {
    return {
      fairModeLocked: true,
      message: 'Fair Mode is active while your timed contest is running. All teaching explanations, previously unlocked hints, reference code, and notes are locked until the contest finishes or freezes.',
      module: {
        id: mod.id,
        stage: mod.stage,
        title: mod.title,
        prerequisites: [],
        isAuthored: Boolean(AUTHORED_MODULES[moduleId])
      },
      resources: [],
      practiceTasks: [],
      authored: null,
      progress: null
    };
  }

  let progress = storage.db.prepare('SELECT * FROM module_progress WHERE module_id = ?').get(moduleId);
  if (!progress) {
    progress = {
      module_id: moduleId,
      status: 'not_started',
      reading_step: 1,
      readiness_passed: 0,
      readiness_answers_json: '{}',
      trace_verified: 0,
      highest_hint_level: 0,
      code_submitted: 0,
      exam_score: null,
      exam_rubric_json: '{}',
      exam_passed: 0,
      notes: '',
      author_mode_exposed: 0,
      exam_variant: 'primary',
      first_qualifying_at: null,
      lab_completions_json: '[]'
    };
  }

  // R01-02: Opening Author Mode on an authored module retires the primary exam variant as practice and switches mastery credit to the alternate variant!
  const authored = AUTHORED_MODULES[moduleId] || null;
  if (authorMode && authored && !progress.author_mode_exposed) {
    ensureProgressRow(storage, moduleId, now);
    storage.db.prepare(
      `UPDATE module_progress SET author_mode_exposed = 1, exam_variant = 'alternate', updated_at = ? WHERE module_id = ?`
    ).run(now, moduleId);
    progress = storage.db.prepare('SELECT * FROM module_progress WHERE module_id = ?').get(moduleId);
    propagateLessonDisclosureToProblems(moduleId, 'code', catalog, storage, now);
  }

  const resources = (mod.resourceKeys || []).map((k) => {
    const r = catalog.resourcesByKey.get(k);
    if (!r) return null;
    return { ...r, provenanceTag: classifyResourceProvenance(r) };
  }).filter(Boolean);

  let defaultTrace = null;
  if (authored?.traceKind === 'B08') defaultTrace = computeB08Trace([3, 5], 4);
  else if (authored?.traceKind === 'A01') defaultTrace = computeA01Trace([3, -2, 9]);
  else if (authored?.traceKind === 'A02') defaultTrace = computeA02Trace(3);
  else if (authored?.traceKind === 'A03') defaultTrace = computeA03Trace([8, 3, 7, 10]);
  else if (authored?.traceKind === 'A04') defaultTrace = computeA04Trace();

  const allowReferenceCode = Boolean(authored && (authorMode || revealReference || progress.highest_hint_level >= 4));
  const referenceCode = allowReferenceCode ? readCpp(authored.implementation.referenceFile) : null;
  const harnessCode = allowReferenceCode ? readCpp(authored.implementation.harnessFile) : null;

  const safeReadiness = authored
    ? authored.readinessQuestions.map((q) => ({
        id: q.id,
        prompt: q.prompt,
        type: q.type,
        options: q.options || null,
        repairModule: q.repairModule,
        ...(authorMode ? { expected: q.expected, repairHint: q.repairHint } : {})
      }))
    : [];

  const activeVariantKey = progress.exam_variant === 'alternate' ? 'alternate' : 'primary';
  const activeExamSpec = authored ? authored.exam[activeVariantKey] : null;
  const safeExam = authored
    ? {
        variant: activeVariantKey,
        primaryRetiredByAuthorMode: Boolean(progress.author_mode_exposed),
        prompt: activeExamSpec.prompt,
        requireFields: authored.exam.requireFields || [],
        // Even in author mode, never leak the alternate variant's answer key!
        ...(authorMode && activeVariantKey === 'primary'
          ? { expectedAnswer: activeExamSpec.expectedAnswer, authorKeyNote: activeExamSpec.authorKeyNote || '' }
          : authorMode
            ? { primaryKeyRetiredNote: `Primary key (${authored.exam.primary.expectedAnswer}) was viewed in Author Mode and retired as practice. Complete the Alternate Fresh Exam below for mastery credit.` }
            : {})
      }
    : null;

  const practiceTasks = (mod.practiceIds || []).map((pid) => {
    const p = catalog.problemsById.get(pid);
    return {
      id: p.id,
      platform: p.platform,
      externalId: p.externalId,
      title: p.title,
      url: p.url,
      series: p.series,
      role: p.role,
      exposedByCurriculum: p.exposedByCurriculum,
      objective: authorMode ? p.objective : null,
      spoilersHidden: !authorMode
    };
  });

  const poolSufficiency = engine ? engine.getModulePoolSufficiency(moduleId) : null;

  return {
    fairModeLocked: false,
    module: {
      id: mod.id,
      stage: mod.stage,
      title: mod.title,
      prerequisites: mod.prerequisites,
      study: mod.study,
      cfDiscoveryTag: mod.cfDiscoveryTag,
      practicalLab: mod.practicalLab
        ? {
            prompt: mod.practicalLab.prompt,
            variation: mod.practicalLab.variation,
            expected: authorMode ? mod.practicalLab.expected : null
          }
        : null,
      catalogStatus: mod.status,
      isAuthored: Boolean(authored),
      authoredStatus: authored ? authored.authoredStatus : 'specified_pending_production',
      lessonBlueprint: mod.lesson
    },
    resources,
    practiceTasks,
    poolSufficiency,
    authored: authored
      ? {
          verificationNote: authored.verificationNote,
          readinessQuestions: safeReadiness,
          intuition: {
            prompt: authored.intuition.prompt,
            predictionPrompt: authored.intuition.predictionPrompt,
            defaultInput: authored.intuition.defaultInput
          },
          theory: authored.theory,
          proof: authored.proof,
          traceKind: authored.traceKind,
          defaultTrace,
          implementation: {
            prompt: authored.implementation.prompt,
            scaffold: authored.implementation.scaffold,
            compileCommand: authored.implementation.compileCommand,
            sampleInput: authored.implementation.sampleInput,
            sampleOutput: authored.implementation.sampleOutput,
            referenceRevealed: allowReferenceCode,
            referenceCode,
            harnessCode
          },
          commonErrors: authored.commonErrors,
          hintsUnlockedCount: progress.highest_hint_level || 0,
          totalHints: authored.progressiveHints.length,
          unlockedHints: authored.progressiveHints.slice(0, authorMode ? authored.progressiveHints.length : (progress.highest_hint_level || 0)),
          variation: authored.variation,
          labRequirements: authored.labRequirements || null,
          exam: safeExam,
          reviewPlan: authored.reviewPlan || []
        }
      : null,
    progress: {
      ...progress,
      readiness_passed: Boolean(progress.readiness_passed),
      trace_verified: Boolean(progress.trace_verified),
      code_submitted: Boolean(progress.code_submitted),
      exam_passed: Boolean(progress.exam_passed),
      author_mode_exposed: Boolean(progress.author_mode_exposed),
      readiness_answers: safeJsonParse(progress.readiness_answers_json, {}),
      exam_rubric: safeJsonParse(progress.exam_rubric_json, {}),
      lab_completions: safeJsonParse(progress.lab_completions_json, [])
    }
  };
}

function classifyResourceProvenance(r) {
  const a = String(r.access || '').toLowerCase();
  const u = String(r.url || '').toLowerCase();
  if (a.includes('paid')) return 'Optional Paid Book';
  if (a.includes('editorial') || a.includes('solution')) return 'Editorial (Spoiler)';
  if (a.includes('free pdf') || u.includes('book.pdf')) return 'Free Textbook';
  if (a.includes('video') || u.includes('youtube') || u.includes('ocw.mit.edu')) return 'Lecture / Video';
  if (u.includes('cses.fi/problemset') || u.includes('atcoder.jp') || u.includes('codeforces.com/problemset')) return 'Official Judge';
  return 'Community Reference';
}

export function checkIntuitionPrediction(moduleId, prediction) {
  const authored = AUTHORED_MODULES[moduleId];
  if (!authored?.intuition?.predictionAnswer) {
    return { checked: true, correct: true, feedback: 'Prediction logged.' };
  }
  const got = String(prediction ?? '').trim().replaceAll(',', '');
  const exp = String(authored.intuition.predictionAnswer).trim();
  const correct = got === exp;
  return {
    checked: true,
    correct,
    feedback: correct
      ? 'Prediction matches! Proof and full trace are now unlocked.'
      : `Not quite (expected ${exp}). Review the intuition step carefully — proof and full trace are now unlocked so you can compare.`
  };
}

export function gradeReadinessCheck(moduleId, answers, storage, now = new Date().toISOString()) {
  const authored = AUTHORED_MODULES[moduleId];
  if (!authored) throw new Error(`Module "${moduleId}" does not have an authored readiness check yet.`);
  ensureProgressRow(storage, moduleId, now);

  const results = authored.readinessQuestions.map((q) => {
    const raw = String(answers?.[q.id] ?? '').trim();
    const ok = raw.toLowerCase() === q.expected.toLowerCase();
    return {
      id: q.id,
      correct: ok,
      repairModule: ok ? null : q.repairModule,
      repairHint: ok ? null : q.repairHint
    };
  });

  const allPassed = results.every((r) => r.correct);
  storage.db.prepare(
    `UPDATE module_progress
     SET readiness_passed = ?, readiness_answers_json = ?, status = CASE WHEN status = 'not_started' THEN 'learning' ELSE status END, updated_at = ?
     WHERE module_id = ?`
  ).run(allPassed ? 1 : 0, JSON.stringify(answers || {}), now, moduleId);

  return { passed: allPassed, results };
}

export function unlockLessonHint(moduleId, level, catalog, storage, now = new Date().toISOString()) {
  const authored = AUTHORED_MODULES[moduleId];
  if (!authored) throw new Error(`Module "${moduleId}" does not have authored hints yet.`);
  const clamped = Math.max(1, Math.min(authored.progressiveHints.length, Number(level)));
  ensureProgressRow(storage, moduleId, now);

  storage.db.prepare(
    `UPDATE module_progress
     SET highest_hint_level = MAX(highest_hint_level, ?), updated_at = ?
     WHERE module_id = ?`
  ).run(clamped, now, moduleId);

  // R01-04: Propagate hint/code disclosure to mapped module tasks so practice NEVER defaults to solo/fresh!
  const mapLvl = clamped >= 4 ? 'code' : `hint_${clamped}`;
  propagateLessonDisclosureToProblems(moduleId, mapLvl, catalog, storage, now);

  const row = storage.db.prepare('SELECT highest_hint_level FROM module_progress WHERE module_id = ?').get(moduleId);
  return {
    highestHintLevel: row.highest_hint_level,
    disclosedAssistance: mapLvl,
    unlockedHints: authored.progressiveHints.slice(0, row.highest_hint_level),
    referenceCode: row.highest_hint_level >= 4 ? readCpp(authored.implementation.referenceFile) : null,
    harnessCode: row.highest_hint_level >= 4 ? readCpp(authored.implementation.harnessFile) : null
  };
}

export function verifyLessonTrace(moduleId, payload, storage, now = new Date().toISOString()) {
  ensureProgressRow(storage, moduleId, now);

  const inputs = payload.inputs || {
    periods: payload.periods,
    target: payload.target,
    values: payload.values,
    n: payload.n,
    sizes: payload.sizes
  };

  const check = verifyTraceSubmission(moduleId, inputs, payload.rows);
  if (!check.valid) {
    return {
      verified: false,
      progressAwarded: false,
      firstMismatchStep: check.firstMismatchStep,
      error: check.reason
    };
  }

  storage.db.prepare(
    `UPDATE module_progress SET trace_verified = 1, updated_at = ? WHERE module_id = ?`
  ).run(now, moduleId);

  return {
    verified: true,
    progressAwarded: true,
    answer: check.answer,
    rowCount: check.rowCount
  };
}

/**
 * Record completion of a distinct practical lab exercise or delayed lab demonstration (R01-03).
 */
export function recordLabExercise(moduleId, { exerciseId, codeEvidence = '', testSummary = '' }, storage, engine, now = new Date().toISOString()) {
  const authored = AUTHORED_MODULES[moduleId];
  if (!authored?.labRequirements) {
    throw new Error(`Module "${moduleId}" does not define practical lab exercises.`);
  }
  const spec = authored.labRequirements.exercises.find((e) => e.id === exerciseId);
  if (!spec) throw new Error(`Unknown lab exercise "${exerciseId}" for ${moduleId}.`);
  if (String(codeEvidence).trim().length < 15 || String(testSummary).trim().length < 8) {
    throw new Error('Provide actual code/run evidence and test results to log a lab exercise.');
  }

  ensureProgressRow(storage, moduleId, now);
  const row = storage.db.prepare('SELECT lab_completions_json, first_qualifying_at FROM module_progress WHERE module_id = ?').get(moduleId);
  const completions = safeJsonParse(row.lab_completions_json, []);

  // Delayed lab demo MUST be at least 7 full days after prior qualifying lab/exam work!
  let delayedQualified = false;
  if (spec.isDelayedDemo) {
    const priorNormal = completions.filter((c) => !c.isDelayedDemo);
    if (priorNormal.length < authored.labRequirements.distinctExercisesNeeded) {
      return {
        recorded: false,
        error: `Complete ${authored.labRequirements.distinctExercisesNeeded} distinct lab exercises first before attempting the 7-day delayed demonstration.`
      };
    }
    const anchorIso = row.first_qualifying_at || priorNormal[0].completedAt;
    const daysElapsed = engine.calendarDaysBetween(anchorIso, now);
    if (daysElapsed < authored.labRequirements.delayedDemoDays) {
      return {
        recorded: false,
        error: `Delayed demonstration requires at least ${authored.labRequirements.delayedDemoDays} full calendar days since prior qualifying evidence (only ${daysElapsed} day(s) elapsed).`
      };
    }
    delayedQualified = true;
  }

  const filtered = completions.filter((c) => c.exerciseId !== exerciseId);
  filtered.push({
    exerciseId,
    isDelayedDemo: Boolean(spec.isDelayedDemo),
    delayedQualified,
    codeEvidence: String(codeEvidence).trim(),
    testSummary: String(testSummary).trim(),
    completedAt: now
  });

  const firstQual = row.first_qualifying_at || now;
  storage.db.prepare(
    `UPDATE module_progress SET lab_completions_json = ?, code_submitted = 1, first_qualifying_at = ?, updated_at = ? WHERE module_id = ?`
  ).run(JSON.stringify(filtered), firstQual, now, moduleId);

  const gate = engine.recomputeModuleGate(moduleId);
  return { recorded: true, exerciseId, delayedQualified, gate };
}

/**
 * R01-02: Honest Mastery Exam Grading.
 * - Starts unrated (rejects missing rubric selections!).
 * - Separates numerical correctness, required written/code evidence, and self-assessment.
 * - Blank proof/code NEVER grants code_submitted = 1 or mastery pass!
 * - Uses alternate exam variant automatically if Author Mode exposed the primary key!
 */
export function gradeMasteryExam(moduleId, payload, storage, engine, now = new Date().toISOString()) {
  const authored = AUTHORED_MODULES[moduleId];
  if (!authored) throw new Error(`Module "${moduleId}" does not have an authored mastery exam yet.`);
  ensureProgressRow(storage, moduleId, now);

  const row = storage.db.prepare('SELECT exam_variant, author_mode_exposed, first_qualifying_at FROM module_progress WHERE module_id = ?').get(moduleId);
  const variantKey = row.exam_variant === 'alternate' ? 'alternate' : 'primary';
  const examSpec = authored.exam[variantKey];

  const normalizedAns = String(payload.answer ?? '').trim().replace(/\s+/g, ' ');
  const numericalCorrect = examSpec.acceptedAnswers.some((a) => a.toLowerCase() === normalizedAns.toLowerCase());

  // 1. Validate required evidence fields (R01-02: blank proof/code NEVER gets credit!)
  const proofText = String(payload.proofText ?? '').trim();
  const complexityText = String(payload.complexityText ?? '').trim();
  const counterexampleText = String(payload.counterexampleText ?? '').trim();
  const delayedStartText = String(payload.delayedStartText ?? '').trim();
  const codeEvidence = String(payload.codeEvidence ?? payload.codeNotes ?? '').trim();

  const missingEvidence = [];
  const req = authored.exam.requireFields || [];
  if (req.includes('proofText') && proofText.length < 15) missingEvidence.push('written invariant / proof (at least 15 chars)');
  if (req.includes('complexityText') && complexityText.length < 6) missingEvidence.push('time and auxiliary space complexity');
  if (req.includes('counterexampleText') && counterexampleText.length < 10) missingEvidence.push('overflow or failure counterexample');
  if (req.includes('delayedStartText') && delayedStartText.length < 12) missingEvidence.push('B08 delayed-start adaptation');
  if (req.includes('codeEvidence') && codeEvidence.length < 15) missingEvidence.push('actual implementation snippet or external test/compile evidence');

  // 2. Validate that all 5 rubric items were explicitly rated (never pre-filled!)
  const dims = ['model', 'proof', 'complexity', 'implementation', 'debugging'];
  const rawRubric = payload.rubric || {};
  const unratedDims = dims.filter((d) => rawRubric[d] === undefined || rawRubric[d] === null || rawRubric[d] === '');

  if (missingEvidence.length > 0 || unratedDims.length > 0) {
    // Numerical feedback ONLY — do NOT set code_submitted = 1 and do NOT award exam pass!
    const repairItems = [
      ...missingEvidence.map((m) => `Supply ${m}`),
      ...unratedDims.map((d) => `Rate "${d}" explicitly (0–2)`)
    ];
    storage.db.prepare(
      `UPDATE module_progress SET status = CASE WHEN status = 'not_started' THEN 'learning' ELSE status END, updated_at = ? WHERE module_id = ?`
    ).run(now, moduleId);

    return {
      moduleId,
      variant: variantKey,
      numericalCorrect,
      evidenceComplete: missingEvidence.length === 0,
      rubricComplete: unratedDims.length === 0,
      missingEvidence,
      unratedDims,
      totalScore: null,
      maxScore: 10,
      passed: false,
      codeCredited: false,
      gate: engine.recomputeModuleGate(moduleId),
      feedback: numericalCorrect
        ? `Numerical answer is correct, but mastery credit requires complete evidence and explicit self-assessment. Missing: ${repairItems.join('; ')}.`
        : `Numerical answer is incorrect and required evidence is incomplete (${repairItems.join('; ')}). Review the derivation and counterexamples before retrying.`
    };
  }

  const clamp2 = (v) => Math.max(0, Math.min(2, Math.floor(Number(v))));
  const scoredRubric = {
    model: numericalCorrect ? clamp2(rawRubric.model) : 0,
    proof: clamp2(rawRubric.proof),
    complexity: clamp2(rawRubric.complexity),
    implementation: clamp2(rawRubric.implementation),
    debugging: clamp2(rawRubric.debugging)
  };
  const totalScore = Object.values(scoredRubric).reduce((a, b) => a + b, 0);

  const passed =
    numericalCorrect &&
    totalScore >= 8 &&
    scoredRubric.model === 2 &&
    scoredRubric.proof === 2 &&
    scoredRubric.implementation === 2;

  const firstQual = passed ? (row.first_qualifying_at || now) : row.first_qualifying_at;

  storage.db.prepare(
    `UPDATE module_progress
     SET exam_score = ?, exam_rubric_json = ?, exam_passed = ?, code_submitted = 1,
         first_qualifying_at = ?,
         notes = ?,
         status = CASE WHEN ? = 1 THEN status ELSE 'due_for_repair' END,
         updated_at = ?
     WHERE module_id = ?`
  ).run(
    totalScore,
    JSON.stringify({
      variant: variantKey,
      ...scoredRubric,
      numericalCorrect,
      proofText,
      complexityText,
      counterexampleText,
      delayedStartText,
      codeEvidence
    }),
    passed ? 1 : 0,
    firstQual,
    codeEvidence,
    passed ? 1 : 0,
    now,
    moduleId
  );

  const gate = engine.recomputeModuleGate(moduleId);

  return {
    moduleId,
    variant: variantKey,
    numericalCorrect,
    evidenceComplete: true,
    rubricComplete: true,
    rubric: scoredRubric,
    totalScore,
    maxScore: 10,
    passed,
    codeCredited: true,
    gate,
    feedback: !numericalCorrect
      ? 'Numerical answer is incorrect — wrong answers cannot award mastery credit. Repair the predicate/bounds and retry.'
      : passed
        ? `Mastery exam passed (${totalScore}/10, variant: ${variantKey}). Module status: ${gate.statusLabel}.`
        : `Score ${totalScore}/10 did not meet the 8/10 gate with full model, proof, and implementation credit. Targeted repair scheduled.`
  };
}

export { computeB08Trace, computeDelayedB08Trace, computeA01Trace, computeA02Trace, computeA03Trace, computeA04Trace };
