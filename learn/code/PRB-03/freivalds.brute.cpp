#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n * n), b(n * n), c(n * n);
    for (auto* m : {&a, &b, &c})
        for (long long& v : *m) std::cin >> v;
    bool ok = true;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            long long s = 0;
            for (int k = 0; k < n; ++k) s = (s + a[i * n + k] * b[k * n + j]) % 2147483647;
            ok = ok && s == c[i * n + j];
        }
    std::cout << (ok ? "YES" : "NO") << '\n';
}
