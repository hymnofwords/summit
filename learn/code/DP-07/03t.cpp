#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    struct J { char name; long long s, e, p; };
    std::vector<J> a = {{'A', 0, 4, 5}, {'B', 2, 6, 7}, {'C', 5, 8, 4}, {'D', 7, 10, 6}, {'E', 9, 12, 3}};
    const long long gap = 1;
    std::vector<long long> ends;
    for (auto& j : a) ends.push_back(j.e);
    std::vector<long long> one(6, 0), two(6, 0);
    std::cout << "| i | Booking | start, end, pay | Latest allowed end | before | At most 1 | At most 2 |\n|---|---|---|---|---|---|---|\n";
    for (int i = 1; i <= 5; ++i) {
        J j = a[i - 1];
        int b = static_cast<int>(std::upper_bound(ends.begin(), ends.end(), j.s - gap) - ends.begin());
        one[i] = std::max(one[i - 1], j.p);
        two[i] = std::max(two[i - 1], one[b] + j.p);
        std::cout << "| " << i << " | " << j.name << " | " << j.s << ", " << j.e << ", " << j.p << " | " << j.s - gap << " | " << b << " | " << one[i] << " | " << two[i] << " |\n";
    }
}
