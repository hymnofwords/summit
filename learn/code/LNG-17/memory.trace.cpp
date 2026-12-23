#include <bits/stdc++.h>
using namespace std;

static size_t bytes = 0;
void* operator new(size_t n) { bytes += n; void* p = malloc(n); if (!p) throw bad_alloc(); return p; }
void operator delete(void* p) noexcept { free(p); }
void operator delete(void* p, size_t) noexcept { free(p); }

int main() {
    const int n = 100000;
    cout << "| container of " << n << " numbers | bytes requested | per number |\n|---|---:|---:|\n";
    auto row = [&](const char* name, auto build) {
        bytes = 0;
        auto c = build();
        cout << "| " << name << " | " << bytes << " | " << bytes / n << " |\n";
        return c.size();
    };
    row("`vector` (reserved)", [&] { vector<int> v; v.reserve(n); for (int i = 0; i < n; ++i) v.push_back(i); return v; });
    row("`set`", [&] { set<int> s; for (int i = 0; i < n; ++i) s.insert(i); return s; });
    row("`unordered_set`", [&] { unordered_set<int> s; for (int i = 0; i < n; ++i) s.insert(i); return s; });
    row("`map`", [&] { map<int, int> m; for (int i = 0; i < n; ++i) m[i] = i; return m; });
    row("`deque`", [&] { deque<int> d; for (int i = 0; i < n; ++i) d.push_back(i); return d; });
}
