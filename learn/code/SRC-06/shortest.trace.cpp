#include <bits/stdc++.h>
using namespace std;
// Array 4 1 1 3 2 5 1, enough means a sum of at least 8: the shortest stretch.
int main() {
    vector<long long> a = {4, 1, 1, 3, 2, 5, 1};
    long long S = 8, sum = 0;
    int best = 100, l = 0;
    cout << "| r | a[r] | what happens | segment [l..r] | sum | shortest so far |\n|---:|---:|---|---|---:|---:|\n";
    for (int r = 0; r < (int)a.size(); ++r) {
        sum += a[r];
        string what = "grow";
        string seg = "[" + to_string(l) + ".." + to_string(r) + "]";
        long long shown = sum;
        if (sum >= S) {
            what = "";
            while (sum >= S) {
                best = min(best, r - l + 1);
                what += (what.empty() ? "" : "; ") + string("enough, length ") + to_string(r - l + 1) + ", drop " + to_string(a[l]);
                sum -= a[l]; ++l;
            }
        }
        cout << "| " << r << " | " << a[r] << " | " << what << " | " << seg << " | " << shown << " | " << (best == 100 ? string("none") : to_string(best)) << " |\n";
    }
}
