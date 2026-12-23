#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    int up = 0, down = 0;
    for (int s = 1; s < (1 << n); ++s) {
        bool r = true, f = true;
        int last = 0, len = 0;
        for (int i = 0; i < n; ++i)
            if (s >> i & 1) {
                if (len) r = r && last < a[i], f = f && last > a[i];
                last = a[i];
                ++len;
            }
        if (r) up = std::max(up, len);
        if (f) down = std::max(down, len);
    }
    std::cout << up << ' ' << down << ' ' << n << " 1\n";  // theorem: n distinct pairs, up*down >= n
}
