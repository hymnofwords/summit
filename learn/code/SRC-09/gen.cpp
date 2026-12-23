#include <iostream>
#include <random>
int main(int argc,char**argv){if(argc!=2)return 1;std::mt19937_64 g(std::stoull(argv[1]));int n=static_cast<int>(g()%12);std::cout<<n<<' '<<static_cast<int>(g()%61)-30<<'\n';for(int i=0;i<n;++i)std::cout<<static_cast<int>(g()%21)-10<<' ';std::cout<<'\n';}