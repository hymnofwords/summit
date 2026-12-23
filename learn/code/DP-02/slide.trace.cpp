#include <bits/stdc++.h>
using namespace std;
int main() {
    string s = "..#...#.....";
    int n = s.size(), k = 3;
    vector<int> win(n, -1);
    printf("Strip `%s` (# is a pit). A move slides the token 1 to %d squares to the right onto a square that is not a pit. The player who cannot move loses. Squares are filled from the right.\n\n| square | pit? | squares it can reach | any losing square among them? | verdict for the player to move |\n|:---:|:---:|:---|:---:|:---:|\n", s.c_str(), k);
    for (int i = n - 1; i >= 0; --i) {
        if (s[i] == '#') { printf("| %d | yes | - | - | - |\n", i); continue; }
        string reach; bool any = false;
        for (int j = i + 1; j <= min(n - 1, i + k); ++j)
            if (s[j] == '.') { reach += (reach.empty() ? "" : ", ") + to_string(j) + (win[j] ? "(W)" : "(L)"); if (!win[j]) any = true; }
        win[i] = any;
        printf("| %d | no | %s | %s | %s |\n", i, reach.empty() ? "none" : reach.c_str(), any ? "yes" : "no", any ? "wins" : "loses");
    }
    int w = 0;
    for (int i = 0; i < n; ++i) if (s[i] == '.' && win[i]) ++w;
    printf("\n%d of the %d open squares are winning for the player to move.\n", w, (int)count(s.begin(), s.end(), '.'));
}
