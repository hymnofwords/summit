#include <iostream>
using namespace std;
int main() {
    long long a, b;
    cin >> a >> b;
    long long g = 1;
    for (long long d = 1; d <= a && d <= b; ++d) if (a % d == 0 && b % d == 0) g = d;
    for (long long x = 0; x < b / g; ++x)
        if ((a * x - g) % b == 0) { cout << g << ' ' << x << ' ' << (g - a * x) / b << "\n"; return 0; }
}
