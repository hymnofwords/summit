#include <bits/stdc++.h>
using namespace std;
// Which pairs of orders pin down a binary tree? All shapes with n nodes, labelled 1..n in preorder.
typedef vector<int> Seq;
vector<pair<Seq, Seq>> shapes(int n) {                    // (inorder, postorder) of every shape
    if (n == 0) return {{}};
    vector<pair<Seq, Seq>> out;
    for (int a = 0; a < n; ++a)
        for (auto& l : shapes(a))
            for (auto& r : shapes(n - 1 - a)) {
                Seq in, post;
                for (int x : l.first) in.push_back(x + 1);
                in.push_back(1);
                for (int x : r.first) in.push_back(x + a + 1);
                for (int x : l.second) post.push_back(x + 1);
                for (int x : r.second) post.push_back(x + a + 1);
                post.push_back(1);
                out.push_back({in, post});
            }
    return out;
}
int main() {
    printf("| nodes | different binary shapes | different inorders (preorder fixed) | different postorders (preorder fixed) |\n|---:|---:|---:|---:|\n");
    for (int n = 1; n <= 10; ++n) {
        auto all = shapes(n);
        set<Seq> ins, posts;
        for (auto& s : all) { ins.insert(s.first); posts.insert(s.second); }
        printf("| %d | %zu | %zu | %zu |\n", n, all.size(), ins.size(), posts.size());
    }
}
