#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    long long d, answer = 0;
    std::cin >> n >> d;
    std::vector<long long> h(n), w(n), dp(n);
    for (int i = 0; i < n; ++i) std::cin >> h[i] >> w[i];
    for (int i = 0; i < n; ++i) {
        dp[i] = w[i];
        for (int j = 0; j < i; ++j)
            if (h[j] <= h[i] && h[i] - h[j] <= d) dp[i] = std::max(dp[i], dp[j] + w[i]);
        answer = std::max(answer, dp[i]);
    }
    std::cout << answer << '\n';
}
