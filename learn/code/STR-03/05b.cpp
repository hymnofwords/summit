#include <iostream>
#include <string>
int main() {
    std::string p, c;
    std::cin >> p >> c;
    std::string w(1, c[0]);
    for (std::size_t i = 1; i < c.size(); ++i) w = w + c[i] + w;
    long long n = 0;
    for (std::size_t at = w.find(p); at != std::string::npos; at = w.find(p, at + 1)) ++n;
    std::cout << n << "\n";
}
