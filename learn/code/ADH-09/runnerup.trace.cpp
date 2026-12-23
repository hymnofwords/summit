#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> v{3, 8, 5, 1, 9, 2, 7, 6};                   // hidden heights of players 1..8
    printf("Eight players with hidden strengths 3 8 5 1 9 2 7 6 (players 1 to 8).\n\n");
    printf("| question | round | match | winner |\n|---:|---:|---|---:|\n");
    int n = v.size(), q = 0, round = 1;
    vector<vector<int>> beaten(n + 1);
    vector<int> cur(n);
    iota(cur.begin(), cur.end(), 1);
    auto play = [&](int a, int b, int r) {
        if (v[a - 1] < v[b - 1]) swap(a, b);
        printf("| %d | %d | %d vs %d | %d |\n", ++q, r, min(a, b), max(a, b), a);
        beaten[a].push_back(b);
        return a;
    };
    while (cur.size() > 1) {
        vector<int> next;
        for (size_t i = 0; i + 1 < cur.size(); i += 2) next.push_back(play(cur[i], cur[i + 1], round));
        if (cur.size() % 2) next.push_back(cur.back());
        cur = next; ++round;
    }
    int champ = cur[0];
    printf("\nChampion: player %d. The champion beat players", champ);
    for (int x : beaten[champ]) printf(" %d", x);
    printf(".\n\n| question | match | winner |\n|---:|---|---:|\n");
    vector<int> cand = beaten[champ];
    int s = cand[0];
    for (size_t i = 1; i < cand.size(); ++i) {
        int w = v[cand[i] - 1] > v[s - 1] ? cand[i] : s;
        printf("| %d | %d vs %d | %d |\n", ++q, min(cand[i], s), max(cand[i], s), w);
        s = w;
    }
    printf("\nSecond largest: player %d. Total questions: %d, and n + ceil(log2 n) - 2 = 9.\n", s, q);
}
