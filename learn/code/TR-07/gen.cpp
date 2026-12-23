#include <iostream>
#include <random>
#include <cstdlib>
int main(int argc,char**argv){
    std::mt19937_64 rng(argc>1?std::strtoull(argv[1],nullptr,10):0);
    int n=1+rng()%30,q=70;std::cout<<n<<' '<<q<<'\n';
    for(int v=1;v<n;++v)std::cout<<rng()%v<<' ';
    std::cout<<'\n';
    for(int v=0;v<n;++v)std::cout<<static_cast<int>(rng()%21)-10<<' ';
    std::cout<<'\n';
    while(q--){int z=1+rng()%7;std::cout<<z<<' '<<rng()%n;if(z!=3&&z!=4)std::cout<<' '<<rng()%n;if(z==1||z==3||z==7)std::cout<<' '<<static_cast<int>(rng()%21)-10;std::cout<<'\n';}
}