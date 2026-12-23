#include <iostream>
#include <random>
#include <cstdlib>
int main(int argc,char**argv){
    std::mt19937_64 rng(argc>1?std::strtoull(argv[1],nullptr,10):0);
    int n=1+rng()%11,k=1+rng()%n,dist=rng()%(n+2),q=20;std::cout<<n<<' '<<k<<' '<<dist<<' '<<q<<'\n';
    for(int v=1;v<n;++v)std::cout<<rng()%v<<' ';
    std::cout<<'\n';
    for(int v=0;v<n;++v)std::cout<<static_cast<int>(rng()%21)-10<<' ';
    std::cout<<'\n';
    for(int v=0;v<n;++v)std::cout<<rng()%5<<' ';
    std::cout<<'\n';
    while(q--)std::cout<<rng()%n<<' '<<rng()%6<<' '<<rng()%(n+1)<<'\n';
}