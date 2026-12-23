#include <bits/stdc++.h>
using namespace std;
// A left rotation at the root of the chain 1 -> 2 -> 3, then a right rotation to undo it. The in-order sequence never changes.
struct Node { int key, l = -1, r = -1; };
vector<Node> t = {{1, -1, 1}, {2, -1, 2}, {3, -1, -1}};
void inorder(int v, string& s) {
    if (v == -1) return;
    inorder(t[v].l, s);
    s += to_string(t[v].key) + " ";
    inorder(t[v].r, s);
}
int height(int v) { return v == -1 ? 0 : 1 + max(height(t[v].l), height(t[v].r)); }
string shape(int v) {
    if (v == -1) return ".";
    if (t[v].l == -1 && t[v].r == -1) return to_string(t[v].key);
    return to_string(t[v].key) + "(" + shape(t[v].l) + "," + shape(t[v].r) + ")";
}
int rotateLeft(int x) { int y = t[x].r; t[x].r = t[y].l; t[y].l = x; return y; }
int rotateRight(int y) { int x = t[y].l; t[y].l = t[x].r; t[x].r = y; return x; }
int main() {
    cout << "| step | tree (key(left,right)) | in-order | height |\n|---|---|---|---:|\n";
    int root = 0;
    auto row = [&](const string& what) { string s; inorder(root, s); cout << "| " << what << " | `" << shape(root) << "` | " << s << "| " << height(root) << " |\n"; };
    row("start: keys inserted 1, 2, 3");
    root = rotateLeft(root);
    row("rotate left at the root");
    root = rotateRight(root);
    row("rotate right at the new root");
}
