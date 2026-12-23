#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n = 4;
    vector<vector<ll>> w(n, vector<ll>(n, 0));
    for (auto [a, b, c] : vector<array<int, 3>>{{0, 1, 3}, {1, 2, 1}, {2, 3, 3}, {0, 3, 1}, {1, 3, 1}}) w[a][b] = w[b][a] = c;
    vector<string> name{"0", "1", "2", "3"};
    vector<int> alive{0, 1, 2, 3};
    puts("| phase | order of adding (with pull) | cut of phase | merged |");
    puts("|:---:|:---|:---:|:---|");
    for (int phase = 1; alive.size() > 1; ++phase) {
        vector<ll> pull(n, 0);
        vector<int> chosen(n, 0);
        int prev = -1, last = -1;
        string order;
        for (size_t step = 0; step < alive.size(); ++step) {
            int next = -1;
            for (int v : alive)
                if (!chosen[v] && (next < 0 || pull[v] > pull[next])) next = v;
            chosen[next] = 1;
            prev = last, last = next;
            order += (step ? ", " : "") + name[next] + " (" + to_string(pull[next]) + ")";
            for (int v : alive)
                if (!chosen[v]) pull[v] += w[next][v];
        }
        printf("| %d | %s | %lld | %s into %s |\n", phase, order.c_str(), pull[last], name[last].c_str(), name[prev].c_str());
        for (int v : alive)
            if (v != prev && v != last) w[prev][v] += w[last][v], w[v][prev] = w[prev][v];
        name[prev] += "+" + name[last];
        alive.erase(find(alive.begin(), alive.end(), last));
    }
}
