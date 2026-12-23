#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> p(n), q(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &p[i], &q[i]);
    int groups = 0, biggest = 0;
    for (int i = 0; i < n; ++i) {
        int size = 0;
        bool first = true;
        for (int j = 0; j < n; ++j)
            if (p[i] * q[j] == p[j] * q[i]) {         // equal fractions: cross-multiplied, at most 10^18 in size
                ++size;
                if (j < i) first = false;
            }
        groups += first;
        biggest = max(biggest, size);
    }
    printf("%d %d\n", groups, biggest);
}
