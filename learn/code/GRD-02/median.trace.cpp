#include <bits/stdc++.h>
using namespace std;
// The numbers 1 2 9 2 6: the total distance and the total squared distance for every whole x from 0 to 10.
int main() {
    vector<int> a = {1, 2, 9, 2, 6};
    cout << "| x | sum of distances | sum of squared distances |\n|---:|---:|---:|\n";
    for (int x = 0; x <= 10; ++x) {
        int s1 = 0, s2 = 0;
        for (int v : a) { s1 += abs(v - x); s2 += (v - x) * (v - x); }
        cout << "| " << x << " | " << s1 << " | " << s2 << " |\n";
    }
    cout << "\nSorted: 1 2 2 6 9. The middle one is 2 (smallest distance sum, 12). The mean is 4 (smallest squared sum, 46).\n";
}
