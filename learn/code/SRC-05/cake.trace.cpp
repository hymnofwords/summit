#include <bits/stdc++.h>
using namespace std;
// An oven: at temperature T degrees the cake needs ceil(2400 / (T - 100)) minutes. Is it ready within 40 minutes?
int main() {
    cout << "| temperature | minutes the cake needs | ready within 40 minutes? |\n|---:|---:|:---:|\n";
    for (int t = 140; t <= 220; t += 10) {
        int minutes = (2400 + (t - 100) - 1) / (t - 100);
        cout << "| " << t << " | " << minutes << " | " << (minutes <= 40 ? "yes" : "no") << " |\n";
    }
}
