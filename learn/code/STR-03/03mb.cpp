#include <algorithm>
#include <iostream>
#include <string>
int main() {
    std::string s;
    std::cin >> s;
    int n = static_cast<int>(s.size()), longest = 0;
    long long count = 0;
    std::string bits;
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r) {
            std::string a = s.substr(l, r - l), b(a.rbegin(), a.rend());
            bool pal = a == b;
            bits += pal ? '1' : '0';
            if (pal && r > l) {
                ++count;
                longest = std::max(longest, r - l);
            }
        }
    std::cout << count << " " << longest << "\n" << bits << "\n";
}
