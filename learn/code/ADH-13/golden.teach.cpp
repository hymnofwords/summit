// The cheapest point for a depot on a road, asking only for the total cost at a point.
#include <bits/stdc++.h>
#include "judge.h"
#include "golden.hpp"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    auto cost = [&](double x) {
        out << "? " << fixed << setprecision(9) << x << endl;
        double value;
        in >> value;
        return value;
    };
    const auto [x, value] = goldenMinimum(cost, 0.0, 1000000.0, 60);
    out << "! " << fixed << setprecision(9) << value << endl;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<pair<double, double>> towns(n);                   // position, weight
    for (auto& [c, w] : towns) cin >> c >> w;
    int asked = 0;
    string answer;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '!') { answer = line.substr(2); return {}; }
        const double x = stod(line.substr(2));
        double total = 0;
        for (auto [c, w] : towns) total += w * fabs(x - c);
        ++asked;
        ostringstream reply;
        reply << fixed << setprecision(9) << total;
        return {reply.str()};
    });
    solve(judge.in, judge.out);
    cout << answer << "\n" << (!judge.starved && asked <= 62 ? "ok" : "over") << "\n";
}
