#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Six ways to write the search for the first x in [lo, hi] with x >= cut. Which ones survive 20000 random cases?
// A loop that runs more than 200 steps counts as stuck.
enum Result { RIGHT, WRONG, STUCK };

int main() {
    mt19937_64 rng(77);
    const char* names[6] = {
        "A  two markers on a no and a yes: while (hi - lo > 1), mid = lo + (hi - lo) / 2",
        "B  while (lo < hi), mid = (lo + hi) / 2, yes: hi = mid, no: lo = mid + 1",
        "C  while (lo <= hi), yes: hi = mid - 1, no: lo = mid + 1, answer lo",
        "D  while (lo < hi), mid = (lo + hi) / 2, yes: hi = mid, no: lo = mid",
        "E  while (lo <= hi), yes: hi = mid - 1, no: lo = mid + 1, answer hi",
        "F  while (lo < hi), mid = (lo + hi + 1) / 2, yes: hi = mid, no: lo = mid + 1"};
    int count[6][3] = {};
    for (int t = 0; t < 20000; ++t) {
        ll lo0 = (ll)(rng() % 10), len = 1 + rng() % 40, hi0 = lo0 + len;
        ll cut = lo0 + (ll)(rng() % (len + 1));          // the answer, somewhere in [lo0, hi0]
        auto ok = [&](ll x) { return x >= cut; };
        for (int v = 0; v < 6; ++v) {
            ll lo = lo0, hi = hi0, answer = -999;
            int steps = 0;
            bool stuck = false;
            if (v == 0) { lo = lo0 - 1; while (hi - lo > 1) { if (++steps > 200) { stuck = true; break; } ll mid = lo + (hi - lo) / 2; (ok(mid) ? hi : lo) = mid; } answer = hi; }
            if (v == 1) { while (lo < hi) { if (++steps > 200) { stuck = true; break; } ll mid = (lo + hi) / 2; if (ok(mid)) hi = mid; else lo = mid + 1; } answer = lo; }
            if (v == 2) { while (lo <= hi) { if (++steps > 200) { stuck = true; break; } ll mid = (lo + hi) / 2; if (ok(mid)) hi = mid - 1; else lo = mid + 1; } answer = lo; }
            if (v == 3) { while (lo < hi) { if (++steps > 200) { stuck = true; break; } ll mid = (lo + hi) / 2; if (ok(mid)) hi = mid; else lo = mid; } answer = lo; }
            if (v == 4) { while (lo <= hi) { if (++steps > 200) { stuck = true; break; } ll mid = (lo + hi) / 2; if (ok(mid)) hi = mid - 1; else lo = mid + 1; } answer = hi; }
            if (v == 5) { while (lo < hi) { if (++steps > 200) { stuck = true; break; } ll mid = (lo + hi + 1) / 2; if (ok(mid)) hi = mid; else lo = mid + 1; } answer = lo; }
            Result r = stuck ? STUCK : (answer == cut ? RIGHT : WRONG);
            ++count[v][r];
        }
    }
    printf("| loop shape | right | wrong answer | stuck |\n|---|---:|---:|---:|\n");
    for (int v = 0; v < 6; ++v) printf("| %s | %d | %d | %d |\n", names[v], count[v][RIGHT], count[v][WRONG], count[v][STUCK]);
}
