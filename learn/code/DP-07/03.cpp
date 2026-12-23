// Bookings (start, end, pay). After a booking ends the drone recharges for gap minutes.
// Take at most limit bookings; print the largest total pay.
#include <algorithm>
#include <iostream>
#include <vector>

struct Booking { long long start, end, pay; };

// [region main]
int main() {
    int n, limit;
    long long gap;
    std::cin >> n >> limit >> gap;
    std::vector<Booking> jobs(n);
    for (auto& job : jobs) std::cin >> job.start >> job.end >> job.pay;
    std::sort(jobs.begin(), jobs.end(), [](const Booking& a, const Booking& b) { return a.end < b.end; });

    std::vector<long long> ends(n);
    for (int i = 0; i < n; ++i) ends[i] = jobs[i].end;
    std::vector<int> before(n);                        // how many earlier bookings finish in time
    for (int i = 0; i < n; ++i)
        before[i] = static_cast<int>(std::upper_bound(ends.begin(), ends.end(), jobs[i].start - gap) - ends.begin());

    std::vector<long long> fewer(n + 1, 0), now(n + 1, 0);   // fewer: best with one booking less
    for (int k = 1; k <= limit; ++k) {
        for (int i = 1; i <= n; ++i)                   // now[i]: best using the first i bookings
            now[i] = std::max(now[i - 1], fewer[before[i - 1]] + jobs[i - 1].pay);
        fewer = now;
    }
    std::cout << fewer[n] << '\n';
}
// [endregion]
