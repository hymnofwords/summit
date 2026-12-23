#include <bits/stdc++.h>
using namespace std;
int main() { int n; cin >> n; vector<int> t(n); for (auto& x : t) cin >> x; int c = 0;
  for (int j = 0; j < n; j++) for (int i = 0; i < n; i++) if (i == j + 1 && t[i] > t[j]) c++;
  cout << c << "\n"; }
