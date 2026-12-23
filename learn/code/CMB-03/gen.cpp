#include <iostream>
#include <random>
int main(int argc,char**argv){if(argc!=2)return 1;std::mt19937_64 rng(std::stoull(argv[1]));int n=1+static_cast<int>(rng()%7);unsigned long long f=1;for(int i=1;i<=n;++i)f*=i;std::cout<<n<<' '<<rng()%(n+1)<<' '<<rng()%f<<'\n';}