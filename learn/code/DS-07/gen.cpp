#include <iostream>
#include <random>
int main(int argc,char**argv){if(argc!=2)return 1;std::mt19937_64 g(std::stoull(argv[1]));int n=1+static_cast<int>(g()%40),q=1+static_cast<int>(g()%30);std::cout<<n<<' '<<q<<'\n';for(int i=0;i<n;++i)std::cout<<static_cast<int>(g()%41)-20<<' ';std::cout<<'\n';while(q--){int l=static_cast<int>(g()%n),r=l+1+static_cast<int>(g()%(n-l));std::cout<<l<<' '<<r<<' '<<g()%n<<' '<<static_cast<int>(g()%41)-20<<' '<<static_cast<int>(g()%400)-3<<'\n';}}
