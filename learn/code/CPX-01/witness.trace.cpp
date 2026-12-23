#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "Is f(n) = 3n^2 + 5n + 7 at most 4n^2?\n\n| n | f(n) | 4 x n^2 | f(n) <= 4n^2 |\n|---:|---:|---:|---|\n";
    for (long long n : {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 100, 1000}) {
        long long f = 3 * n * n + 5 * n + 7, g = 4 * n * n;
        cout << "| " << n << " | " << f << " | " << g << " | " << (f <= g ? "yes" : "no") << " |\n";
    }
}
