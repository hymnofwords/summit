#include <bits/stdc++.h>
using namespace std;

int main() {
    string type;
    long long r, c, limit;
    cin >> type >> r >> c >> limit;
    __int128 bytes = (__int128)r * c;
    if (type == "short") bytes *= 2;
    if (type == "int") bytes *= 4;
    if (type == "longlong") bytes *= 8;
    long long need = (long long)(bytes / 1048576) + (bytes % 1048576 != 0);
    cout << need << " " << (need > limit ? "NO" : "YES") << "\n";
}
