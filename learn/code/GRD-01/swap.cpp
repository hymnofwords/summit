// GRD-01.06: the swap argument. Take any order, swap two neighbours that are out of the greedy order, and see what happens.
#include <bits/stdc++.h>
using namespace std;

struct Job { long long time, weight; };

// [region swap-effect]
// Two jobs P then Q, starting at time `start`. Cost = weight * finish time, summed.
// Swapping them changes only these two terms: everything before and after them finishes at the same times.
long long costPQ(long long start, const Job& p, const Job& q) {
    return p.weight * (start + p.time) + q.weight * (start + p.time + q.time);
}

// P before Q costs  w_p (s + t_p) + w_q (s + t_p + t_q).   Q before P costs  w_q (s + t_q) + w_p (s + t_q + t_p).
// (Q then P) minus (P then Q) is  w_p * t_q  -  w_q * t_p.  So P first is at least as good exactly when  t_p * w_q <= t_q * w_p,
// which is the same as  t_p / w_p <= t_q / w_q.
bool pFirstIsAtLeastAsGood(const Job& p, const Job& q) { return p.time * q.weight <= q.time * p.weight; }
// [endregion]

int main() {
    Job p = {2, 3}, q = {6, 2};
    cout << "start at time 10; P = (time 2, weight 3), Q = (time 6, weight 2)\n\n| order | P finishes | Q finishes | cost |\n|---|---:|---:|---:|\n";
    cout << "| P then Q | " << 10 + p.time << " | " << 10 + p.time + q.time << " | " << costPQ(10, p, q) << " |\n";
    cout << "| Q then P | " << 10 + p.time + q.time << " | " << 10 + q.time << " | " << costPQ(10, q, p) << " |\n\n";
    assert(costPQ(10, q, p) - costPQ(10, p, q) == p.weight * q.time - q.weight * p.time);       // the formula above

    mt19937 rng(17);
    int rightIdeaImproves = 0, rightIdeaWorsens = 0, wrongIdeaImproves = 0, wrongIdeaWorsens = 0;
    for (int t = 0; t < 20000; ++t) {
        Job a = {(long long)(1 + rng() % 9), (long long)(1 + rng() % 9)}, b = {(long long)(1 + rng() % 9), (long long)(1 + rng() % 9)};
        long long start = rng() % 20;
        bool aFirstOk = pFirstIsAtLeastAsGood(a, b);
        long long ab = costPQ(start, a, b), ba = costPQ(start, b, a);
        assert((ab <= ba) == aFirstOk);
        // A neighbour pair that is OUT of the time/weight order (b should go first). Swap it into order.
        if (!aFirstOk) { if (ba < ab) ++rightIdeaImproves; else if (ba > ab) ++rightIdeaWorsens; }
        // The wrong idea: always put the longer job first.
        if (a.time < b.time) { if (ba < ab) ++wrongIdeaImproves; else if (ba > ab) ++wrongIdeaWorsens; }
    }
    cout << "| a swap that follows the rule (time/weight) | pairs where it lowers the cost | pairs where it raises the cost |\n|---|---:|---:|\n";
    cout << "| out-of-order neighbours put in order | " << rightIdeaImproves << " | " << rightIdeaWorsens << " |\n";
    cout << "| shorter-first swapped to longer-first | " << wrongIdeaImproves << " | " << wrongIdeaWorsens << " |\n";
    assert(rightIdeaWorsens == 0 && wrongIdeaWorsens > 0);
    cout << "\nin 20000 random pairs, fixing an out-of-order pair never made the cost worse\n";
}
