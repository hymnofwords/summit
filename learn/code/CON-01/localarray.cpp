// CON-01.04 A big array declared inside main lives on the stack; the same array declared outside
// main does not. Run by hand: localarray.exe local   or   localarray.exe global
#include <cstdio>
#include <cstring>
int globalCounts[1000000];                       // 4,000,000 bytes, outside main: not on the stack
int useLocal() {
    int localCounts[1000000];                    // 4,000,000 bytes on a 2 MB stack
    for (int i = 0; i < 1000000; i++) localCounts[i] = i % 7;
    int sum = 0;
    for (int i = 0; i < 1000000; i += 1000) sum += localCounts[i];
    return sum;
}
int useGlobal() {
    for (int i = 0; i < 1000000; i++) globalCounts[i] = i % 7;
    int sum = 0;
    for (int i = 0; i < 1000000; i += 1000) sum += globalCounts[i];
    return sum;
}
int main(int, char** argv) {
    int sum = std::strcmp(argv[1], "local") == 0 ? useLocal() : useGlobal();
    std::printf("sum %d\n", sum);
    return 0;
}
