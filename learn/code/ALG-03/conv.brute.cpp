#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(1 << n), b(1 << n), o(1 << n), d(1 << n), x(1 << n), s(1 << n);
    for (auto& v : a) std::cin >> v;
    for (auto& v : b) std::cin >> v;
    for (int i = 0; i < (1 << n); ++i)
        for (int j = 0; j < (1 << n); ++j) {
            long long p = a[i] * b[j];
            o[i | j] += p;
            d[i & j] += p;
            x[i ^ j] += p;
            if ((i & j) == 0) s[i | j] += p;
        }
    for (auto* c : {&o, &d, &x, &s}) {
        for (auto v : *c) std::cout << v << ' ';
        std::cout << '\n';
    }
}
