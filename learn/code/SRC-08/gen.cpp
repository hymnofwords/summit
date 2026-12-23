#include <iostream>
#include <random>
#include <algorithm>
int main(int argc,char**argv){if(argc!=2)return 1;std::mt19937_64 g(std::stoull(argv[1]));int l=static_cast<int>(g()%80)-40,r=static_cast<int>(g()%80)-40;if(l>r)std::swap(l,r);int c=static_cast<int>(g()%120)-60,n=1+static_cast<int>(g()%30);std::cout<<l<<' '<<r<<' '<<c<<' '<<n<<'\n';for(int i=0;i<n;++i)std::cout<<static_cast<int>(g()%61)-30<<' ';std::cout<<'\n';}