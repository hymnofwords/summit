#include <iostream>
using namespace std;

int main() {
    cout << "| n | T(n) = 2 · T(n − 1) + 1 | 2^n − 1 |\n|---:|---:|---:|\n";
    long long t = 0;
    for (int n = 0; n <= 6; ++n) {
        if (n > 0) t = 2 * t + 1;
        cout << "| " << n << " | " << t << " | " << (1LL << n) - 1 << " |\n";
    }
}
