#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    long long d;
    std::cin >> n >> d;
    std::vector<long long> h(n), v(n);
    for (int i = 0; i < n; ++i) std::cin >> h[i] >> v[i];
    std::vector<long long> s = h;
    std::sort(s.begin(), s.end());
    s.erase(std::unique(s.begin(), s.end()), s.end());
    int size = 1;
    while (size < static_cast<int>(s.size())) size *= 2;
    std::vector<long long> node(2 * size, 0);
    long long answer = 0;
    for (int i = 0; i < n; ++i) {
        int l = static_cast<int>(std::lower_bound(s.begin(), s.end(), h[i] - d) - s.begin()) + size;
        int r = static_cast<int>(std::upper_bound(s.begin(), s.end(), h[i] + d) - s.begin()) + size;
        long long before = 0;
        for (; l < r; l /= 2, r /= 2) {
            if (l % 2) before = std::max(before, node[l++]);
            if (r % 2) before = std::max(before, node[--r]);
        }
        long long chain = before + v[i];
        answer = std::max(answer, chain);
        for (int k = size + static_cast<int>(std::lower_bound(s.begin(), s.end(), h[i]) - s.begin()); k; k /= 2)
            node[k] = std::max(node[k], chain);
    }
    std::cout << answer << '\n';
}
