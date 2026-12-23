#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int q;
    std::cin >> q;
    std::vector<long long> v;
    while (q--) {
        int c;
        long long x;
        std::cin >> c >> x;
        if (c == 1) v.push_back(x);
        else if (c == 2) {
            auto it = std::find(v.begin(), v.end(), x);
            std::cout << (it != v.end()) << '\n';
            if (it != v.end()) v.erase(it);
        } else if (c == 3) std::cout << std::count_if(v.begin(), v.end(), [&](long long y) { return y < x; }) << '\n';
        else if (c == 4) std::cout << std::count(v.begin(), v.end(), x) << '\n';
        else if (x < static_cast<long long>(v.size())) {
            std::vector<long long> s = v;
            std::sort(s.begin(), s.end());
            std::cout << s[x] << '\n';
        } else std::cout << "none\n";
    }
}
