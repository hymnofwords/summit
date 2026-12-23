#include <iostream>
#include <random>
#include <cstdlib>
#include <utility>
#include <vector>
int main(int argc,char**argv){
    std::mt19937_64 rng(argc>1?std::strtoull(argv[1],nullptr,10):0);
    int n=1+rng()%10,k=rng()%4,st=1+rng()%4,p=1+rng()%4,s=rng()%12,d=1+rng()%4;
    std::vector<std::pair<int,int>>e;for(int u=0;u<n;++u)for(int v=0;v<u;++v)if(rng()%3==0)e.push_back({u,v});
    std::cout<<n<<' '<<e.size()<<' '<<k<<' '<<st<<' '<<p<<' '<<s<<' '<<d<<'\n';
    for(auto [u,v]:e)std::cout<<u<<' '<<v<<'\n';
    for(int i=0;i<k;++i)std::cout<<rng()%n<<' ';
    std::cout<<'\n';
    for(int i=0;i<st;++i)std::cout<<rng()%3<<' ';
    std::cout<<'\n';
    for(int i=0;i<p;++i)std::cout<<rng()%4<<' ';
    std::cout<<'\n';
    for(int i=0;i<d;++i)std::cout<<1+rng()%5<<' ';
    std::cout<<'\n';
}