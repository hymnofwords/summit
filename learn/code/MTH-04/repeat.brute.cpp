// Follows remainders until one comes back. No bound is assumed.
#include <iostream>
#include <set>
int main() {
    long long n, d;
    std::cin >> n >> d;
    std::set<long long> seen;
    long long r = d % n, k = 1;
    while (r != 0 && seen.insert(r).second) r = (r * 10 + d) % n, ++k;
    std::cout << (r == 0 ? k : -1) << '\n';
}
