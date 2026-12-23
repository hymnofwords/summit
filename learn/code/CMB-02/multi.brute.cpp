#include <bits/stdc++.h>
using namespace std;
int main() {
    string w;
    cin >> w;
    sort(w.begin(), w.end());
    long long count = 0;
    do ++count; while (next_permutation(w.begin(), w.end()));
    cout << count << "\n";
}
