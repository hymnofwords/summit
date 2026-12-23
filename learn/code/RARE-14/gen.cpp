#include <algorithm>
#include <numeric>
#include <vector>
#include <random>
#include <iostream>
int main(int argc,char**argv){
 std::mt19937 gen(argc>1?std::stoul(argv[1]):1);int n=1+gen()%7;std::cout<<n<<'\n';
 std::vector<int>p(n);std::iota(p.begin(),p.end(),0);
 for(int i=0;i<2*n;++i){std::shuffle(p.begin(),p.end(),gen);for(int v:p)std::cout<<v<<' ';std::cout<<'\n';}
}
