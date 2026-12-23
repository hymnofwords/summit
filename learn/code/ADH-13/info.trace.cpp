// How few spring-scale weighings name every fake among n coins?
#include <bits/stdc++.h>
using namespace std;

// Weighing a set of coins (a bit mask) replies with the number of fakes in it.
bool solvable(const vector<int>& worlds, int left, int n, map<pair<vector<int>, int>, bool>& memo) {
    if (worlds.size() <= 1) return true;
    if (left == 0) return false;
    double reach = 1;
    for (int i = 0; i < left; ++i) reach *= n + 1;           // at most n + 1 replies per weighing
    if (worlds.size() > reach) return false;
    auto [it, fresh] = memo.try_emplace({worlds, left}, false);
    if (!fresh) return it->second;
    for (int set = 1; set < (1 << n); ++set) {
        vector<vector<int>> part(n + 1);
        for (int w : worlds) part[__builtin_popcount(w & set)].push_back(w);
        bool ok = true;
        for (auto& p : part) {
            if (p.size() == worlds.size()) { ok = false; break; }   // a useless weighing
            if (!solvable(p, left - 1, n, memo)) { ok = false; break; }
        }
        if (ok) return it->second = true;
    }
    return false;
}
// Fixed weighings, chosen before any reply: do all 2^n patterns give different reply lists?
bool fixedWorks(int n, int k) {
    vector<int> sets(k);
    function<bool(int, int)> pick = [&](int at, int from) {
        if (at == k) {
            set<vector<int>> seen;
            for (int w = 0; w < (1 << n); ++w) {
                vector<int> r;
                for (int s : sets) r.push_back(__builtin_popcount(w & s));
                if (!seen.insert(r).second) return false;
            }
            return true;
        }
        for (int s = from; s < (1 << n); ++s) {
            sets[at] = s;
            if (pick(at + 1, s + 1)) return true;
        }
        return false;
    };
    return pick(0, 1);
}

int main() {
    cout << "| coins | patterns | counting bound | best adaptive | best fixed in advance |\n|---|---|---|---|---|\n";
    for (int n = 1; n <= 5; ++n) {
        int bound = 0;
        for (double reach = 1; reach < (1 << n); reach *= n + 1) ++bound;
        vector<int> worlds(1 << n);
        iota(worlds.begin(), worlds.end(), 0);
        map<pair<vector<int>, int>, bool> memo;
        int adaptive = 0;
        while (!solvable(worlds, adaptive, n, memo)) ++adaptive;
        int fixed = 1;
        while (!fixedWorks(n, fixed)) ++fixed;
        cout << "| " << n << " | " << (1 << n) << " | " << bound << " | " << adaptive << " | " << fixed << " |\n";
    }
    // The three weighings used by the program, on all 16 patterns.
    cout << "\n| fakes (coins 1234) | {1,2} | {1,3} | {2,3,4} |\n|---|---|---|---|\n";
    for (int w = 0; w < 16; ++w) {
        string s;
        for (int i = 0; i < 4; ++i) s += w >> i & 1 ? '1' : '0';
        cout << "| " << s << " | " << __builtin_popcount(w & 0b0011) << " | " << __builtin_popcount(w & 0b0101) << " | " << __builtin_popcount(w & 0b1110) << " |\n";
    }
}
