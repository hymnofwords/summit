#include <iostream>
#include <string>
#include <vector>

// A readable polynomial hash with one modulus. Fine for learning; see hash.hpp
// for the version to use in contests.
int main() {
    const long long MOD = 1'000'000'007;
    const long long BASE = 131;          // fixed here so that you can check by hand
    std::string text = "banana";
    const int n = static_cast<int>(text.size());

    std::vector<long long> prefix(n + 1, 0), power(n + 1, 1);
    for (int i = 0; i < n; ++i) {
        power[i + 1] = power[i] * BASE % MOD;
        // Shift everything one place up, then add the new character.
        prefix[i + 1] = (prefix[i] * BASE + text[i]) % MOD;
    }
    auto hash_of = [&](int start, int length) {
        long long older = prefix[start] * power[length] % MOD;
        return (prefix[start + length] - older + MOD) % MOD;   // + MOD: no negatives
    };

    std::cout << "ana at 1: " << hash_of(1, 3) << '\n';
    std::cout << "ana at 3: " << hash_of(3, 3) << '\n';
    std::cout << "nan at 2: " << hash_of(2, 3) << '\n';
}
