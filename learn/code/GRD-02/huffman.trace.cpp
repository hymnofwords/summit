#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// The textbook example: letters a to f with frequencies 45 13 12 16 9 5 (per hundred letters).
int main() {
    vector<ll> f = {45, 13, 12, 16, 9, 5};
    string names = "abcdef";
    vector<ll> weight = f;
    vector<string> label;
    for (char c : names) label.push_back(string(1, c));
    vector<array<int, 2>> child(6, {-1, -1});
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> rare;
    for (int i = 0; i < 6; ++i) rare.push({f[i], i});
    cout << "| step | two rarest | weights | new node | weight |\n|---:|---|---|---|---:|\n";
    int step = 0;
    while (rare.size() > 1) {
        auto [w1, a] = rare.top(); rare.pop();
        auto [w2, b] = rare.top(); rare.pop();
        weight.push_back(w1 + w2);
        child.push_back({a, b});
        label.push_back("(" + label[a] + label[b] + ")");
        rare.push({w1 + w2, (int)weight.size() - 1});
        cout << "| " << ++step << " | " << label[a] << " and " << label[b] << " | " << w1 << " and " << w2 << " | " << label.back() << " | " << w1 + w2 << " |\n";
    }
    vector<string> code(6);
    vector<pair<int, string>> st = {{(int)weight.size() - 1, ""}};
    while (!st.empty()) {
        auto [v, bits] = st.back(); st.pop_back();
        if (v < 6) { code[v] = bits; continue; }
        st.push_back({child[v][0], bits + "0"});
        st.push_back({child[v][1], bits + "1"});
    }
    cout << "\n| letter | frequency | code | length | frequency x length |\n|---|---:|---|---:|---:|\n";
    ll total = 0;
    for (int i = 0; i < 6; ++i) { total += f[i] * (ll)code[i].size(); cout << "| " << names[i] << " | " << f[i] << " | " << code[i] << " | " << code[i].size() << " | " << f[i] * (ll)code[i].size() << " |\n"; }
    cout << "\nTotal: " << total << " bits for 100 letters, against 300 bits with a fixed 3-bit code.\n";
}
