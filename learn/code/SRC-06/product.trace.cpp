#include <bits/stdc++.h>
using namespace std;
// Array 2 5 3 1 4 and K = 20: segments with a product below 20, counted per right end.
int main() {
    vector<long long> a = {2, 5, 3, 1, 4};
    long long K = 20, product = 1, total = 0;
    int l = 0;
    cout << "| r | a[r] | segment after shrinking | its product | good segments ending at r | running total |\n|---:|---:|---|---:|---:|---:|\n";
    for (int r = 0; r < (int)a.size(); ++r) {
        product *= a[r];
        string note;
        while (l <= r && product >= K) { note += (note.empty() ? "dropped " : ", ") + to_string(a[l]); product /= a[l]; ++l; }
        total += r - l + 1;
        string seg = "[";
        for (int i = l; i <= r; ++i) seg += (i > l ? " " : "") + to_string(a[i]);
        seg += "]";
        cout << "| " << r << " | " << a[r] << " | " << seg << (note.empty() ? "" : " (" + note + ")") << " | " << product << " | " << r - l + 1 << " | " << total << " |\n";
    }
}
