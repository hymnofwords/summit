#include <iostream>
#include <string>
int main() {
    long long a, b; int d;
    std::cin >> a >> b >> d;
    long long total = 0;
    for (long long x = a; x <= b; ++x)
        for (char c : std::to_string(x)) total += c == '0' + d;
    std::cout << total << '\n';
}
