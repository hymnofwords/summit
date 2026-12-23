#include <cmath>
#include <cstdio>
#include <initializer_list>
// A = [[1,2],[3,4]], B = [[5,6],[7,8]], C = the true product with one cell raised by 1.
int main() {
    long long a[2][2] = {{1, 2}, {3, 4}}, b[2][2] = {{5, 6}, {7, 8}}, c[2][2] = {{19, 22}, {43, 51}};
    std::printf("| r | A(Br) | Cr | Verdict |\n|---|---|---|---|\n");
    int caught = 0;
    for (int m = 0; m < 4; ++m) {
        long long r[2] = {m >> 1, m & 1}, br[2], abr[2], cr[2];
        for (int i = 0; i < 2; ++i) br[i] = b[i][0] * r[0] + b[i][1] * r[1];
        for (int i = 0; i < 2; ++i) abr[i] = a[i][0] * br[0] + a[i][1] * br[1], cr[i] = c[i][0] * r[0] + c[i][1] * r[1];
        bool same = abr[0] == cr[0] && abr[1] == cr[1];
        caught += !same;
        std::printf("| (%lld, %lld) | (%lld, %lld) | (%lld, %lld) | %s |\n", r[0], r[1], abr[0], abr[1], cr[0], cr[1], same ? "looks equal" : "**caught**");
    }
    std::printf("\n%d of the 4 vectors catch the error.\n\n| Rounds | Chance of still missing it |\n|---:|---:|\n", caught);
    for (int k : {1, 5, 10, 20, 30}) std::printf("| %d | %.2e |\n", k, std::pow(0.5, k));
}
