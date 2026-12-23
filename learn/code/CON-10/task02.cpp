#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    const long long MOD = 998244353;
    long long letters;
    int queries;
    std::cin >> letters >> queries;
    std::vector<int> ask(queries);
    for (int& n : ask) std::cin >> n;
    const int top = *std::max_element(ask.begin(), ask.end());
    std::vector<long long> p(top + 1, 0);
    long long power = 1;
    for (int n = 1; n <= top; ++n) {
        power = power * (letters % MOD) % MOD;
        p[n] = power;
    }
    for (int d = 1; d <= top; ++d)                       // p[d] is final when the loop reaches d
        for (int n = 2 * d; n <= top; n += d) p[n] = (p[n] - p[d] + MOD) % MOD;
    for (int n : ask) std::cout << p[n] << '\n';
}
