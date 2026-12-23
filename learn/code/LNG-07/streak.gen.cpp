#include <iostream>
#include <random>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n=rng()%24;cout<<n<<' '<<rng()%7<<'\n';
    for(int i=0;i<n;++i) cout<<rng()%7<<' ';
}
