#include <iostream>
using namespace std;

long long area(long long w, long long h) {
    return (w > 0 && h > 0) ? w * h : 0;
}

int main() {
    long long w, h;
    cin >> w >> h;
    cout << w << 'x' << h << " -> " << area(w, h) << '\n';
}
