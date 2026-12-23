#include <iostream>
#include <random>
int main(int argc,char**argv){if(argc!=2)return 1;std::mt19937_64 g(std::stoull(argv[1]));int n=1+static_cast<int>(g()%15),m=static_cast<int>(g()%35);std::cout<<n<<' '<<m<<'\n';for(int i=0;i<n;++i)std::cout<<static_cast<int>(g()%81)-40<<' ';std::cout<<'\n';for(int i=0;i<m;++i)std::cout<<g()%n<<' '<<g()%n<<' '<<g()%30<<'\n';}