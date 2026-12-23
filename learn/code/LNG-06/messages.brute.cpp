// LNG-06.04 Check: three separate full sentences.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    if (n == 0) cout << "no new messages\n";
    else if (n == 1) cout << "1 new message\n";
    else cout << n << " new messages\n";
}
