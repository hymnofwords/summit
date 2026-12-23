#include <iostream>
#include <random>
#include <cstdlib>
int main(int argc,char**argv){
    std::mt19937_64 rng(argc>1?std::strtoull(argv[1],nullptr,10):0);
    int n=1+rng()%9,k=1+rng()%n,c=1+rng()%4;std::cout<<n<<' '<<k<<' '<<c<<'\n';
    for(int v=1;v<n;++v)std::cout<<rng()%v<<' ';
    std::cout<<'\n';
    for(int v=0;v<n;++v)std::cout<<static_cast<int>(rng()%21)-10<<' ';
    std::cout<<'\n';
    for(int v=0;v<n;++v)std::cout<<rng()%(1<<c)<<' ';
    std::cout<<'\n';
}