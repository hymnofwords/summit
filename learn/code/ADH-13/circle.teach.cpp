// Place a beacon to make the farthest of n hidden buoys as near as possible: golden search inside golden search.
#include <bits/stdc++.h>
#include "judge.h"
#include "golden.hpp"
using namespace std;
// [region solve]
double smallestWorstDistance(istream& in, ostream& out) {
    auto worst = [&](double x, double y) {                   // one question: squared distance to the farthest buoy
        out << "? " << fixed << setprecision(9) << x << " " << y << endl;
        double value;
        in >> value;
        return value;
    };
    auto bestInColumn = [&](double x) {                      // the best y for this x
        return goldenMinimum([&](double y) { return worst(x, y); }, -1000.0, 1000.0, 45).second;
    };
    return goldenMinimum(bestInColumn, -1000.0, 1000.0, 45).second;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<pair<double, double>> buoys(n);
    for (auto& [x, y] : buoys) cin >> x >> y;
    LocalJudge judge([&](const string& line) -> vector<string> {
        double x, y, far = 0;
        sscanf(line.c_str() + 2, "%lf %lf", &x, &y);
        for (auto [bx, by] : buoys) far = max(far, (x - bx) * (x - bx) + (y - by) * (y - by));
        ostringstream reply;
        reply << fixed << setprecision(9) << far;
        return {reply.str()};
    });
    const double answer = smallestWorstDistance(judge.in, judge.out);
    cout << fixed << setprecision(9) << (judge.starved ? -1.0 : answer) << "\n";
}
