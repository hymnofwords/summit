// Job i takes a[i] minutes on printer A or b[i] minutes on printer B.
// Print the earliest moment at which both printers can be finished.
#include <algorithm>
#include <iostream>
#include <vector>

// [region main]
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n), b(n);
    int total = 0;                                     // the most printer A could ever be busy
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i] >> b[i];
        total += a[i];
    }
    const int impossible = 1'000'000'000;
    std::vector<int> least(total + 1, impossible);     // least[x]: smallest B time when A time is x
    least[0] = 0;
    for (int i = 0; i < n; ++i) {
        for (int x = total; x >= 0; --x) {
            int onB = least[x] + b[i];                 // job i goes to B, A time stays x
            int onA = x >= a[i] ? least[x - a[i]] : impossible;
            least[x] = std::min(onA, onB);
        }
    }
    int answer = impossible;
    for (int x = 0; x <= total; ++x) answer = std::min(answer, std::max(x, least[x]));
    std::cout << answer << '\n';
}
// [endregion]
