#include <iostream>
#include <set>
#include <string>
int main() {
    long long n;
    std::cin >> n;
    long long total = 0;
    for (long long x = 0; x <= n; ++x) {
        std::string s = std::to_string(x);
        total += std::set<char>(s.begin(), s.end()).size() == s.size();
    }
    std::cout << total << '\n';
}
