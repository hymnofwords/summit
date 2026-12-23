#include <bits/stdc++.h>
using namespace std;

// Type name, rows, columns, limit in MB: megabytes needed (rounded up) and YES or NO.
int main() {
    const long long MB = 1024 * 1024;
    string type;
    long long r, c, limit;
    cin >> type >> r >> c >> limit;
    long long each = type == "char" ? 1 : type == "short" ? 2 : type == "int" ? 4 : 8;
    long long bytes = r * c * each;
    long long need = (bytes + MB - 1) / MB;
    cout << need << " " << (need <= limit ? "YES" : "NO") << "\n";
}
