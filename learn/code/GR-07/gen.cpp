#include <iostream>
#include <random>
int main(int argc,char**argv){std::mt19937 g(argc>1?std::stoul(argv[1]):1);int n=1+g()%8,m=g()%(n*n+1);std::cout<<n<<' '<<m<<'\n';for(int i=0;i<m;++i)std::cout<<g()%n<<' '<<g()%n<<'\n';for(int i=0;i<n;++i)std::cout<<g()%20<<' ';std::cout<<'\n';for(int i=0;i<n;++i)std::cout<<g()%n<<' ';std::cout<<'\n';}
