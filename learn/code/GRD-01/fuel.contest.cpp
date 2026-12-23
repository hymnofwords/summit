#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long R, D;
    scanf("%d %lld %lld", &n, &R, &D);
    vector<long long> s(n);
    for (auto& x : s) scanf("%lld", &x);
    s.push_back(D);
    sort(s.begin(), s.end());
    long long reach = R;                       // farthest point the current tank can reach
    int count = 0;
    long long bestStation = 0;                 // farthest station seen that is within reach
    for (long long x : s) {
        while (x > reach) {                    // must refuel before x
            if (bestStation + R <= reach) { puts("-1"); return 0; }   // refuelling would not extend the reach
            reach = bestStation + R;
            ++count;
        }
        if (x < D) bestStation = max(bestStation, x);
    }
    printf("%d\n", count);
}
