// Slow check: take the whole input as text and cut it into numbers by hand.
#include <bits/stdc++.h>
using namespace std;
int main() {
    string all((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());
    vector<long long> v; string word;
    for (char c : all + " ") {
        if (isspace((unsigned char)c)) { if (!word.empty()) v.push_back(stoll(word)); word.clear(); }
        else word += c;
    }
    sort(v.begin(), v.end());
    cout << v.size() << " " << accumulate(v.begin(), v.end(), 0LL) << " " << (v.empty() ? 0 : v.back()) << "\n";
}
