#include <iostream>
#include <random>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n=rng()%26;cout<<n<<' '<<rng()%81<<'\n';
    for(int i=0;i<n;++i)cout<<int(rng()%12)-1<<' ';
}
