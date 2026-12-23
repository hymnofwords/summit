#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Is "enough in time" a check that flips once? Courier piles: count flips of the check over every speed.
// Two decoys for comparison: "exactly H hours" and "the hours are an even number".
int main() {
    mt19937_64 rng(2024);
    int cases = 3000, usable = 0, exactFlips = 0, evenFlips = 0, maxFlipsUsable = 0, minFlipsUsable = 99;
    long long speedsChecked = 0;
    for (int t = 0; t < cases; ++t) {
        int n = 1 + rng() % 8;
        vector<ll> p(n);
        for (auto& v : p) v = 1 + rng() % 60;
        ll H = n + rng() % 80, top = *max_element(p.begin(), p.end());
        auto hours = [&](ll s) { ll h = 0; for (ll v : p) h += (v + s - 1) / s; return h; };
        int flips = 0, flipsExact = 0, flipsEven = 0;
        for (ll s = 2; s <= top + 3; ++s) {
            flips += (hours(s) <= H) != (hours(s - 1) <= H);
            flipsExact += (hours(s) == H) != (hours(s - 1) == H);
            flipsEven += (hours(s) % 2 == 0) != (hours(s - 1) % 2 == 0);
            ++speedsChecked;
        }
        if (hours(1) > H) {                                     // speed 1 too slow: the check must flip somewhere
            ++usable; maxFlipsUsable = max(maxFlipsUsable, flips); minFlipsUsable = min(minFlipsUsable, flips); }
        exactFlips += flipsExact;
        evenFlips += flipsEven;
    }
    printf("%d random courier instances, %lld speed values examined in total\n", cases, speedsChecked);
    printf("check \"finishes within H hours\": in the %d instances where speed 1 is too slow, it flips between %d and %d time(s) per instance\n", usable, minFlipsUsable, maxFlipsUsable);
    printf("decoy \"takes exactly H hours\": %.1f flips per instance on average\n", exactFlips / (double)cases);
    printf("decoy \"hours is even\": %.1f flips per instance on average\n", evenFlips / (double)cases);
}
