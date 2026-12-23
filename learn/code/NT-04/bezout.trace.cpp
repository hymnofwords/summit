#include <cstdio>
#include <vector>
using namespace std;
int main() {
    long long a = 39, b = 15;
    vector<pair<long long, long long>> calls;
    while (b) { calls.push_back({a, b}); long long r = a % b; a = b; b = r; }
    printf("Going down: divide until the second number is 0.\n\n| call | division | next call |\n|:---:|:---|:---:|\n");
    for (auto [p, q] : calls) printf("| (%lld, %lld) | %lld = %lld x %lld + %lld | (%lld, %lld) |\n", p, q, p, p / q, q, p % q, q, p % q);
    printf("\nThe last call is (%lld, 0), so the gcd is %lld with x = 1, y = 0.\n\n", a, a);
    printf("Coming back up: new x = old y, new y = old x - quotient * old y.\n\n| pair (a, b) | quotient | x | y | check a*x + b*y |\n|:---:|:---:|:---:|:---:|:---:|\n");
    long long x = 1, y = 0, g = a;
    printf("| (%lld, 0) | - | 1 | 0 | %lld |\n", g, g);
    for (int i = (int)calls.size() - 1; i >= 0; --i) {
        auto [p, q] = calls[i];
        long long nx = y, ny = x - (p / q) * y;
        x = nx; y = ny;
        printf("| (%lld, %lld) | %lld | %lld | %lld | %lld |\n", p, q, p / q, x, y, p * x + q * y);
    }
}
