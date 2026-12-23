#include <iostream>
#include <random>
#include <cstdlib>
int main(int argc,char**argv){
    std::mt19937_64 rng(argc>1?std::strtoull(argv[1],nullptr,10):0);
    int n=1+rng()%10,m=rng()%35,k=rng()%30;std::cout<<n<<' '<<m<<' '<<k<<'\n';
    auto lit=[&](){return (rng()%2?1:-1)*(1+static_cast<int>(rng()%n));};
    for(int i=0;i<m;++i)std::cout<<lit()<<' '<<lit()<<'\n';
    for(int i=0;i<k;++i)std::cout<<lit()<<' '<<lit()<<' '<<lit()<<'\n';
}