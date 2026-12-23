#include <iostream>
using namespace std;

int main() {
    int n, space;
    cin >> n >> space;
    int loaded = 0;
    int stoppedAt = 0;  // No stop yet. Positions start at one.
    for (int pos = 1; pos <= n; ++pos) {
        int weight;
        cin >> weight;
        if (weight == -1) continue;  // Damaged. Ignore this package.
        if (weight == 0 || weight > space) {
            stoppedAt = pos;         // Record the reason's location first.
            break;
        }
        space -= weight;
        ++loaded;
    }
    cout << loaded << ' ' << space << ' ' << stoppedAt << '\n';
}
