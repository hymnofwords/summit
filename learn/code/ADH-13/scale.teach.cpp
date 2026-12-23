// Four coins, each genuine (10 g) or fake (11 g). Three weighings on a spring scale name every fake.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
string findFakes(istream& in, ostream& out) {
    auto fakes = [&](const vector<int>& coins) {             // grams above 10 per coin = number of fakes
        out << "? " << coins.size();
        for (int c : coins) out << " " << c;
        out << endl;
        int grams;
        in >> grams;
        return grams - 10 * static_cast<int>(coins.size());
    };
    const int first = fakes({1, 2}), second = fakes({1, 3}), third = fakes({2, 3, 4});
    for (int mask = 0; mask < 16; ++mask) {                  // exactly one pattern fits
        const int a = mask & 1, b = mask >> 1 & 1, c = mask >> 2 & 1, d = mask >> 3 & 1;
        if (a + b == first && a + c == second && b + c + d == third)
            return {char('0' + a), char('0' + b), char('0' + c), char('0' + d)};
    }
    return "none";
}
// [endregion]

int main() {
    string coins;
    cin >> coins;
    LocalJudge judge([&](const string& line) -> vector<string> {
        istringstream words(line.substr(2));
        int k, c, grams = 0;
        words >> k;
        while (words >> c) grams += 10 + (coins[c - 1] == '1');
        return {to_string(grams)};
    });
    cout << findFakes(judge.in, judge.out) << "\n";
}
