#include <iostream>
#include <random>
#include <cstdlib>
int main(int argc,char**argv){
    std::mt19937_64 rng(argc>1?std::strtoull(argv[1],nullptr,10):0);
    int n=1+rng()%35,k=rng()%(n+1),lo=rng()%(n+1),hi=lo+rng()%(n+1),q=50;
    std::cout<<n<<' '<<k<<' '<<lo<<' '<<hi<<' '<<q<<'\n';
    for(int v=1;v<n;++v)std::cout<<rng()%v<<' ';
    std::cout<<'\n';
    while(q--)std::cout<<1+rng()%2<<' '<<rng()%n<<'\n';
}