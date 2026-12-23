// LNG-04.02 Trace: powers of two beside the round numbers you know.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| Wheels | Number of settings | Close to |\n|---:|---:|---|\n";
    map<int, string> near{{1, "2"}, {2, "4"}, {3, "8"}, {10, "a thousand"}, {20, "a million"}, {30, "a thousand million, 10^9"},
                          {31, "2·10^9"}, {40, "10^12"}, {60, "10^18"}, {63, "9·10^18"}};
    for (auto& [k, text] : near) cout << "| " << k << " | " << (1ULL << k) << " | " << text << " |\n";
}
