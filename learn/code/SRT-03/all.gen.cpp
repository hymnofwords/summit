#include <algorithm>
#include <iostream>
#include <random>
#include <vector>
int main(int argc,char** argv) {
    if(argc!=2) return 1;
    std::mt19937_64 rng(std::stoull(argv[1]));
    int n=1+static_cast<int>(rng()%180),k=1+static_cast<int>(rng()%n);
    std::vector<long long> a(n);
    int mode=static_cast<int>(rng()%5);
    for(auto& x:a) x=mode==0?7:static_cast<long long>(rng()%(mode==1?5:100001))-2;
    if(mode==2) std::sort(a.begin(),a.end());
    if(mode==3) std::sort(a.rbegin(),a.rend());
    std::cout<<n<<' '<<k<<'\n';
    for(auto x:a) std::cout<<x<<' ';
    std::cout<<'\n';
}
