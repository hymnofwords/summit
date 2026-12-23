#include <iostream>
using namespace std;

int main() {
    int n, target;
    cin >> n >> target;
    int run = 0, best = 0, start = 0;
    for (int day = 1; day <= n; ++day) {
        int score;
        cin >> score;
        if (score >= target) ++run;
        else run = 0;  // A failed day ends only the current stretch.
        if (run > best) {
            best = run;
            start = day - run + 1;  // Count both endpoints.
        }
    }
    cout << best << ' ' << start << '\n';
}
