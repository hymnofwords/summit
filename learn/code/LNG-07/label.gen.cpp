#include <iostream>
#include <random>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    long long x=rng()%10;
    int places=rng()%18;
    while(places-->0) x=10*x+rng()%10;
    cout<<x<<'\n';
}
