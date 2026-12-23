#include <bits/stdc++.h>
using namespace std;
int main() {
    long long N, a, b, c, s = 0;
    cin >> N >> a >> b >> c;
    for (long long i = 1; i <= N; ++i) s += i % a == 0 || i % b == 0 || i % c == 0;
    cout << s << "\n";
}
