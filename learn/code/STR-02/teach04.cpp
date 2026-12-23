#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string s = "aabxaabxcaabxaab";
    const int n = static_cast<int>(s.size());
    std::vector<int> z(n, 0);
    z[0] = n;
    int left = 0, right = 0;                 // s[left, right) is a copy of a prefix
    for (int i = 1; i < n; ++i) {
        if (i < right) {
            int inside = right - i;          // letters we are allowed to trust
            int mirror = z[i - left];        // answer at the matching prefix position
            z[i] = mirror < inside ? mirror : inside;
        }
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];   // compare new letters
        if (i + z[i] > right) {
            left = i;
            right = i + z[i];
        }
    }
    for (int i = 0; i < n; ++i) std::cout << z[i] << ' ';
    std::cout << '\n';
}
