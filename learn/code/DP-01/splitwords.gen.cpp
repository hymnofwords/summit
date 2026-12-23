#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000043 + 66);
    int alpha = 2 + rng() % 2, m = 1 + rng() % 5;
    set<string> dict;
    for (int tries = 0; tries < m; ++tries) {
        string w;
        for (int k = 1 + rng() % 4; k > 0; --k) w += char('a' + rng() % alpha);
        dict.insert(w);
    }
    vector<string> words(dict.begin(), dict.end());
    string text;
    if (rng() % 5 < 3) {
        while (text.size() < 12 && (text.empty() || rng() % 4 != 0)) text += words[rng() % words.size()];
        if (text.size() > 14) text.resize(14);
    } else {
        for (int k = 1 + rng() % 12; k > 0; --k) text += char('a' + rng() % alpha);
    }
    printf("%s\n%d\n", text.c_str(), (int)words.size());
    for (auto& w : words) printf("%s\n", w.c_str());
}
