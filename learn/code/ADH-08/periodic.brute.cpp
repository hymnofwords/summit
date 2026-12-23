#include <iostream>
#include <vector>
int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    int total = 1;
    for (int i = 0; i < n; ++i) total *= 3;
    int best = n;
    for (int code = 0; code < total; ++code) {
        std::vector<int> b(n);
        int c = code, diff = 0;
        for (int i = 0; i < n; ++i) { b[i] = c % 3; c /= 3; diff += b[i] != a[i]; }
        bool good = true;
        int first = 0;
        for (int i = 0; i + k <= n; ++i) {
            int s = 0;
            for (int j = i; j < i + k; ++j) s += b[j];
            if (i == 0) first = s;
            good &= s == first;
        }
        if (good && diff < best) best = diff;
    }
    std::cout << best << '\n';
}
