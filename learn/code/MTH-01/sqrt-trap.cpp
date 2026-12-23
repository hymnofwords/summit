#include <cmath>
#include <iostream>
using namespace std;

int main() {
    long long n = 999999999999999999LL;                  // 10^18 - 1
    long long r = (long long)sqrt((double)n);
    cout << "sqrt gives " << r << ", and r * r = " << r * r << "\n";
    cout << "r * r <= n ? " << (r * r <= n ? "yes" : "no") << "\n";
    long long i = r;
    while (i * i > n) --i;                               // repair by checking
    cout << "after repair: " << i << ", and " << i << " * " << i << " = " << i * i << "\n";
    return 0;
}
