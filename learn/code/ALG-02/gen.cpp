#include <iostream>
#include <random>
#include <string>
int main(int argc,char**argv){if(argc!=2)return 1;std::mt19937_64 g(std::stoull(argv[1]));int n=1+static_cast<int>(g()%90),m=1+static_cast<int>(g()%90);std::string a,b;for(int i=0;i<n;++i)a+=char('0'+g()%10);for(int i=0;i<m;++i)b+=char('0'+g()%10);if(g()%4==0)a=std::string(1+g()%13,'9');if(g()%4==0)b=std::string(1+g()%13,'9');std::cout<<a<<' '<<b<<'\n';}