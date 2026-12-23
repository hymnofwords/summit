#include <algorithm>
#include <iostream>
#include <random>
#include <vector>
int main(int argc,char**argv) {
    if(argc!=2)return 1;
    // [region generator]
    std::mt19937_64 rng(std::stoull(argv[1]));
    int mode=static_cast<int>(rng()%6);
    int n=mode==0?1:1+static_cast<int>(rng()%25);
    std::vector<long long>a(n);
    for(auto&x:a) {
        x=static_cast<long long>(rng()%21)-10;
        if(mode==1)x=-1-static_cast<long long>(rng()%10);
        if(mode==2)x=0;
        if(mode==3)x=(rng()%2?1000000000LL:-1000000000LL);
    }
    if(mode==4)std::sort(a.begin(),a.end());
    if(mode==5)std::sort(a.rbegin(),a.rend());
    std::cout<<n<<'\n';
    for(int i=0;i<n;++i)std::cout<<a[i]<<(i+1==n?'\n':' ');
    // [endregion]
}
