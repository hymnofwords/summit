// Recover every edge of a hidden graph from "how many edges lie inside this set?".
#include <bits/stdc++.h>
#include "judge.h"
#include "graph.hpp"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    EdgeFinder finder([&](const vector<int>& set) {
        out << "? " << set.size();
        for (int v : set) out << " " << v;
        out << endl;
        long long count;
        in >> count;
        return count;
    });
    finder.run(n);
    sort(finder.edges.begin(), finder.edges.end());
    out << "! " << finder.edges.size();
    for (auto [a, b] : finder.edges) out << " " << a << " " << b;
    out << endl;
}
// [endregion]

int main() {
    int n, m;
    cin >> n >> m;
    set<pair<int, int>> hidden;
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        hidden.insert(minmax(a, b));
    }
    long long asked = 0;
    string answer;
    LocalJudge judge([&](const string& line) -> vector<string> {
        istringstream words(line);
        string tag;
        words >> tag;
        if (tag == "!") { answer = line.substr(2); return {}; }
        ++asked;
        size_t k;
        words >> k;
        vector<int> picked(k);
        for (int& v : picked) words >> v;
        long long count = 0;
        for (auto [a, b] : hidden)
            count += std::count(picked.begin(), picked.end(), a) && std::count(picked.begin(), picked.end(), b);
        return {to_string(count)};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    cout << answer << (!judge.starved && asked <= questionBound(n, static_cast<long long>(hidden.size())) ? " ok" : " over") << "\n";
}
