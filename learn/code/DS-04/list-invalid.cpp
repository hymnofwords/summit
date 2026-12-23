#include <bits/stdc++.h>
using namespace std;
// In a checking build, an iterator into a vector is caught when it is used after the vector has grown; a list iterator stays valid.
int main() {
    list<int> l = {1, 2, 3};
    auto it = l.begin();
    for (int i = 0; i < 1000; ++i) l.push_back(i);
    printf("list: the first iterator still reads %d after 1000 push_backs\n", *it);
    vector<int> v = {1, 2, 3};
    auto vit = v.begin();
    v.reserve(1);
    v.shrink_to_fit();
    for (int i = 0; i < 1000; ++i) v.push_back(i);
    printf("vector: now reading through the old iterator ...\n");
    fflush(stdout);
    printf("%d\n", *vit);
}
