#include <bits/stdc++.h>
using namespace std;
// Sweets 1 2 1 3 2 1 3 with three flavours: the tally board while the window moves.
int main() {
    vector<int> a = {1, 2, 1, 3, 2, 1, 3};
    int c = 3, present = 0, best = 100, l = 0;
    vector<int> cnt(c + 1, 0);
    cout << "| r | a[r] | tally of flavours 1, 2, 3 after a[r] joins | flavours present | what happens |\n|---:|---:|---|---:|---|\n";
    for (int r = 0; r < (int)a.size(); ++r) {
        if (cnt[a[r]]++ == 0) ++present;
        string what = present == c ? "" : "not all flavours yet";
        auto tally = [&] { return "(" + to_string(cnt[1]) + ", " + to_string(cnt[2]) + ", " + to_string(cnt[3]) + ")"; };
        string before = tally();
        int presentBefore = present;
        while (present == c) {
            best = min(best, r - l + 1);
            what += (what.empty() ? "" : "; ") + string("all present, length ") + to_string(r - l + 1) + ", drop " + to_string(a[l]);
            if (--cnt[a[l]] == 0) --present;
            ++l;
        }
        cout << "| " << r << " | " << a[r] << " | " << before << " | " << presentBefore << " | " << what << " |\n";
    }
    cout << "\nThe shortest stretch with all three flavours has length " << best << ".\n";
}
