// Always cover the first empty cell. Remember filled patterns that led nowhere.
#include <cstdint>
#include <iostream>
#include <unordered_set>
int n;
std::unordered_set<std::uint64_t> dead;
bool go(std::uint64_t filled, std::uint64_t full) {
    if (filled == full) return true;
    if (dead.count(filled)) return false;
    int i = 0;
    while (filled >> i & 1) ++i;
    int r = i / n, c = i % n;
    if (c + 2 < n) {
        std::uint64_t m = 7ULL << i;
        if (!(filled & m) && go(filled | m, full)) return true;
    }
    if (r + 2 < n) {
        std::uint64_t m = (1ULL << i) | (1ULL << (i + n)) | (1ULL << (i + 2 * n));
        if (!(filled & m) && go(filled | m, full)) return true;
    }
    dead.insert(filled);
    return false;
}
int main() {
    int r, c;
    std::cin >> n >> r >> c;
    std::uint64_t full = n * n == 64 ? ~0ULL : (1ULL << (n * n)) - 1;
    std::cout << (go(1ULL << (r * n + c), full) ? "YES" : "NO") << '\n';
}
