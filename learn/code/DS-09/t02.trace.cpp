#include "trace.hpp"
#include "lazy_sum.hpp"
static void table(const RangeAddSum& s) {
    std::cout << "| Node | Covers | sum | pend |\n|---|---|---|---|\n";
    level_order(8, [&](int k, int lo, int hi) {
        std::cout << "| " << k << " | " << range(lo, hi) << " | " << s.sum[k] << " | " << s.pend[k] << " |\n";
    });
}
static long long walk(RangeAddSum& s, int k, int lo, int hi, int l, int r) {
    std::cout << "| " << k << " | " << range(lo, hi) << " | ";
    if (r < lo || hi < l) { std::cout << "outside: give 0 |\n"; return 0; }
    if (l <= lo && hi <= r) { std::cout << "inside: give " << s.sum[k] << " |\n"; return s.sum[k]; }
    int mid = lo + (hi - lo) / 2;
    if (s.pend[k] != 0) std::cout << "partial: push +" << s.pend[k] << " to nodes " << 2 * k << " and " << 2 * k + 1 << " |\n";
    else std::cout << "partial: nothing waiting, go down |\n";
    s.push(k, lo, mid, hi);
    long long a = walk(s, 2 * k, lo, mid, l, r);
    long long b = walk(s, 2 * k + 1, mid + 1, hi, l, r);
    return a + b;
}
int main() {
    RangeAddSum s(office);
    s.add(2, 6, 5);
    std::cout << "After add(2, 6, 5):\n\n";
    table(s);
    std::cout << "\nThe walk for query(3, 4):\n\n| Node | Covers | What happens |\n|---|---|---|\n";
    long long got = walk(s, 1, 0, 7, 3, 4);
    std::cout << "\nThe query returns " << got << ".\n\nAfter the query:\n\n";
    table(s);
}
