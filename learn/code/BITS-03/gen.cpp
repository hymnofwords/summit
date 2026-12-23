#include <iostream>
#include <random>
int main(int argc,char**argv){if(argc!=2)return 1;std::mt19937_64 g(std::stoull(argv[1]));int n=1+static_cast<int>(g()%20);std::cout<<n<<' '<<1+g()%n<<' '<<g()%256<<'\n';for(int i=0;i<n;++i)std::cout<<g()%256<<' ';std::cout<<'\n';}