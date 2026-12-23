// skyline: n bars of width 1 with heights h[i]. Print the area of the largest rectangle that fits under the bars.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> h(n);
    for (auto& x : h) scanf("%lld", &x);
    vector<int> stack;                                        // positions of bars with increasing heights
    ll best = 0;
    for (int i = 0; i <= n; ++i) {
        ll now = (i == n) ? 0 : h[i];
        while (!stack.empty() && h[stack.back()] >= now) {
            ll height = h[stack.back()];
            stack.pop_back();
            int left = stack.empty() ? 0 : stack.back() + 1;  // the stretch where this bar is the lowest starts here
            best = max(best, height * (i - left));
        }
        stack.push_back(i);
    }
    printf("%lld\n", best);
}
