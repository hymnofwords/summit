#include <random>
#include <algorithm>
#include <vector>
#include <iostream>
int main(int argc,char**argv){std::mt19937 gen(argc>1?std::stoul(argv[1]):1);int h=gen()%7,n=1+gen()%7,k=1+gen()%6,f=gen()%41;std::vector<int>a(n);for(int i=0;i<n;++i)a[i]=i*3+1;std::shuffle(a.begin(),a.end(),gen);std::cout<<h<<' '<<n<<' '<<k<<' '<<f<<'\n';for(int v:a)std::cout<<v<<' ';std::cout<<'\n';}
