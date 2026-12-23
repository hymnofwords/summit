#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    deque<long long> d;
    {
        vector<long long> a(n);
        for (auto& x : a) scanf("%lld", &x);
        sort(a.begin(), a.end());
        d.assign(a.begin(), a.end());
    }
    long long worst = 0;
    while (!d.empty()) {
        worst = max(worst, d.front() + d.back());
        d.pop_front();
        d.pop_back();
    }
    printf("%lld\n", worst);
}
