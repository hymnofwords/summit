#include <bits/stdc++.h>
using namespace std;
static size_t requested = 0;
void* operator new(size_t n) { requested += n; void* p = malloc(n); if (!p) throw bad_alloc(); return p; }
void operator delete(void* p) noexcept { free(p); }
void operator delete(void* p, size_t) noexcept { free(p); }
struct Loose { char a; int b; char c; };
struct Tight { int b; char a; char c; };

int main() {
    cout << "| what | elements | bytes requested | bytes per element |\n|---|---:|---:|---:|\n";
    auto row = [](const string& name, size_t count, auto build) {
        requested = 0;
        { auto keep = build(); asm volatile("" : : "r"(&keep) : "memory"); }   // the asm stops the optimiser from dropping the unused allocation
        cout << "| " << name << " | " << count << " | " << requested << " | " << fixed << setprecision(3) << (double)requested / (double)count << " |\n";
    };
    const size_t N = 1000000;
    row("`vector<int>`", N, [&] { return vector<int>(N); });
    row("`vector<long long>`", N, [&] { return vector<long long>(N); });
    row("`vector<bool>`", N, [&] { return vector<bool>(N); });
    row("`vector<Loose>`, 12 bytes each", N, [&] { return vector<Loose>(N); });
    row("`vector<Tight>`, 8 bytes each", N, [&] { return vector<Tight>(N); });
    row("1000 rows of 1000 ints (`vector<vector<int>>`)", N, [&] { vector<vector<int>> g(1000); for (auto& r : g) r.resize(1000); return g; });
    row("one flat `vector<int>` of 1000 x 1000", N, [&] { return vector<int>(1000 * 1000); });
    row("`set<int>` with 10^6 numbers", N, [&] { set<int> s; for (int i = 0; i < (int)N; ++i) s.insert(i); return s; });
    row("10^6 separate one-number vectors", N, [&] { vector<vector<int>> g(N); for (auto& r : g) r.resize(1); return g; });
    row("5000 x 5000 grid of `int`", 25000000, [&] { return vector<int>(25000000); });
    row("5000 x 5000 grid of `char`", 25000000, [&] { return vector<char>(25000000); });
    row("5000 x 5000 grid of `vector<bool>` bits", 25000000, [&] { return vector<bool>(25000000); });
}
