#include <bits/stdc++.h>
using namespace std;
int main() {
    unordered_set<int> s;
    size_t last = s.bucket_count();
    cout << "after 0 elements: " << last << " buckets\n";
    for (int i = 1; i <= 100000; ++i) {
        s.insert(i);
        if (s.bucket_count() != last) {
            last = s.bucket_count();
            cout << "after " << i << " elements: " << last << " buckets\n";
        }
    }
    cout << "max load factor: " << s.max_load_factor() << "\n";
}
