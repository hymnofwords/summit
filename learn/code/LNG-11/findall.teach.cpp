#include <iostream>
#include <string>
#include <vector>
using namespace std;

// [region findall]
vector<int> findOccurrences(const string& text, const string& pat) {
    vector<int> posList;
    if (pat.empty()) return posList;
    size_t pos = text.find(pat, 0);
    while (pos != string::npos) {
        posList.push_back((int)pos);
        pos = text.find(pat, pos + 1);
    }
    return posList;
}
// [endregion]

int main() {
    string text, pat;
    cin >> text >> pat;
    vector<int> hits = findOccurrences(text, pat);
    if (hits.empty()) {
        cout << -1 << '\n';
    } else {
        for (int i = 0; i < (int)hits.size(); i++) cout << (i ? " " : "") << hits[i];
        cout << '\n';
    }
}
