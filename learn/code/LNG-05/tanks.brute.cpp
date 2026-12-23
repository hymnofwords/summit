// LNG-05.08 Check: keeps the whole history of both tanks.
#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<long long> a(1), b(1); int h; cin >> a[0] >> b[0] >> h;
    for (int i = 0; i < h; i++) {
        long long up = 0, down = 0;
        up = (b[i] - b[i] % 2) / 2; down = (a[i] - a[i] % 2) / 2;
        a.push_back(a[i] - down + up); b.push_back(b[i] - up + down);
    }
    cout << a[h] << " " << b[h] << "\n";
}
