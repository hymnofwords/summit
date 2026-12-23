#include <random>
#include <iostream>
int main(int argc,char**argv){std::mt19937 r(argc>1?std::stoul(argv[1]):1);int n=r()%7,m=r()%8;std::cout<<n<<' '<<m<<'\n';for(int i=0;i<n;++i){for(int j=0;j<m;++j)std::cout<<int(r()%31)-15<<' ';std::cout<<'\n';}}
