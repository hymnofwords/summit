#include <bits/stdc++.h>
using namespace std;
struct Probe {
    static inline int built = 0, copied = 0, moved = 0;
    string tag;
    Probe(int a, int b) : tag(to_string(a) + "," + to_string(b)) { ++built; }
    Probe(const Probe& o) : tag(o.tag) { ++copied; }
    Probe(Probe&& o) noexcept : tag(std::move(o.tag)) { ++moved; }
    static void reset() { built = copied = moved = 0; }
};
int main() {
    cout << "| call | built from (a, b) | copied | moved |\n|---|---:|---:|---:|\n";
    auto row = [&](const string& what) {
        cout << "| `" << what << "` | " << Probe::built << " | " << Probe::copied << " | " << Probe::moved << " |\n";
        Probe::reset();
    };
    { vector<Probe> v; v.reserve(4); Probe::reset(); v.push_back(Probe(1, 2)); row("v.push_back(Probe(1, 2))"); }
    { vector<Probe> v; v.reserve(4); Probe::reset(); v.emplace_back(1, 2); row("v.emplace_back(1, 2)"); }
    { vector<Probe> v; v.reserve(4); Probe p(1, 2); Probe::reset(); v.push_back(p); row("v.push_back(p)  with p an existing Probe"); }
    { vector<Probe> v; v.reserve(4); Probe p(1, 2); Probe::reset(); v.push_back(std::move(p)); row("v.push_back(std::move(p))"); }
    { vector<Probe> v; Probe::reset(); for (int i = 0; i < 3; ++i) v.emplace_back(i, i); row("three emplace_back, no reserve"); }
    { map<int, Probe> m; Probe::reset(); m.emplace(1, Probe(1, 2)); row("m.emplace(1, Probe(1, 2))"); }
    { map<int, Probe> m; Probe::reset(); m.try_emplace(1, 1, 2); row("m.try_emplace(1, 1, 2)"); }
    { map<int, Probe> m; m.try_emplace(1, 1, 2); Probe::reset(); m.try_emplace(1, 3, 4); row("m.try_emplace(1, 3, 4)  key already there"); }
    { map<int, Probe> m; m.try_emplace(1, 1, 2); Probe::reset(); m.emplace(1, Probe(3, 4)); row("m.emplace(1, Probe(3, 4))  key already there"); }
}
