// Prints the traces for DS-08.01 on the sales of 8 days: the node table after build,
// the visits of sum(2, 6), and the path of set(3, 6). The input names the part to print.
#include <iostream>
#include <string>
#include <vector>
std::vector<long long> a = {4, 7, 2, 9, 5, 1, 8, 3};
std::vector<long long> node(32);
std::vector<std::pair<int, int>> range(32, {-1, -1});
void build(int k, int lo, int hi) {
    range[k] = {lo, hi};
    if (lo == hi) { node[k] = a[lo]; return; }
    int mid = lo + (hi - lo) / 2;
    build(2 * k, lo, mid); build(2 * k + 1, mid + 1, hi);
    node[k] = node[2 * k] + node[2 * k + 1];
}
std::string rng(int k) { return "[" + std::to_string(range[k].first) + ", " + std::to_string(range[k].second) + "]"; }
int visits = 0;
long long query(int k, int lo, int hi, int l, int r, int depth) {
    visits++;
    std::string pad = std::to_string(depth);
    if (r < lo || hi < l) { std::cout << "| " << visits << " | " << pad << " | " << k << " | " << rng(k) << " | outside | 0 |\n"; return 0; }
    if (l <= lo && hi <= r) { std::cout << "| " << visits << " | " << pad << " | " << k << " | " << rng(k) << " | inside: use the total | " << node[k] << " |\n"; return node[k]; }
    std::cout << "| " << visits << " | " << pad << " | " << k << " | " << rng(k) << " | partly: ask both children | (sum of the two below) |\n";
    int mid = lo + (hi - lo) / 2;
    return query(2 * k, lo, mid, l, r, depth + 1) + query(2 * k + 1, mid + 1, hi, l, r, depth + 1);
}
void update(int k, int lo, int hi, int i, long long v) {
    if (lo == hi) { long long old = node[k]; node[k] = v; std::cout << "| " << k << " | " << rng(k) << " | " << old << " | " << v << " | the leaf for index " << i << " |\n"; return; }
    int mid = lo + (hi - lo) / 2;
    if (i <= mid) update(2 * k, lo, mid, i, v); else update(2 * k + 1, mid + 1, hi, i, v);
    long long old = node[k];
    node[k] = node[2 * k] + node[2 * k + 1];
    std::cout << "| " << k << " | " << rng(k) << " | " << old << " | " << node[k] << " | " << node[2 * k] << " + " << node[2 * k + 1] << " |\n";
}
int main() {
    std::string part;
    std::cin >> part;                     // which trace to print: build, query or update
    build(1, 0, 7);
    if (part == "build") {
        std::cout << "| Node k | Covers a[lo..hi] | Children | Stored total |\n|---:|---|---|---:|\n";
        for (int k = 1; k < 16; k++)
            std::cout << "| " << k << " | " << rng(k) << " | " << (k < 8 ? std::to_string(2 * k) + " and " + std::to_string(2 * k + 1) : std::string("none: a leaf")) << " | " << node[k] << " |\n";
    } else if (part == "query") {
        std::cout << "| Visit | Depth | Node k | Covers | Case | Returns |\n|---:|---:|---:|---|---|---:|\n";
        long long s = query(1, 0, 7, 2, 6, 0);
        std::cout << "\nsum(2, 6) = " << s << ", found with " << visits << " visits. Check: 2 + 9 + 5 + 1 + 8 = " << 2 + 9 + 5 + 1 + 8 << ".\n";
    } else {
        std::cout << "| Node k | Covers | Old total | New total | How |\n|---:|---|---:|---:|---|\n";
        update(1, 0, 7, 3, 6);
        std::cout << "\nAfter set(3, 6) the array is";
        for (int i = 0; i < 8; i++) std::cout << ' ' << node[8 + i];
        std::cout << ", and the root total is " << node[1] << ".\n";
    }
}
