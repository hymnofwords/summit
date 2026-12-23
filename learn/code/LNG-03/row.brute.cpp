#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, first, gap;
    cin >> n >> first >> gap;
    vector<string> parts;
    int now = first;
    while (int(parts.size()) < n) { parts.push_back(to_string(now)); now += gap; }
    string line;
    for (auto& p : parts) line += (line.empty() ? "" : " ") + p;
    cout << line << "\n";
}
