#include <iostream>
#include <random>
#include <set>
int main(int argc,char**argv){if(argc!=2)return 1;std::mt19937_64 g(std::stoull(argv[1]));int n=static_cast<int>(g()%40),p=1+static_cast<int>(g()%4),d=static_cast<int>(g()%6);std::set<int>m;for(int j=0;j<1+static_cast<int>(g()%4);++j)m.insert(1+g()%7);std::cout<<n<<' '<<m.size()<<' '<<p<<' '<<d<<'\n';for(int x:m)std::cout<<x<<' ';std::cout<<'\n';for(int i=0;i<p;++i)std::cout<<g()%7<<' ';std::cout<<'\n';for(int i=0;i<(1<<d);++i)std::cout<<static_cast<int>(g()%101)-50<<' ';std::cout<<'\n';}