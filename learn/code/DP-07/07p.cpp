#include <cstdint>
#include <iostream>
#include <unordered_map>
// [region hash]
// Pack two small numbers into one key, and scramble it so chosen inputs cannot pile up.
struct Scramble {
    std::size_t operator()(std::uint64_t x) const {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return static_cast<std::size_t>(x ^ (x >> 31));
    }
};
std::uint64_t key(int item, int room) {                // both are at least 0 and below 2^32
    return (static_cast<std::uint64_t>(item) << 32) | static_cast<std::uint32_t>(room);
}
using Memo = std::unordered_map<std::uint64_t, long long, Scramble>;
// [endregion]
int main() {
    Memo memo;
    memo[key(1, 2)] = 3;
    memo[key(2, 1)] = 4;
    std::cout << memo.size() << ' ' << memo[key(1, 2)] << ' ' << memo[key(2, 1)] << '\n';
}
