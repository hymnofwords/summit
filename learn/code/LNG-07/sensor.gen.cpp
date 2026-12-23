#include <iostream>
#include <random>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n=rng()%45;cout<<n<<'\n';
    for(int i=0;i<n;++i) cout<<(rng()%5?int(rng()%21)-5:int(rng()%2000000001)-1000000000)<<' ';
}
