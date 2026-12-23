#include <iostream>
#include <random>
#include <cstdlib>
int main(int argc,char**argv){
    std::mt19937_64 rng(argc>1?std::strtoull(argv[1],nullptr,10):0);
    int n=1+rng()%30,k=rng()%(n+3),q=50;std::cout<<n<<' '<<k<<' '<<q<<'\n';
    for(int v=1;v<n;++v)std::cout<<rng()%v<<' ';
    std::cout<<'\n';
    for(int v=0;v<n;++v)std::cout<<static_cast<int>(rng()%7)-3<<' ';
    std::cout<<'\n';
    for(int j=0;j<k;++j)std::cout<<rng()%n<<' ';
    std::cout<<'\n';
    while(q--)std::cout<<rng()%n<<'\n';
}