#include <iostream>
#include <random>
#include <cstdlib>
int main(int argc,char**argv){
    std::mt19937_64 rng(argc>1?std::strtoull(argv[1],nullptr,10):0);
    int n=1+rng()%7,m=rng()%10,d=rng()%2,k=1+rng()%3,len=1+rng()%4;std::cout<<n<<' '<<m<<' '<<d<<' '<<k<<' '<<len<<'\n';
    for(int i=0;i<m;++i)std::cout<<rng()%n<<' '<<rng()%n<<' '<<rng()%10<<'\n';
}