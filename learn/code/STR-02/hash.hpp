#pragma once
#include <algorithm>
#include <cstdint>
#include <random>
#include <string>
#include <vector>

// [region hasher]
// PrefixHash h(s); h.get(l, len) is the hash of s.substr(l, len), in O(1).
struct PrefixHash {
    static constexpr std::uint64_t M = (1ULL << 61) - 1;   // a prime

    static std::uint64_t mul(std::uint64_t a, std::uint64_t b) {
        __uint128_t wide = static_cast<__uint128_t>(a) * b;
        std::uint64_t sum = static_cast<std::uint64_t>(wide & M) +
                            static_cast<std::uint64_t>(wide >> 61);
        return sum >= M ? sum - M : sum;
    }
    // One random base per run, shared by every string, so hashes can be compared.
    static std::uint64_t base() {
        static const std::uint64_t b = [] {
            std::random_device device;
            std::mt19937_64 rng((static_cast<std::uint64_t>(device()) << 32) ^ device());
            return std::uniform_int_distribution<std::uint64_t>(1000, M - 1000)(rng);
        }();
        return b;
    }

    std::vector<std::uint64_t> pre, pw;   // pre[i] = hash of the first i characters

    explicit PrefixHash(const std::string& s) : pre(s.size() + 1, 0), pw(s.size() + 1, 1) {
        for (std::size_t i = 0; i < s.size(); ++i) {
            pw[i + 1] = mul(pw[i], base());
            pre[i + 1] = (mul(pre[i], base()) + static_cast<unsigned char>(s[i]) + 1) % M;
        }
    }
    std::uint64_t get(int l, int len) const {
        return (pre[l + len] + M - mul(pre[l], pw[len])) % M;
    }
};
// [endregion]

// [region compare]
// Length of the longest common prefix of x[i..] and y[j..].
inline int lcp(const PrefixHash& x, int i, int n, const PrefixHash& y, int j, int m) {
    int low = 0, high = std::min(n - i, m - j);      // the answer lies in [low, high]
    while (low < high) {
        int mid = low + (high - low + 1) / 2;        // round up, so low can move
        if (x.get(i, mid) == y.get(j, mid)) low = mid;
        else high = mid - 1;
    }
    return low;
}

// -1, 0 or 1 as s.substr(a, la) comes before, equals or comes after s.substr(b, lb).
inline int compare_parts(const std::string& s, const PrefixHash& h, int a, int la, int b, int lb) {
    int common = lcp(h, a, a + la, h, b, b + lb);
    if (common == la || common == lb) return la == lb ? 0 : (la < lb ? -1 : 1);
    return s[a + common] < s[b + common] ? -1 : 1;
}
// [endregion]
