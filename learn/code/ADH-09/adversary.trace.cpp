#include <bits/stdc++.h>
using namespace std;

// [region adversary]
// A judge that has not chosen its number. It keeps every number that fits its replies and keeps the bigger side.
struct Adversary {
    int lo, hi;
    char ask(int x) {
        int below = max(0, min(x, hi + 1) - lo), above = max(0, hi - max(x, lo - 1));
        if (below == 0 && above == 0) return '=';
        if (below >= above) { hi = x - 1; return '<'; }      // "your number is too big"
        lo = x + 1; return '>';
    }
};
// [endregion]
int main() {
    printf("A secret from 1 to 20 that the judge has not chosen yet. You ask `? x` and read `<` (secret below x), `>` or `=`.\n\n");
    printf("| question | your x | judge says | numbers still possible |\n|---:|---:|---|---|\n");
    Adversary a{1, 20};
    int q = 0;
    while (true) {
        int mid = (a.lo + a.hi) / 2;
        int lo = a.lo, hi = a.hi;
        char r = a.ask(mid);
        ++q;
        if (r == '=') { printf("| %d | %d | `=` | only %d |\n", q, mid, mid); break; }
        printf("| %d | %d | `%c` | %d..%d (%d left, was %d) |\n", q, mid, r, a.lo, a.hi, a.hi - a.lo + 1, hi - lo + 1);
    }
    printf("\nHalving used %d questions, and floor(log2 20) + 1 = 5.\n\n", q);
    printf("Worst case over strategies that ask at a fixed fraction of the range, against the same judge:\n\n");
    printf("| ask at | n = 20 | n = 1000 | n = 1000000 |\n|---|---:|---:|---:|\n");
    for (int percent : {50, 33, 10, 0}) {
        printf("| %s |", percent == 0 ? "the lowest number left" : (to_string(percent) + "% of the range").c_str());
        for (int n : {20, 1000, 1000000}) {
            Adversary b{1, n};
            long long count = 0;
            while (true) {
                int x = b.lo + static_cast<int>(1LL * (b.hi - b.lo) * percent / 100);
                ++count;
                if (b.ask(x) == '=') break;
            }
            printf(" %lld |", count);
        }
        puts("");
    }
    printf("\nRandom guesses against a judge that fixed its number first, and against the judge that had not (n = 1000, 2000 games).\n\n");
    printf("| judge | average questions | worst seen |\n|---|---:|---:|\n");
    mt19937 rng(7);
    for (int adaptive = 0; adaptive < 2; ++adaptive) {
        long long total = 0, worst = 0;
        for (int game = 0; game < 2000; ++game) {
            int secret = 1 + rng() % 1000, lo = 1, hi = 1000, c = 0;
            Adversary b{1, 1000};
            while (true) {
                int x = lo + rng() % (hi - lo + 1);
                ++c;
                char r = adaptive ? b.ask(x) : (secret < x ? '<' : secret > x ? '>' : '=');
                if (r == '=') break;
                if (r == '<') hi = x - 1; else lo = x + 1;
            }
            total += c; worst = max<long long>(worst, c);
        }
        printf("| %s | %.2f | %lld |\n", adaptive ? "still deciding" : "number fixed first", total / 2000.0, worst);
    }
}
