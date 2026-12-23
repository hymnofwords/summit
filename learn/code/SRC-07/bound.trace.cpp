#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
// Largest group of mutual friends among 6 people, with the bound "size + candidates <= best". Every call is logged.
int best = 0, step = 0;
string notes;
ull adj[6];
string set_(ull m) { string s = "{"; for (int i = 0; i < 6; ++i) if (m >> i & 1) s += (s.size() > 1 ? "," : "") + to_string(i); return s + "}"; }
void grow(ull group, ull cand, int size) {
    best = max(best, size);
    printf("| %d | %s | %s | %d | ", ++step, set_(group).c_str(), set_(cand).c_str(), best);
    if (size + __builtin_popcountll(cand) <= best && cand) { printf("cut: %d + %d <= %d |\n", size, __builtin_popcountll(cand), best); return; }
    if (!cand) { printf("no candidates left |\n"); return; }
    printf("go on |\n");
    while (cand) {
        if (size + __builtin_popcountll(cand) <= best) { notes += "Back in the call with group " + set_(group) + ": the candidates " + set_(cand) + " give " + to_string(size) + " + " + to_string(__builtin_popcountll(cand)) + " <= " + to_string(best) + ", so the loop stops and the other branches are never tried.\n"; return; }
        int v = __builtin_ctzll(cand);
        cand &= cand - 1;
        grow(group | 1ULL << v, cand & adj[v], size + 1);
    }
}
int main() {
    int e[][2] = {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 5}, {2, 5}};
    for (auto& p : e) { adj[p[0]] |= 1ULL << p[1]; adj[p[1]] |= 1ULL << p[0]; }
    printf("friendships: 0-1 0-2 0-3 1-2 1-3 2-3 3-4 4-5 2-5\n\n");
    printf("| call | group | candidates | best so far | decision |\n|---:|:---:|:---:|---:|---|\n");
    grow(0, 63, 0);
    printf("\n%s\nlargest group: %d people\n", notes.c_str(), best);
}
