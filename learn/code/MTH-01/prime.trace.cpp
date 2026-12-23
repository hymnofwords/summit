#include <iostream>
using namespace std;

void trace(long long n) {
    cout << "**Testing n = " << n << "**\n\n";
    cout << "| x | x * x | n % x | verdict |\n|---:|---:|---:|---|\n";
    for (long long x = 2; x * x <= n; ++x) {
        cout << "| " << x << " | " << x * x << " | " << n % x << " | ";
        if (n % x == 0) { cout << "divides, so composite |\n"; cout << "\nResult: composite (factor " << x << ")\n\n"; return; }
        cout << "no |\n";
    }
    cout << "\nNext x would be " << [&] { long long x = 2; while (x * x <= n) ++x; return x; }()
         << ", and its square passes " << n << ".\n\nResult: prime\n\n";
}

int main() {
    trace(91);
    trace(97);
    return 0;
}
