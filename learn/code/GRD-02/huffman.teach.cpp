// huffman: n letters with frequencies f_1..f_n (n >= 1). A prefix code gives each letter a bit string so that no code is the start of another.
// Print the smallest possible total length of the encoded text, which is the sum of f_i times the length of letter i's code.
// (With one letter the code is empty, so the answer is 0.)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
// Huffman's algorithm: join the two rarest subtrees under a new node, repeat. The depth of a leaf is its code length.
ll smallestEncodedLength(const vector<ll>& freq) {
    int n = (int)freq.size();
    vector<ll> weight(freq.begin(), freq.end());             // node weights; leaves are 0..n-1, internal nodes follow
    vector<int> parent(n, -1);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> rare;
    for (int i = 0; i < n; ++i) rare.push({weight[i], i});
    while (rare.size() > 1) {
        auto [w1, a] = rare.top(); rare.pop();
        auto [w2, b] = rare.top(); rare.pop();
        int id = (int)weight.size();
        weight.push_back(w1 + w2);
        parent.push_back(-1);
        parent[a] = parent[b] = id;
        rare.push({w1 + w2, id});
    }
    vector<int> depth(weight.size(), 0);
    for (int v = (int)weight.size() - 2; v >= 0; --v) depth[v] = depth[parent[v]] + 1;   // parents have larger ids, so go downwards
    ll total = 0;
    for (int i = 0; i < n; ++i) total += freq[i] * depth[i];
    return total;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> f(n);
    for (ll& x : f) scanf("%lld", &x);
    printf("%lld\n", smallestEncodedLength(f));
}
