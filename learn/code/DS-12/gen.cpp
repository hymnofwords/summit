#include <algorithm>
#include <iostream>
#include <random>
#include <vector>
int main(int argc,char**argv){if(argc!=2)return 1;std::mt19937_64 g(std::stoull(argv[1]));int n=1+static_cast<int>(g()%25),k=1+static_cast<int>(g()%n);std::vector<int>a(n);for(int&x:a)x=static_cast<int>(g()%21)-10;int mode=static_cast<int>(g()%4);if(mode==1)std::sort(a.begin(),a.end());if(mode==2)std::sort(a.rbegin(),a.rend());if(mode==3)std::fill(a.begin(),a.end(),3);std::cout<<n<<' '<<k<<'\n';for(int x:a)std::cout<<x<<' ';std::cout<<'\n';}