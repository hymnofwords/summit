// Peaceful kings, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long r, c;
    scanf("%lld %lld", &r, &c);
    // [region snippet]
    long long answer = ((r + 1) / 2) * ((c + 1) / 2);
    // [endregion]
    printf("%lld\n", answer);
}
