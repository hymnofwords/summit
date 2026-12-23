// Input: N a b c. Output: how many of 1..N are divisible by at least one of a, b, c.
#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long atLeastOne(long long N, long long a, long long b, long long c) {
    auto count = [&](long long d) { return N / d; };          // multiples of d up to N
    long long ab = lcm(a, b), ac = lcm(a, c), bc = lcm(b, c);
    long long abc = lcm(ab, c);
    return count(a) + count(b) + count(c)
         - count(ab) - count(ac) - count(bc)
         + count(abc);
}
// [endregion]
int main() {
    long long N, a, b, c;
    cin >> N >> a >> b >> c;
    cout << atLeastOne(N, a, b, c) << "\n";
}
