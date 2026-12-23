// LNG-04.02 Trace: bytes, smallest and largest value of each whole-number type.
#include <bits/stdc++.h>
using namespace std;

template <class T> void row(const string& name) {
    cout << "| `" << name << "` | " << sizeof(T) << " | " << +numeric_limits<T>::min() << " | " << +numeric_limits<T>::max() << " |\n";
}

int main() {
    cout << "| Type | Bytes | Smallest value | Largest value |\n|---|---:|---:|---:|\n";
    row<bool>("bool");
    row<char>("char");
    row<short>("short");
    row<int>("int");
    row<unsigned>("unsigned int");
    row<long long>("long long");
    row<unsigned long long>("unsigned long long");
}
