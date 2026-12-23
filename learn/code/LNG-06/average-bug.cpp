// LNG-06.07 Story: a + b does not fit for the largest inputs. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    long long a, b;
    cin >> a >> b;
    cout << (a + b) / 2 << "\n";
    // [endregion]
}
