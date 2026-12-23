// LNG-08.02 Example 2 (brute): counts ordered pairs with i != j and divides by 2.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long target; cin >> n >> target;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    long long ways = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j && a[i] + a[j] == target) ways++;
    cout << ways / 2 << "\n";
}
