#include <algorithm>
#include <iostream>
#include <map>
using ll = long long;
// [region snippet]
// A map keeps only totals that can really be made; negative keys need no offset.
int main() {
    int n;
    std::cin >> n;
    std::map<ll, ll> best{{0, 0}};                     // total sweetness -> best taste
    while (n--) {
        ll s, t;
        std::cin >> s >> t;
        std::map<ll, ll> next = best;                  // "skip this ingredient"
        for (auto [total, value] : best) {
            auto [it, fresh] = next.try_emplace(total + s, value + t);
            if (!fresh) it->second = std::max(it->second, value + t);
        }
        best = std::move(next);
    }
    std::cout << best[0] << '\n';
}
// [endregion]
