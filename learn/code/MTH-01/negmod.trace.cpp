#include <iostream>
using namespace std;

long long floorMod(long long a, long long m) { return ((a % m) + m) % m; }
long long floorDiv(long long a, long long m) {
    long long q = a / m;
    if (a % m != 0 && ((a < 0) != (m < 0))) --q;
    return q;
}

int main() {
    long long m = 3;
    cout << "| a | a / 3 in C++ | a % 3 in C++ | floor quotient | floor remainder |\n|---:|---:|---:|---:|---:|\n";
    for (long long a = 7; a >= -7; --a)
        cout << "| " << a << " | " << a / m << " | " << a % m << " | " << floorDiv(a, m) << " | " << floorMod(a, m) << " |\n";
    return 0;
}
