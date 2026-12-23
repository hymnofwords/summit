#include <iostream>
using namespace std;

// Print longest qualifying length and earliest one-based start.
void streak(int n, int goal) {
    int lastMiss = 0, len = 0, first = 0;
    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        if (x < goal) lastMiss = i;
        if (i - lastMiss > len) {
            len = i - lastMiss;
            first = lastMiss + 1;
        }
    }
    cout << len << ' ' << first << '\n';
}

int main() {
    int n, goal;
    cin >> n >> goal;
    streak(n, goal);
}
