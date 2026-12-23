// Non-negative solutions of a*x + b*y = c. Input: a b c (a, b >= 1, c >= 0).
// Output: the number of solutions, then the smallest possible x (or -1).
#include <iostream>
using namespace std;
long long extgcd(long long a, long long b, long long& x, long long& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long x1, y1, g = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
// [region solve]
// Returns {how many pairs x, y >= 0 solve a*x + b*y = c, the smallest such x}.
pair<long long, long long> countSolutions(long long a, long long b, long long c) {
    long long x, y;
    long long g = extgcd(a, b, x, y);
    if (c % g != 0) return {0, -1};              // the left side is always a multiple of g
    long long stepX = b / g;                     // x moves in steps of b/g
    // a*x = g (mod b), so x0 = x * (c/g) solves the equation; reduce before multiplying.
    long long x0 = (long long)((__int128)(x % stepX + stepX) % stepX * ((c / g) % stepX) % stepX);
    if ((__int128)a * x0 > c) return {0, -1};    // even the smallest x overshoots
    long long yMax = (c - a * x0) / b;           // y that goes with the smallest x
    long long stepY = a / g;                     // each step in x costs a/g of y
    return {yMax / stepY + 1, x0};
}
// [endregion]
int main() {
    long long a, b, c;
    cin >> a >> b >> c;
    auto [count, x] = countSolutions(a, b, c);
    cout << count << ' ' << x << "\n";
}
