// CON-01.05 Time limit exceeded: right idea, but it walks through the calendar one day at a time,
// checking every book on every day.
#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> due(n), returned(n), fee(n, 0);
    for (int i = 0; i < n; i++) std::cin >> due[i] >> returned[i];
    long long firstDay = *std::min_element(due.begin(), due.end());
    long long lastDay = *std::max_element(returned.begin(), returned.end());
    for (long long day = firstDay; day <= lastDay; day++)           // up to 10^9 days ...
        for (int i = 0; i < n; i++)                                  // ... times n books
            if (day > due[i] && day <= returned[i] && fee[i] < 40) fee[i] = std::min(fee[i] + 3, 40LL);
    long long total = 0;
    for (long long f : fee) total += f;
    std::cout << total << "\n";
    return 0;
}
