#include <bits/stdc++.h>
using namespace std;

int main() {
    map<string, long long> each{{"char", sizeof(char)}, {"short", sizeof(short)}, {"int", sizeof(int)}, {"longlong", sizeof(long long)}};
    string type;
    long long r, c, limit;
    cin >> type >> r >> c >> limit;
    long long bytes = r * c * each[type];
    bool fits = bytes <= (limit << 20);
    cout << ((bytes + (1 << 20) - 1) >> 20) << " " << (fits ? "YES" : "NO") << "\n";
}
