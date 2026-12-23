#include <iostream>
#include <random>
#include <cstdlib>
#include <vector>
int main(int argc,char**argv){
    std::mt19937_64 rng(argc>1?std::strtoull(argv[1],nullptr,10):0);
    int n=1+rng()%10,k=rng()%(n+2),q=60;std::cout<<n<<' '<<k<<' '<<q<<' '<<1+rng()%20<<'\n';
    std::vector<int>p(n);for(int v=1;v<n;++v){p[v]=rng()%v;std::cout<<p[v]<<' ';}std::cout<<'\n';
    bool same=rng()%2;for(int v=1;v<n;++v)std::cout<<(same?p[v]:static_cast<int>(rng()%v))<<' ';std::cout<<'\n';
    for(int j=0;j<k;++j)std::cout<<rng()%n<<' ';
    std::cout<<'\n';
    while(q--){int z=1+rng()%5;std::cout<<z<<' '<<rng()%n;if(z<=3)std::cout<<' '<<rng()%n;if(z<=2)std::cout<<' '<<static_cast<int>(rng()%21)-10;std::cout<<'\n';}
}