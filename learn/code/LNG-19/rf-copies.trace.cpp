#include <bits/stdc++.h>
using namespace std;
struct Probe {
    static inline int copies = 0;
    int id;
    explicit Probe(int i) : id(i) {}
    Probe(const Probe& o) : id(o.id) { ++copies; }
    Probe(Probe&& o) noexcept : id(o.id) {}
    Probe& operator=(const Probe&) = default;
};
int main() {
    vector<Probe> v;
    v.reserve(4);
    for (int i = 0; i < 4; ++i) v.emplace_back(i);
    map<int, Probe> m;
    for (int i = 0; i < 4; ++i) m.emplace(i, Probe(i));
    cout << "| loop header | copies made over 4 elements |\n|---|---:|\n";
    auto row = [&](const char* what) { cout << "| `" << what << "` | " << Probe::copies << " |\n"; Probe::copies = 0; };
    Probe::copies = 0;
    for (auto p : v) (void)p;
    row("for (auto p : v)");
    for (auto& p : v) (void)p;
    row("for (auto& p : v)");
    for (const auto& p : v) (void)p;
    row("for (const auto& p : v)");
    for (auto kv : m) (void)kv;
    row("for (auto kv : m)   // map of Probe");
    for (const auto& kv : m) (void)kv;
    row("for (const auto& kv : m)");
    for (const auto& [k, p] : m) { (void)k; (void)p; }
    row("for (const auto& [k, p] : m)");
}
